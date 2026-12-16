#ifndef OMEGA_LAYOUT_H
#define OMEGA_LAYOUT_H
#include <stddef.h>
enum wm_layout { WM_HORIZONTAL, WM_VERTICAL, WM_MONOCLE, WM_FLOATING };
struct wm_rect { int x, y, width, height; };
int wm_layout_rect(enum wm_layout mode, int width, int height, size_t count,
                   size_t index, struct wm_rect *out);
const char *wm_layout_name(enum wm_layout mode);
int wm_parse_layout(const char *name, enum wm_layout *out);
int wm_edition_layout(const char *name, enum wm_layout *out);
#endif
