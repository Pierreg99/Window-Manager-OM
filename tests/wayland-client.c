#include <wayland-client-core.h>
#include <stdio.h>
int main(int argc, char **argv) {
    if (argc != 2) return 2;
    struct wl_display *d = wl_display_connect(argv[1]);
    if (!d) return 1;
    int rc = wl_display_roundtrip(d);
    wl_display_disconnect(d);
    if (rc < 0) return 1;
    puts("PASS: Wayland socket and sync roundtrip (transport only)");
    return 0;
}
