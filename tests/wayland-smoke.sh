#!/bin/sh
set -eu
tmp=$(mktemp -d)
server=
cleanup() {
    if [ -n "$server" ]; then kill "$server" 2>/dev/null || true; wait "$server" 2>/dev/null || true; fi
    rm -rf "$tmp"
}
trap cleanup EXIT
trap 'exit 1' HUP INT TERM
chmod 700 "$tmp"
XDG_RUNTIME_DIR="$tmp"; export XDG_RUNTIME_DIR
./build/omega-wayland-probe >"$tmp/socket-name" & server=$!
i=0
while [ ! -s "$tmp/socket-name" ]; do
    i=$((i+1)); [ "$i" -lt 50 ] || exit 1; sleep .1
done
socket=$(cat "$tmp/socket-name")
test -S "$tmp/$socket"
timeout 5 ./build/wayland-client "$socket"
kill "$server"; wait "$server"; server=
test ! -S "$tmp/$socket"
