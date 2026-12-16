#!/bin/sh
set -eu
tmp=$(mktemp -d)
server= wm= a= b= c=
cleanup() {
  for pid in "$a" "$b" "$c" "$wm" "$server"; do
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
geometry() {
  i=0
  until xwininfo -name "$1" >"$tmp/window" 2>/dev/null &&
    grep -q "Width: $2$" "$tmp/window" && grep -q "Height: $3$" "$tmp/window"; do
    i=$((i+1)); [ "$i" -lt 50 ] || { cat "$tmp/window" "$tmp/wm.log" 2>/dev/null; return 1; }; sleep .1
  done
}
start_wm() {
  ./build/omega-wm "$@" >"$tmp/wm.log" 2>&1 & wm=$!
  i=0
  until grep -q 'event loop ready' "$tmp/wm.log"; do
    i=$((i+1)); [ "$i" -lt 50 ] || { cat "$tmp/wm.log"; return 1; }; sleep .1
  done
}
stop_wm() { kill "$wm"; wait "$wm" 2>/dev/null || true; wm=; }
./build/omega-wm --edition developer --print-config | grep -qx 'edition=developer layout=vertical'
./build/omega-wm --layout floating --edition developer --print-config | grep -qx 'edition=developer layout=floating'
if ./build/omega-wm --edition invalid --print-config; then exit 1; fi
xmessage -title omega-existing -geometry 200x100+20+20 existing & a=$!
geometry omega-existing 200 100
start_wm --layout vertical
geometry omega-existing 800 600
xmessage -title omega-new new & b=$!
geometry omega-existing 800 300
geometry omega-new 800 300
stop_wm
start_wm --layout monocle
geometry omega-existing 800 600
geometry omega-new 800 600
stop_wm
start_wm --edition desktop
xmessage -title omega-floating -geometry 220x120+30+40 floating & c=$!
geometry omega-floating 220 120
echo 'PASS: CLI validation/override, adoption, vertical, monocle, floating'
