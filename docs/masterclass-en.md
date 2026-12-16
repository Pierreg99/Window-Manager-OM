# OMEGA WM Masterclass EN – Foundations
1. Build with C11, make and Xlib. Exercise only an isolated Xvfb display using `make test`.
2. The WM claims SubstructureRedirect; a competing WM must fail.
3. Pure layout policy produces rectangles. Horizontal/vertical cover the display without rounding gaps, monocle overlaps windows, and floating preserves client geometry. Focus and interactive movement remain open.
4. `build/omega-wm --edition developer --print-config` shows the vertical preset. All five editions are startup profiles only.
5. With libwayland-dev, `make test-wayland` checks a local Wayland connection and sync roundtrip. It is not a compositor and offers no surface globals.
6. `make stage DESTDIR=/tmp/omega-stage` stages files without registering a login session. Use your own empty temporary directory.
7. Never replace the default session before native acceptance, focus, ICCCM/EWMH and recovery are complete.
