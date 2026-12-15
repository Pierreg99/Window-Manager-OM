<p align="center"><img src="assets/omega-wm.svg" width="104" alt="OMEGA WM logo"></p>
<h1 align="center">OMEGA WM ULTRA</h1>
<p align="center">Native Linux window management · X11 first slice · Wayland roadmap</p>

[Architecture](docs/architecture.md) · [Roadmap](docs/roadmap.md) · [Evidence](docs/evidence.md)

## Status
Experimental X11 tiling window manager. Not a complete desktop environment or Wayland compositor. Do not select it as your default login session yet.

## Build / Bauen
Dependencies: C compiler, make, pkg-config, Xlib development files. For the smoke test: Xvfb, xmessage and xwininfo.
- Debian/Ubuntu: build-essential pkg-config libx11-dev xvfb x11-utils
- Arch: base-devel pkgconf libx11 xorg-server-xvfb xorg-xmessage xorg-xwininfo
- Fedora: gcc make pkgconf-pkg-config libX11-devel xorg-x11-server-Xvfb xmessage xwininfo (verify package availability on target release)

```sh
make
make test
```

The smoke test creates an isolated X server; it does not replace your existing desktop.
For manual experiments, run only in a dedicated nested X session with no other window manager.

## DE
Der erste Quellcode implementiert einfaches horizontales Tiling für neu angemeldete X11-Fenster. Wayland, XWayland, Desktop-Shell und Distributionspakete sind noch nicht implementiert.
