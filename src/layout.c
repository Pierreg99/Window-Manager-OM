#include "layout.h"
#include <stdint.h>
#include <string.h>
int wm_layout_rect(enum wm_layout mode, int width, int height, size_t count,
                   size_t index, struct wm_rect *out) {
    if (!out || width <= 0 || height <= 0 || !count || index >= count) return 0;
    struct wm_rect r = {0, 0, width, height};
    if (mode == WM_HORIZONTAL || mode == WM_VERTICAL) {
        int extent = mode == WM_HORIZONTAL ? width : height;
        if (count > (size_t)extent) return 0;
        int a = (int)((uint64_t)index * (unsigned)extent / count);
        int b = (int)((uint64_t)(index + 1) * (unsigned)extent / count);
        if (mode == WM_HORIZONTAL) { r.x = a; r.width = b - a; }
        else { r.y = a; r.height = b - a; }
    } else if (mode != WM_MONOCLE) return 0;
    *out = r;
    return 1;
}
const char *wm_layout_name(enum wm_layout mode) {
    switch (mode) {
    case WM_HORIZONTAL: return "horizontal";
    case WM_VERTICAL: return "vertical";
    case WM_MONOCLE: return "monocle";
    case WM_FLOATING: return "floating";
    default: return "unknown";
    }
}
int wm_parse_layout(const char *name, enum wm_layout *out) {
    if (!name || !out) return 0;
    for (int i = WM_HORIZONTAL; i <= WM_FLOATING; ++i)
        if (!strcmp(name, wm_layout_name((enum wm_layout)i))) {
            *out = (enum wm_layout)i; return 1;
        }
    return 0;
}
int wm_edition_layout(const char *name, enum wm_layout *out) {
    if (!name || !out) return 0;
    if (!strcmp(name, "lite") || !strcmp(name, "ultra")) *out = WM_HORIZONTAL;
    else if (!strcmp(name, "desktop")) *out = WM_FLOATING;
    else if (!strcmp(name, "gaming")) *out = WM_MONOCLE;
    else if (!strcmp(name, "developer")) *out = WM_VERTICAL;
    else return 0;
    return 1;
}
