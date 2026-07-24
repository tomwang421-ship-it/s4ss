.PHONY: linux-source seed-kernel source-image toolchain-image pi-runtime builder-initramfs inner system test-inner test-full-source test-pi test-builder test-outer test-outer-pi test-outer-shell test check clean

linux-source:
	scripts/fetch-linux
	scripts/prepare-linux-source

seed-kernel: linux-source
	scripts/build-seed-kernel

source-image: seed-kernel
	scripts/build-source-image

toolchain-image: seed-kernel
	scripts/build-toolchain-image

pi-runtime:
	scripts/build-pi-runtime

builder-initramfs:
	scripts/build-builder-initramfs

inner: pi-runtime
	scripts/build-inner-initramfs

system: seed-kernel source-image toolchain-image pi-runtime
	scripts/build-system

test-inner: seed-kernel inner
	scripts/test-inner-qemu

test-full-source: seed-kernel inner
	scripts/test-full-source-agent

test-pi: seed-kernel inner
	scripts/test-pi-agent-qemu

test-builder: seed-kernel source-image toolchain-image builder-initramfs
	scripts/test-builder-qemu

test-outer: seed-kernel system
	scripts/test-outer-qemu

test-outer-pi: seed-kernel source-image toolchain-image pi-runtime
	scripts/test-outer-pi-qemu

test-outer-shell: seed-kernel system
	scripts/test-outer-shell-qemu

test: test-inner test-full-source test-pi test-builder test-outer test-outer-pi test-outer-shell

check:
	sh -n inner/init inner/agent/pi-evolve scripts/build-inner-initramfs \
		scripts/run-inner-qemu scripts/test-inner-qemu nucleus/evolver-nucleus \
		scripts/build-system scripts/run-outer-qemu scripts/test-outer-qemu \
		scripts/fetch-linux scripts/prepare-linux-source scripts/build-seed-kernel
	sh -n scripts/build-source-image scripts/test-full-source-agent
	sh -n builder/build-kernel scripts/build-toolchain-image
	sh -n builder/init scripts/build-builder-initramfs scripts/test-builder-qemu
	sh -n scripts/build-pi-runtime
	sh -n scripts/test-pi-agent-qemu
	sh -n scripts/test-outer-pi-qemu
	sh -n scripts/test-outer-shell-qemu
	python3 -m py_compile tests/mock_openai.py

clean:
	rm -rf build dist
