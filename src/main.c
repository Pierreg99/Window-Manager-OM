#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/Xatom.h>
#include <X11/keysym.h>
#include "layout.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { CAPACITY = 256 };
static Display *display;
static Window root, clients[CAPACITY];
static size_t count;
static int claim_error;
static enum wm_layout layout = WM_HORIZONTAL;
static Window active, support;
static Atom protocols, take_focus, delete_window, timestamp_atom;
static Atom net_supported, net_check, net_name, utf8, net_clients, net_active;
static unsigned lock_masks[4];
static struct {
    Window window;
    unsigned button;
    int x, y, left, top, width, height;
} drag;

static int on_error(Display *d, XErrorEvent *event) {
    (void)d;
    if (event->error_code == BadAccess) claim_error = 1;
    return 0;
}
static size_t index_of(Window w) {
    for (size_t i = 0; i < count; ++i)
        if (clients[i] == w) return i;
    return count;
}
static int supports_protocol(Window w, Atom protocol) {
    Atom *list = NULL;
    int n = 0, found = 0;
    if (XGetWMProtocols(display, w, &list, &n)) {
        for (int i = 0; i < n; ++i) if (list[i] == protocol) found = 1;
    }
    if (list) XFree(list);
    return found;
}
static void send_protocol(Window w, Atom protocol, Time time) {
    XEvent event = {0};
    event.xclient.type = ClientMessage;
    event.xclient.display = display;
    event.xclient.window = w;
    event.xclient.message_type = protocols;
    event.xclient.format = 32;
    event.xclient.data.l[0] = (long)protocol;
    event.xclient.data.l[1] = (long)time;
    XSendEvent(display, w, False, NoEventMask, &event);
}
static void publish_clients(void) {
    XChangeProperty(display, root, net_clients, XA_WINDOW, 32, PropModeReplace,
                    (unsigned char *)clients, (int)count);
}
/* ICCCM WM_TAKE_FOCUS needs a real X server timestamp, not CurrentTime.
 * Select PropertyNotify only on our private support window; leave other
 * queued events untouched. */
static Bool timestamp_event(Display *d, XEvent *e, XPointer arg) {
    (void)d; (void)arg;
    return e->type == PropertyNotify && e->xproperty.window == support &&
           e->xproperty.atom == timestamp_atom &&
           e->xproperty.state == PropertyNewValue && !e->xproperty.send_event;
}
static Time server_time(void) {
    unsigned char value = 0;
    XEvent event;
    XChangeProperty(display, support, timestamp_atom, XA_INTEGER, 8,
                    PropModeReplace, &value, 1);
    XIfEvent(display, &event, timestamp_event, NULL);
    return event.xproperty.time;
}
static void focus(Window w, Time time) {
    if (w != None && index_of(w) == count) return;
    if (w != None) {
        XWindowAttributes attr;
        if (!XGetWindowAttributes(display, w, &attr) || attr.map_state != IsViewable) return;
        XWMHints *hints = XGetWMHints(display, w);
        int accepts_input = !hints || !(hints->flags & InputHint) || hints->input;
        if (hints) XFree(hints);
        if (time == CurrentTime) time = server_time();
        if (accepts_input) XSetInputFocus(display, w, RevertToPointerRoot, time);
        else XSetInputFocus(display, PointerRoot, RevertToPointerRoot, time);
        if (supports_protocol(w, take_focus)) send_protocol(w, take_focus, time);
        XRaiseWindow(display, w);
    } else XSetInputFocus(display, PointerRoot, RevertToPointerRoot, time);
    active = w;
    XChangeProperty(display, root, net_active, XA_WINDOW, 32, PropModeReplace,
                    (unsigned char *)&active, 1);
}
static void init_atoms(void) {
    protocols = XInternAtom(display, "WM_PROTOCOLS", False);
    take_focus = XInternAtom(display, "WM_TAKE_FOCUS", False);
    delete_window = XInternAtom(display, "WM_DELETE_WINDOW", False);
    net_supported = XInternAtom(display, "_NET_SUPPORTED", False);
    net_check = XInternAtom(display, "_NET_SUPPORTING_WM_CHECK", False);
    net_name = XInternAtom(display, "_NET_WM_NAME", False);
    utf8 = XInternAtom(display, "UTF8_STRING", False);
    net_clients = XInternAtom(display, "_NET_CLIENT_LIST", False);
    net_active = XInternAtom(display, "_NET_ACTIVE_WINDOW", False);
    support = XCreateSimpleWindow(display, root, 0, 0, 1, 1, 0, 0, 0);
    timestamp_atom = XInternAtom(display, "_OMEGA_TIMESTAMP", False);
    XSelectInput(display, support, PropertyChangeMask);
    Atom atoms[] = {net_supported, net_check, net_name, net_clients, net_active};
    XChangeProperty(display, root, net_supported, XA_ATOM, 32, PropModeReplace,
                    (unsigned char *)atoms, (int)(sizeof atoms / sizeof atoms[0]));
    XChangeProperty(display, root, net_check, XA_WINDOW, 32, PropModeReplace,
                    (unsigned char *)&support, 1);
    XChangeProperty(display, support, net_check, XA_WINDOW, 32, PropModeReplace,
                    (unsigned char *)&support, 1);
    const char name[] = "OMEGA WM";
    XChangeProperty(display, support, net_name, utf8, 8, PropModeReplace,
                    (const unsigned char *)name, (int)strlen(name));
    publish_clients();
    focus(None, CurrentTime);
}
static void init_keys(void) {
    unsigned num = 0;
    XModifierKeymap *map = XGetModifierMapping(display);
    KeyCode numkey = XKeysymToKeycode(display, XK_Num_Lock);
    if (map) {
        for (int i = 0; i < 8; ++i)
            for (int j = 0; j < map->max_keypermod; ++j)
                if (numkey && map->modifiermap[i * map->max_keypermod + j] == numkey)
                    num |= 1u << i;
        XFreeModifiermap(map);
    }
    lock_masks[0] = 0; lock_masks[1] = LockMask;
    lock_masks[2] = num; lock_masks[3] = num | LockMask;
    const KeySym keys[] = {XK_Tab, XK_F4, XK_1, XK_2, XK_3, XK_4};
    for (size_t i = 0; i < sizeof keys / sizeof keys[0]; ++i) {
        KeyCode code = XKeysymToKeycode(display, keys[i]);
        if (!code) continue;
        for (size_t j = 0; j < 4; ++j)
            XGrabKey(display, code, Mod1Mask | lock_masks[j], root,
                     False, GrabModeAsync, GrabModeAsync);
    }
}
static void grab_client(Window w) {
    for (size_t i = 0; i < 4; ++i) {
        XGrabButton(display, Button1, lock_masks[i], w, False, ButtonPressMask,
                    GrabModeSync, GrabModeAsync, None, None);
        for (unsigned b = Button1; b <= Button3; b += 2)
            XGrabButton(display, b, Mod1Mask | lock_masks[i], w, False,
                        ButtonPressMask | ButtonReleaseMask | PointerMotionMask,
                        GrabModeAsync, GrabModeAsync, None, None);
    }
}
static int clamp(long v, int lo, int hi) {
    return v < lo ? lo : v > hi ? hi : (int)v;
}
static void button_press(XButtonEvent *e) {
    Window w = e->window;
    if (!(e->state & Mod1Mask)) {
        focus(w, e->time);
        XAllowEvents(display, ReplayPointer, e->time);
        return;
    }
    focus(w, e->time);
    if (layout != WM_FLOATING || index_of(w) == count) return;
    XWindowAttributes a;
    if (!XGetWindowAttributes(display, w, &a)) return;
    drag.window = w; drag.button = e->button;
    drag.x = e->x_root; drag.y = e->y_root;
    drag.left = a.x; drag.top = a.y; drag.width = a.width; drag.height = a.height;
}
static void motion(XMotionEvent *e) {
    if (!drag.window || layout != WM_FLOATING) return;
    long dx = (long)e->x_root - drag.x, dy = (long)e->y_root - drag.y;
    if (drag.button == Button1)
        XMoveWindow(display, drag.window, clamp(drag.left + dx, -32768, 32767),
                    clamp(drag.top + dy, -32768, 32767));
    else if (drag.button == Button3)
        XResizeWindow(display, drag.window, (unsigned)clamp(drag.width + dx, 1, 65535),
                      (unsigned)clamp(drag.height + dy, 1, 65535));
}
static void tile(void) {
    XWindowAttributes screen;
    if (!count || layout == WM_FLOATING ||
        !XGetWindowAttributes(display, root, &screen)) return;
    for (size_t i = 0; i < count; ++i) {
        struct wm_rect r;
        if (!wm_layout_rect(layout, screen.width, screen.height, count, i, &r)) return;
        XSetWindowBorderWidth(display, clients[i], 0);
        XMoveResizeWindow(display, clients[i], r.x, r.y,
                          (unsigned)r.width, (unsigned)r.height);
    }
    XFlush(display);
}
static void remove_client(Window w) {
    size_t i = index_of(w);
    if (i == count) return;
    XUngrabButton(display, AnyButton, AnyModifier, w);
    memmove(clients + i, clients + i + 1, (count - i - 1) * sizeof(Window));
    --count;
    if (drag.window == w) drag.window = None;
    publish_clients();
    tile();
    if (active == w) focus(count ? clients[count - 1] : None, CurrentTime);
}
static void manage(Window w, int map) {
    XWindowAttributes attr;
    if (!XGetWindowAttributes(display, w, &attr)) return;
    int added = !attr.override_redirect && attr.class == InputOutput &&
                index_of(w) == count && count < CAPACITY;
    if (added) {
        clients[count++] = w;
        grab_client(w);
        publish_clients();
    }
    if (map) XMapWindow(display, w);
    tile();
    if (added) focus(w, CurrentTime);
}
static void key_press(XKeyEvent *e) {
    KeySym key = XLookupKeysym(e, 0);
    if (key == XK_Tab && count) {
        size_t i = index_of(active);
        focus(clients[i == count ? 0 : (i + 1) % count], e->time);
    } else if (key == XK_F4 && active != None && supports_protocol(active, delete_window)) {
        send_protocol(active, delete_window, e->time);
    } else if (key >= XK_1 && key <= XK_4) {
        const enum wm_layout modes[] = {WM_HORIZONTAL, WM_VERTICAL, WM_MONOCLE, WM_FLOATING};
        drag.window = None;
        layout = modes[key - XK_1];
        tile();
        if (active != None) XRaiseWindow(display, active);
    }
}
static void adopt_existing(void) {
    Window rr, parent, *children = NULL;
    unsigned n = 0;
    if (!XQueryTree(display, root, &rr, &parent, &children, &n)) return;
    for (unsigned i = 0; i < n; ++i) {
        XWindowAttributes attr;
        if (XGetWindowAttributes(display, children[i], &attr) &&
            attr.map_state == IsViewable && !attr.override_redirect)
            manage(children[i], 0);
    }
    if (children) XFree(children);
}
int main(int argc, char **argv) {
    if (argc == 2 && !strcmp(argv[1], "--version")) {
        puts("omega-wm 0.1.0-dev"); return 0;
    }
    const char *edition = "ultra";
    const char *override = NULL;
    int print_config = 0;
    for (int i = 1; i < argc; ++i) {
        if (!strcmp(argv[i], "--layout") && i + 1 < argc) override = argv[++i];
        else if (!strcmp(argv[i], "--edition") && i + 1 < argc) edition = argv[++i];
        else if (!strcmp(argv[i], "--print-config")) print_config = 1;
        else {
            fputs("Usage: omega-wm [--edition lite|desktop|gaming|developer|ultra] [--layout horizontal|vertical|monocle|floating] [--print-config]\n", stderr);
            return 2;
        }
    }
    if (!wm_edition_layout(edition, &layout) ||
        (override && !wm_parse_layout(override, &layout))) {
        fputs("Invalid edition or layout\n", stderr); return 2;
    }
    if (print_config) {
        printf("edition=%s layout=%s\n", edition, wm_layout_name(layout));
        return 0;
    }
    display = XOpenDisplay(NULL);
    if (!display) { fputs("Cannot open X display\n", stderr); return 1; }
    root = DefaultRootWindow(display);
    XSetErrorHandler(on_error);
    XSelectInput(display, root, SubstructureRedirectMask |
                SubstructureNotifyMask | StructureNotifyMask);
    XSync(display, False);
    if (claim_error) {
        fputs("Another window manager owns this display\n", stderr);
        XCloseDisplay(display); return 1;
    }
    init_atoms();
    init_keys();
    adopt_existing();
    puts("OMEGA WM: X11 event loop ready");
    fflush(stdout);
    for (;;) {
        XEvent e;
        XNextEvent(display, &e);
        switch (e.type) {
        case KeyPress: key_press(&e.xkey); break;
        case ButtonPress: button_press(&e.xbutton); break;
        case ButtonRelease:
            if (e.xbutton.button == drag.button) drag.window = None;
            break;
        case MotionNotify: motion(&e.xmotion); break;
        case ClientMessage:
            if (e.xclient.message_type == net_active && e.xclient.format == 32 &&
                e.xclient.data.l[0] == 2)
                focus(e.xclient.window, (Time)e.xclient.data.l[1]);
            break;
        case MapRequest: manage(e.xmaprequest.window, 1); break;
        case DestroyNotify: remove_client(e.xdestroywindow.window); break;
        case UnmapNotify: remove_client(e.xunmap.window); break;
        case ConfigureNotify: if (e.xconfigure.window == root) tile(); break;
        case ConfigureRequest: {
            XConfigureRequestEvent *r = &e.xconfigurerequest;
            if (layout == WM_FLOATING || index_of(r->window) == count) {
                XWindowChanges c = { .x = r->x, .y = r->y, .width = r->width,
                    .height = r->height, .border_width = r->border_width,
                    .sibling = r->above, .stack_mode = r->detail };
                XConfigureWindow(display, r->window, (unsigned)r->value_mask, &c);
            } else {
                tile();
                XWindowAttributes a;
                if (XGetWindowAttributes(display, r->window, &a)) {
                    XEvent reply = {0};
                    reply.xconfigure.type = ConfigureNotify;
                    reply.xconfigure.display = display;
                    reply.xconfigure.event = r->window;
                    reply.xconfigure.window = r->window;
                    reply.xconfigure.x = a.x; reply.xconfigure.y = a.y;
                    reply.xconfigure.width = a.width; reply.xconfigure.height = a.height;
                    reply.xconfigure.border_width = a.border_width;
                    XSendEvent(display, r->window, False, StructureNotifyMask, &reply);
                }
            }
            break;
        }
        default: break;
        }
    }
}
