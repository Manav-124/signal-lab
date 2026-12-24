CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic -Werror
CPPFLAGS += -Iinclude
LDLIBS += -lm

.PHONY: all test demo clean
all: build/demo build/test_signal

build:
	mkdir -p build

build/demo: src/signal_lab.c examples/demo.c include/signal_lab.h | build
	$(CC) $(CPPFLAGS) $(CFLAGS) src/signal_lab.c examples/demo.c -o $@ $(LDLIBS)

build/test_signal: src/signal_lab.c tests/test_signal.c include/signal_lab.h | build
	$(CC) $(CPPFLAGS) $(CFLAGS) src/signal_lab.c tests/test_signal.c -o $@ $(LDLIBS)

test: build/test_signal
	./build/test_signal

demo: build/demo
	./build/demo

clean:
	rm -rf build
