<p align="center"><img src="assets/omega-wm.svg" width="104" alt="OMEGA WM logo"></p>
<h1 align="center">OMEGA WM ULTRA</h1>
<p align="center">Native Linux window management · X11 layout modes · Wayland transport experiment</p>

[Architecture](docs/architecture.md) · [100 phases](docs/phases.md) · [Evidence](docs/evidence.md) · [Masterclass DE](docs/masterclass-de.md) · [Masterclass EN](docs/masterclass-en.md)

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
X11-Layout-Modi und fünf Startprofile sind implementiert; neue Abnahme siehe Evidence. Wayland ist derzeit nur ein Transportexperiment, kein Compositor. XWayland, Desktop-Shell und Distributionspakete fehlen.

## Editions / Start profiles
| Edition | Layout |
|---|---|
| ![Lite](assets/lite.svg) Lite | horizontal |
| ![Desktop](assets/desktop.svg) Desktop | floating |
| ![Gaming](assets/gaming.svg) Gaming | monocle (no GPU optimization) |
| ![Developer](assets/developer.svg) Developer | vertical |
| ![Ultra](assets/ultra.svg) Ultra | horizontal |

```sh
build/omega-wm --edition developer --print-config
make test-wayland # optional libwayland-dev; transport only
stage=$(mktemp -d)
make stage DESTDIR="$stage"
```
Profiles are not separate production editions. See [CI evidence](docs/evidence.md) for verified functionality.
