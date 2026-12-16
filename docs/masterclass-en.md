# OMEGA WM Masterclass EN – Foundations
1. Build with C11, make and Xlib. Exercise only an isolated Xvfb display using `make test`.
2. The WM claims SubstructureRedirect; a competing WM must fail.
3. Pure layout policy produces rectangles. Horizontal/vertical cover the display without rounding gaps, monocle overlaps windows, and floating preserves client geometry. Focus and interactive movement remain open.
4. `build/omega-wm --edition developer --print-config` shows the vertical preset. All five editions are startup profiles only.
5. With libwayland-dev, `make test-wayland` checks a local Wayland connection and sync roundtrip. It is not a compositor and offers no surface globals.
6. `make stage DESTDIR=/tmp/omega-stage` stages files without registering a login session. Use your own empty temporary directory.
7. Never replace the default session before native acceptance, focus, ICCCM/EWMH and recovery are complete.

## Wave 03: X11 input
Alt+Tab cycles focus; Alt+1–4 switches layout. In floating mode Alt+left drag moves and Alt+right drag resizes. Alt+F4 requests WM_DELETE_WINDOW rather than killing a process. Run `make test` in isolated Xvfb; see [acceptance and gaps](wave-03.md). ICCCM/EWMH coverage remains partial.
