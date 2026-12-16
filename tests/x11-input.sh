#!/bin/sh
set -eu
tmp=$(mktemp -d)
server= wm= a= b=
cleanup() {
  for pid in "$a" "$b" "$wm" "$server"; do
    if [ -n "$pid" ]; then kill "$pid" 2>/dev/null || true; fi
  done
  rm -rf "$tmp"
}
trap cleanup EXIT
trap 'exit 1' HUP INT TERM
Xvfb -displayfd 3 -screen 0 800x600x24 -nolisten tcp 3>"$tmp/display" >"$tmp/xvfb.log" 2>&1 & server=$!
i=0
while [ ! -s "$tmp/display" ]; do
  i=$((i+1)); [ "$i" -lt 50 ] || exit 1; sleep .1
done
DISPLAY=":$(cat "$tmp/display")"; export DISPLAY
./build/omega-wm --layout floating >"$tmp/wm.log" 2>&1 & wm=$!
i=0
until grep -q 'event loop ready' "$tmp/wm.log"; do
  i=$((i+1)); [ "$i" -lt 50 ] || { cat "$tmp/wm.log"; exit 1; }; sleep .1
done
wait_for() {
  i=0
  until "$@"; do i=$((i+1)); [ "$i" -lt 50 ] || { echo "Failed: $*"; return 1; }; sleep .1; done
}
window_exists() { xdotool search --onlyvisible --name "^$1$" >/dev/null 2>&1; }
focused() { [ "$(xdotool getwindowfocus 2>/dev/null)" = "$1" ]; }
geometry() {
  xwininfo -id "$1" >"$tmp/geometry" 2>/dev/null &&
    grep -Eq "Absolute upper-left X: +$2$" "$tmp/geometry" &&
    grep -Eq "Absolute upper-left Y: +$3$" "$tmp/geometry" &&
    grep -Eq "Width: +$4$" "$tmp/geometry" &&
    grep -Eq "Height: +$5$" "$tmp/geometry"
}
xmessage -title omega-input-a -geometry 200x100+20+20 A & a=$!
wait_for window_exists omega-input-a
wa=$(xdotool search --onlyvisible --name '^omega-input-a$' | head -n1)
wait_for focused "$wa"
xmessage -title omega-input-b -geometry 200x100+350+250 B & b=$!
wait_for window_exists omega-input-b
wb=$(xdotool search --onlyvisible --name '^omega-input-b$' | head -n1)
wait_for focused "$wb"
xprop -root _NET_SUPPORTED | grep -q _NET_ACTIVE_WINDOW
xprop -root _NET_SUPPORTING_WM_CHECK | grep -q 'window id'
xprop -root _NET_CLIENT_LIST | grep -q "$(printf '0x%x' "$wa")"
xprop -root _NET_CLIENT_LIST | grep -q "$(printf '0x%x' "$wb")"
xdotool mousemove --window "$wa" 10 10 click 1
wait_for focused "$wa"
xprop -root _NET_ACTIVE_WINDOW | grep -q "$(printf '0x%x' "$wa")"
xdotool key alt+Tab
wait_for focused "$wb"
# Compare relative geometry instead of assuming X border placement.
# xwininfo gives absolute client coordinates (same across the following steps).
xwininfo -id "$wa" >"$tmp/before"
left=$(awk '/Absolute upper-left X:/ {print $4}' "$tmp/before")
top=$(awk '/Absolute upper-left Y:/ {print $4}' "$tmp/before")
WIDTH=$(awk '/^  Width:/ {print $2}' "$tmp/before")
HEIGHT=$(awk '/^  Height:/ {print $2}' "$tmp/before")
xdotool mousemove --window "$wa" 30 30 keydown Alt_L mousedown 1 sleep .1 mousemove_relative -- 60 40 sleep .1 mouseup 1 keyup Alt_L
wait_for geometry "$wa" "$((left+60))" "$((top+40))" "$WIDTH" "$HEIGHT"
xdotool mousemove --window "$wa" 30 30 keydown Alt_L mousedown 3 sleep .1 mousemove_relative -- 40 30 sleep .1 mouseup 3 keyup Alt_L
wait_for geometry "$wa" "$((left+60))" "$((top+40))" "$((WIDTH+40))" "$((HEIGHT+30))"
xdotool key alt+1
wait_for geometry "$wa" 0 0 400 600
xdotool key alt+2
wait_for geometry "$wa" 0 0 800 300
# Cooperating clients advertise WM_DELETE_WINDOW; no forced kill fallback.
xprop -id "$wa" WM_PROTOCOLS | grep -q WM_DELETE_WINDOW
wait_for focused "$wa"
xdotool key alt+F4
gone() { ! xwininfo -id "$wa" >/dev/null 2>&1; }
wait_for gone
wait_for focused "$wb"
echo 'PASS: focus, click replay path, Alt-Tab, move, resize, layout shortcuts, EWMH properties, WM_DELETE_WINDOW, focus fallback'
