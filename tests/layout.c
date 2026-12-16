#include "../src/layout.h"
#include <assert.h>
#include <stdio.h>
#include <limits.h>
int main(void) {
    struct wm_rect r;
    enum wm_layout mode;
    assert(wm_layout_rect(WM_HORIZONTAL, 801, 600, 2, 0, &r) && r.x == 0 && r.width == 400 && r.height == 600);
    assert(wm_layout_rect(WM_HORIZONTAL, 801, 600, 2, 1, &r) && r.x == 400 && r.width == 401);
    assert(wm_layout_rect(WM_VERTICAL, 800, 601, 2, 1, &r) && r.y == 300 && r.height == 301 && r.width == 800);
    assert(wm_layout_rect(WM_MONOCLE, 800, 600, 2, 1, &r) && r.width == 800 && r.height == 600);
    assert(!wm_layout_rect(WM_FLOATING, 800, 600, 2, 1, &r));
    assert(!wm_layout_rect(WM_HORIZONTAL, 1, 600, 2, 0, &r));
    assert(!wm_layout_rect(WM_HORIZONTAL, 800, 600, 0, 0, &r));
    assert(!wm_layout_rect(WM_HORIZONTAL, 800, 600, 2, 2, &r));
    assert(!wm_layout_rect(WM_VERTICAL, 800, -1, 2, 0, &r));
    assert(!wm_layout_rect(WM_VERTICAL, 800, 600, 2, 0, NULL));
    assert(wm_layout_rect(WM_HORIZONTAL, INT_MAX, 1, INT_MAX, INT_MAX-1, &r) && r.x == INT_MAX-1 && r.width == 1);
    assert(wm_edition_layout("lite", &mode) && mode == WM_HORIZONTAL);
    assert(wm_edition_layout("desktop", &mode) && mode == WM_FLOATING);
    assert(wm_edition_layout("gaming", &mode) && mode == WM_MONOCLE);
    assert(wm_edition_layout("developer", &mode) && mode == WM_VERTICAL);
    assert(wm_edition_layout("ultra", &mode) && mode == WM_HORIZONTAL);
    assert(!wm_edition_layout("other", &mode));
    assert(wm_parse_layout("floating", &mode) && mode == WM_FLOATING);
    assert(!wm_parse_layout("other", &mode));
    puts("PASS: 19 layout/profile assertions");
}
