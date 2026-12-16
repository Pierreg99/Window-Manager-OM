# Architecture / Architektur
Provisional ADR-001: a small Xlib C11 backend establishes a real X11 event-loop baseline, avoiding an unverified compositor API dependency. It is not a long-term language commitment.

Wayland candidate: Rust + Smithay (https://github.com/Smithay/smithay), with nested backend first and native DRM/KMS, libinput, logind/seat management later. Alternative: C + wlroots. Compare nested window lifecycle, dependency availability, memory safety and maintenance costs before selecting the production backend. XWayland will require explicit integration; the current X11 backend is separate.

Proposed boundary: layout policy and window lifecycle model independent of native backends; versioned IPC over a private Unix socket; shell components as separate clients. No privileged daemon, automatic session replacement, remote command execution or screen capture by default.

DE: Aktuell ist ausschließlich der X11-Prototyp vorhanden. Vollständige ICCCM/EWMH-Konformität, Fokusverwaltung, bestehende Fenster beim Start, Bildschirmwechsel, RandR, Eingabegeräte und barrierefreie Bedienung fehlen. Test nur im isolierten X-Server.

## Wave 02
Pure C layout API in src/layout.h separates geometry from Xlib. Floating preserves geometry, monocle overlaps windows (no focus/stack controller yet), and profiles select initial layout only. X11 adopts existing viewable non-override windows. Optional libwayland transport probe proves only server creation, private socket, sync and shutdown when tested. It exports no compositor globals, does not render, and is not a production backend. The Rust/Smithay versus wlroots choice remains open. DESTDIR staging is not distro packaging.
