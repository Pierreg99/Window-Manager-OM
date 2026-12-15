#include <X11/Xlib.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { CAPACITY = 256 };
static Display *display;
static Window root, clients[CAPACITY];
static size_t count;
static int claim_error;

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
static void tile(void) {
    XWindowAttributes screen;
    if (!count || !XGetWindowAttributes(display, root, &screen)) return;
    if (screen.width < (int)count) return;
    for (size_t i = 0; i < count; ++i) {
        int left = (int)(i * (size_t)screen.width / count);
        int right = (int)((i + 1) * (size_t)screen.width / count);
        XSetWindowBorderWidth(display, clients[i], 0);
        XMoveResizeWindow(display, clients[i], left, 0,
                          (unsigned)(right - left), (unsigned)screen.height);
    }
    XFlush(display);
}
static void remove_client(Window w) {
    size_t i = index_of(w);
    if (i == count) return;
    memmove(clients + i, clients + i + 1, (count - i - 1) * sizeof(Window));
    --count;
    tile();
}
static void manage(Window w) {
    XWindowAttributes attr;
    if (!XGetWindowAttributes(display, w, &attr)) return;
    if (!attr.override_redirect && attr.class == InputOutput &&
        index_of(w) == count && count < CAPACITY)
        clients[count++] = w;
    XMapWindow(display, w);
    tile();
}
int main(int argc, char **argv) {
    if (argc == 2 && !strcmp(argv[1], "--version")) {
        puts("omega-wm 0.1.0-dev"); return 0;
    }
    if (argc != 1) {
        fprintf(stderr, "Usage: omega-wm [--version]\n"); return 2;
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
    puts("OMEGA WM: X11 event loop ready");
    fflush(stdout);
    for (;;) {
        XEvent e;
        XNextEvent(display, &e);
        switch (e.type) {
        case MapRequest: manage(e.xmaprequest.window); break;
        case DestroyNotify: remove_client(e.xdestroywindow.window); break;
        case UnmapNotify: remove_client(e.xunmap.window); break;
        case ConfigureNotify: if (e.xconfigure.window == root) tile(); break;
        case ConfigureRequest: {
            XConfigureRequestEvent *r = &e.xconfigurerequest;
            if (index_of(r->window) == count) {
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
