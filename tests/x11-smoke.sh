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
Xvfb -displayfd 3 -screen 0 800x600x24 -nolisten tcp 3>"$tmp/display" >"$tmp/xvfb.log" 2>&1 &
server=$!
i=0
while [ ! -s "$tmp/display" ]; do
  i=$((i+1)); [ "$i" -lt 50 ] || { cat "$tmp/xvfb.log"; exit 1; }
  sleep .1
done
DISPLAY=":$(cat "$tmp/display")"; export DISPLAY
./build/omega-wm --version | grep -q '^omega-wm '
./build/omega-wm >"$tmp/wm.log" 2>&1 & wm=$!
i=0
while ! grep -q 'event loop ready' "$tmp/wm.log"; do
  i=$((i+1)); [ "$i" -lt 50 ] || { cat "$tmp/wm.log"; exit 1; }
  sleep .1
done
if timeout 3 ./build/omega-wm >"$tmp/second.log" 2>&1; then
  echo "Second WM unexpectedly succeeded"; exit 1
fi
grep -q 'Another window manager' "$tmp/second.log"
xmessage -name omega-a -title omega-a alpha & a=$!
xmessage -name omega-b -title omega-b beta & b=$!
i=0
while :; do
  if xwininfo -name omega-a >"$tmp/a" 2>/dev/null &&
     xwininfo -name omega-b >"$tmp/b" 2>/dev/null &&
     grep -q 'Width: 400' "$tmp/a" && grep -q 'Width: 400' "$tmp/b"; then break; fi
  i=$((i+1)); [ "$i" -lt 50 ] || { cat "$tmp/wm.log" "$tmp/a" "$tmp/b"; exit 1; }
  sleep .1
done
kill "$a"; wait "$a" 2>/dev/null || true; a=
i=0
until xwininfo -name omega-b >"$tmp/b" 2>/dev/null && grep -q 'Width: 800' "$tmp/b"; do
  i=$((i+1)); [ "$i" -lt 50 ] || exit 1
  sleep .1
done
echo 'PASS: version, exclusive ownership, two-window tiling, removal/reflow'
