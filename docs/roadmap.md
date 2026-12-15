# Release waves / Entwicklungswellen
1. X11 foundation: compile, exclusive ownership, map, tile, removal, isolated smoke test.
2. Core: deterministic layout engine, floating, stacking, focus, shortcuts, ICCCM/EWMH, existing client adoption.
3. Nested Wayland: candidate comparison, native clients, xdg-shell, seat, output; XWayland after native lifecycle.
4. Production compositor: DRM/KMS, libinput, hotplug, multi-monitor, fractional scaling, GPU and software rendering.
5. Shell: panel, launcher, settings studio, notification service, themes, accessibility, lock protocol integration.
6. Extensibility: versioned IPC, permissions, optional sandboxed plugins, CryoPG integration.
7. Distribution: Debian/Ubuntu DEB, Arch PKGBUILD, Fedora/openSUSE RPM, Nix, Alpine, Gentoo; x86-64/ARM64 builds.
8. Release: isolated VM login/logout, rollback, native GPU/device evidence, package lint, security review, DE/EN masterclass.

No distribution is supported until its installation, session start, window operations and rollback have been observed. Never replace the active desktop automatically.
