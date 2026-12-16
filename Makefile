CC ?= cc
CFLAGS ?= -O2
CPPFLAGS += $(shell pkg-config --cflags x11)
LDLIBS += $(shell pkg-config --libs x11)
WARN = -std=c11 -Wall -Wextra -Wpedantic -Werror
.PHONY: all test test-wayland stage clean
all: build/omega-wm
build/omega-wm: src/main.c src/layout.c src/layout.h
	mkdir -p build
	$(CC) $(CPPFLAGS) $(CFLAGS) $(WARN) src/main.c src/layout.c -o $@ $(LDLIBS)
build/layout-test: tests/layout.c src/layout.c src/layout.h
	mkdir -p build
	$(CC) $(CFLAGS) $(WARN) tests/layout.c src/layout.c -o $@
build/protocol-client: tests/protocol-client.c
	mkdir -p build
	$(CC) $(CPPFLAGS) $(CFLAGS) $(WARN) $< -o $@ $(LDLIBS)
test: all build/layout-test build/protocol-client
	./build/layout-test
	sh tests/x11-smoke.sh
	sh tests/x11-modes.sh
	sh tests/x11-input.sh
	sh tests/x11-protocol.sh
build/omega-wayland-probe: src/wayland-probe.c
	mkdir -p build
	$(CC) $(CFLAGS) $(WARN) $< -o $@ $$(pkg-config --cflags --libs wayland-server)
build/wayland-client: tests/wayland-client.c
	mkdir -p build
	$(CC) $(CFLAGS) $(WARN) $< -o $@ $$(pkg-config --cflags --libs wayland-client)
test-wayland: build/omega-wayland-probe build/wayland-client
	sh tests/wayland-smoke.sh
stage: all
	test -n "$(DESTDIR)" && test "$(DESTDIR)" != /
	install -D -m 755 build/omega-wm "$(DESTDIR)/usr/bin/omega-wm"
	install -D -m 644 README.md "$(DESTDIR)/usr/share/doc/omega-wm/README.md"
clean:
	rm -rf build
