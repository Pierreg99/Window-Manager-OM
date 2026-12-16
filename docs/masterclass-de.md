# OMEGA WM Masterclass DE – Grundlagen
1. Baue mit C11, make und Xlib. Starte ausschließlich im isolierten Xvfb-Test: `make test`.
2. Der WM beansprucht SubstructureRedirect. Ein zweiter WM muss scheitern.
3. Die reine Layout-Engine berechnet Rechtecke. Horizontal/vertikal teilen den Bildschirm ohne Rundungslücken; Monocle überlagert Fenster; Floating erhält Client-Geometrie. Fokus und interaktives Verschieben sind noch offen.
4. `build/omega-wm --edition developer --print-config` zeigt die vertikale Voreinstellung. Alle fünf Editionen sind derzeit nur Startprofile.
5. Mit libwayland-dev prüft `make test-wayland` eine lokale Wayland-Verbindung und einen Sync-Roundtrip. Das ist kein Compositor und bietet keine Fensteroberflächen.
6. `make stage DESTDIR=/tmp/omega-stage` erzeugt einen Installationsbaum ohne Login-Registrierung. Verwende ein eigenes leeres temporäres Verzeichnis.
7. Keine Standard-Sitzung ersetzen, solange native Abnahme, Fokus, ICCCM/EWMH und Rückfallmechanismen fehlen.

## Wave 03: X11-Eingabe
Alt+Tab wechselt den Fokus; Alt+1–4 schaltet den Layoutmodus um. Im Floating-Modus bewegt Alt+Linksklick-Ziehen das Fenster, Alt+Rechtsklick-Ziehen ändert die Größe. Alt+F4 sendet WM_DELETE_WINDOW statt einen Prozess zu beenden. Prüfe mit `make test` im isolierten Xvfb; [Grenzen und Abnahme](wave-03.md). ICCCM/EWMH sind noch nicht vollständig.
