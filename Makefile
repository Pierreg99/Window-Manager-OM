CC ?= cc
CFLAGS ?= -O2
CPPFLAGS += $(shell pkg-config --cflags x11)
LDLIBS += $(shell pkg-config --libs x11)
.PHONY: all test clean
all: build/omega-wm
build/omega-wm: src/main.c
	mkdir -p build
	$(CC) $(CPPFLAGS) $(CFLAGS) -std=c11 -Wall -Wextra -Wpedantic -Werror $< -o $@ $(LDLIBS)
test: all
	sh tests/x11-smoke.sh
clean:
	rm -rf build
