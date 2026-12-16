#!/bin/sh
set -eu
tmp=$(mktemp -d)
server= wm= client=
cleanup() {
  for pid in "$client" "$wm" "$server"; do
    if [ -n "$pid" ]; then kill "$pid" 2>/dev/null || true; wait "$pid" 2>/dev/null || true; fi
  done
  rm -rf "$tmp"
}
trap cleanup EXIT
trap 'exit 1' HUP INT TERM
Xvfb -displayfd 3 -screen 0 800x600x24 -nolisten tcp 3>"$tmp/display" >"$tmp/xvfb.log" 2>&1 & server=$!
wait_for() {
  i=0
  until "$@"; do
    i=$((i+1)); [ "$i" -lt 50 ] || { echo "Failed: $*"; cat "$tmp/wm.log" "$tmp/client.log" 2>/dev/null || true; return 1; }
    sleep .1
  done
}
wait_for test -s "$tmp/display"
DISPLAY=":$(cat "$tmp/display")"; export DISPLAY
./build/omega-wm --layout floating >"$tmp/wm.log" 2>&1 & wm=$!
wait_for grep -q 'event loop ready' "$tmp/wm.log"
./build/protocol-client >"$tmp/client.log" 2>&1 & client=$!
visible() { xdotool search --onlyvisible --name '^omega-protocol-fixture$' >/dev/null 2>&1; }
wait_for visible
w=$(xdotool search --onlyvisible --name '^omega-protocol-fixture$' | head -n1)
has_time() { xprop -id "$w" _OMEGA_TEST_FOCUS_TIME | grep -Eq '= [1-9][0-9]*$'; }
focused() { [ "$(xdotool getwindowfocus 2>/dev/null)" = "$w" ]; }
clicked() { xprop -id "$w" _OMEGA_TEST_CLICKS | grep -Eq '= [1-9][0-9]*$'; }
wait_for has_time
wait_for focused
xdotool mousemove --window "$w" 30 30 click 1
wait_for clicked
# Client advertises only TAKE_FOCUS, not DELETE_WINDOW.
xdotool key alt+F4
sleep .2
kill -0 "$client"
xwininfo -id "$w" >/dev/null
echo 'PASS: nonzero WM_TAKE_FOCUS timestamp, client-managed focus, click delivery, no forced close'
