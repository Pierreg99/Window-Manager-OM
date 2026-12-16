#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/Xatom.h>
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    Display *d = XOpenDisplay(NULL);
    if (!d) return 1;
    Window root = DefaultRootWindow(d);
    Window w = XCreateSimpleWindow(d, root, 30, 30, 200, 120, 0, 0, 0xffffff);
    Atom protocols = XInternAtom(d, "WM_PROTOCOLS", False);
    Atom take = XInternAtom(d, "WM_TAKE_FOCUS", False);
    Atom receipt = XInternAtom(d, "_OMEGA_TEST_FOCUS_TIME", False);
    Atom clicks = XInternAtom(d, "_OMEGA_TEST_CLICKS", False);
    XWMHints hints = {0};
    hints.flags = InputHint;
    hints.input = False;
    XSetWMHints(d, w, &hints);
    XSetWMProtocols(d, w, &take, 1);
    XStoreName(d, w, "omega-protocol-fixture");
    XSelectInput(d, w, ButtonPressMask);
    XMapWindow(d, w);
    XFlush(d);
    unsigned long count = 0;
    for (;;) {
        XEvent e;
        XNextEvent(d, &e);
        if (e.type == ClientMessage && e.xclient.message_type == protocols &&
            e.xclient.format == 32 && (Atom)e.xclient.data.l[0] == take) {
            unsigned long time = (unsigned long)(unsigned int)e.xclient.data.l[1];
            if (!time) { fputs("WM_TAKE_FOCUS has CurrentTime\n", stderr); return 1; }
            XSetInputFocus(d, w, RevertToPointerRoot, (Time)time);
            XChangeProperty(d, w, receipt, XA_CARDINAL, 32, PropModeReplace,
                            (unsigned char *)&time, 1);
            XFlush(d);
        } else if (e.type == ButtonPress) {
            ++count;
            XChangeProperty(d, w, clicks, XA_CARDINAL, 32, PropModeReplace,
                            (unsigned char *)&count, 1);
            XFlush(d);
        }
    }
}
