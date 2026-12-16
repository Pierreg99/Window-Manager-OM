/* Transport probe only: no compositor or surface globals. */
#include <wayland-server-core.h>
#include <signal.h>
#include <stdio.h>
static int stop(int signal_number, void *data) {
    (void)signal_number;
    wl_display_terminate(data);
    return 0;
}
int main(void) {
    struct wl_display *d = wl_display_create();
    if (!d) return 1;
    const char *socket = wl_display_add_socket_auto(d);
    if (!socket || !wl_event_loop_add_signal(wl_display_get_event_loop(d), SIGTERM, stop, d)) {
        wl_display_destroy(d); return 1;
    }
    printf("%s\n", socket); fflush(stdout);
    wl_display_run(d);
    wl_display_destroy_clients(d);
    wl_display_destroy(d);
    return 0;
}
