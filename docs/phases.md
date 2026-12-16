# 100 prioritized phases / 100 priorisierte Phasen

V = verified baseline evidence; I = implemented or partial, pending acceptance; O = open. No phase is counted twice. The gaming edition is only a layout preset; Wayland transport is not a compositor.

## Baseline

| ID | Task | State |
|---|---|---|
| 001 | Repository inventory | V |
| 002 | C11 build | V |
| 003 | Exclusive X11 ownership | V |
| 004 | Map and tile | V |
| 005 | Destroy/unmap reflow | V |
| 006 | Layout policy API | V |
| 007 | Horizontal remainder coverage | V |
| 008 | Vertical tiling | V |
| 009 | Monocle layout | V |
| 010 | Floating mode | V |

## X11 lifecycle

| ID | Task | State |
|---|---|---|
| 011 | Adopt existing clients | V |
| 012 | CLI option validation | V |
| 013 | Focus model | V |
| 014 | Click-to-focus | V |
| 015 | Keyboard shortcuts | V |
| 016 | Interactive floating move | V |
| 017 | Interactive floating resize | V |
| 018 | ICCCM WM_PROTOCOLS | I |
| 019 | EWMH supported atoms | I |
| 020 | Workspace switching | O |

## Wayland

| ID | Task | State |
|---|---|---|
| 021 | Local server socket | V |
| 022 | Sync roundtrip | V |
| 023 | Backend dependency ADR | O |
| 024 | wl_compositor global | O |
| 025 | wl_surface commit | O |
| 026 | xdg-shell lifecycle | O |
| 027 | Shared memory buffers | O |
| 028 | Frame callbacks | O |
| 029 | Seat events | O |
| 030 | Nested compositor rendering | O |

## Native backend

| ID | Task | State |
|---|---|---|
| 031 | DRM/KMS discovery | O |
| 032 | Atomic modesetting | O |
| 033 | libinput | O |
| 034 | Seat/logind session | O |
| 035 | Output hotplug | O |
| 036 | RandR | O |
| 037 | Multi-monitor layout | O |
| 038 | Fractional scaling | O |
| 039 | GPU EGL/Vulkan evaluation | O |
| 040 | Software renderer fallback | O |

## Shell

| ID | Task | State |
|---|---|---|
| 041 | Panel | O |
| 042 | Taskbar | O |
| 043 | Launcher | O |
| 044 | Notifications | O |
| 045 | Wallpaper | O |
| 046 | Window decorations | O |
| 047 | Settings schema | O |
| 048 | Settings GUI | O |
| 049 | Layout editor | O |
| 050 | Theme engine | O |

## Profiles and graphics

| ID | Task | State |
|---|---|---|
| 051 | Lite profile | V |
| 052 | Desktop profile | V |
| 053 | Gaming profile | V |
| 054 | Developer profile | V |
| 055 | Ultra profile | V |
| 056 | Animation timing | O |
| 057 | GPU shaders | O |
| 058 | VRR validation | O |
| 059 | Fullscreen latency | O |
| 060 | HDR capability | O |

## Plugin and security

| ID | Task | State |
|---|---|---|
| 061 | IPC framing | O |
| 062 | Peer authentication | O |
| 063 | Version negotiation | O |
| 064 | Read-only window inventory | O |
| 065 | Plugin manifest | O |
| 066 | SDK bindings | O |
| 067 | Permission policy | O |
| 068 | Process isolation | O |
| 069 | Crash recovery | O |
| 070 | CryoPG integration | O |

## Distribution

| ID | Task | State |
|---|---|---|
| 071 | DESTDIR staging | V |
| 072 | DEB build | O |
| 073 | Debian VM install | O |
| 074 | Ubuntu VM install | O |
| 075 | Arch PKGBUILD | O |
| 076 | Arch VM install | O |
| 077 | Fedora RPM | O |
| 078 | openSUSE RPM | O |
| 079 | Nix flake | O |
| 080 | Alpine APK | O |

## Release

| ID | Task | State |
|---|---|---|
| 081 | Gentoo ebuild | O |
| 082 | Source release | O |
| 083 | x86-64 native | O |
| 084 | ARM64 native | O |
| 085 | Session registration | O |
| 086 | Login/logout | O |
| 087 | Rollback | O |
| 088 | Accessibility audit | O |
| 089 | Dependency SBOM | O |
| 090 | Security review | O |

## Quality and docs

| ID | Task | State |
|---|---|---|
| 091 | German masterclass | I |
| 092 | English masterclass | I |
| 093 | Visual README navigation | I |
| 094 | Edition icons | I |
| 095 | CI regression expansion | I |
| 096 | Wayland conformance | O |
| 097 | GPU benchmarks | O |
| 098 | Cross-distro matrix | O |
| 099 | Release signing | O |
| 100 | Independent acceptance | O |

Totals: 25 V, 7 I, 68 O. Evidence: [ledger](evidence.md).

V refers to scoped Wave 01–03 feature receipts, not release acceptance or new-HEAD regression proof. ICCCM/EWMH remain partial (I); see evidence ledger.
