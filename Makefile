.PHONY: run build setup

setup:
	CC=clang meson setup build

build:
	ninja -C build

run: build
	./build/ring_demo
