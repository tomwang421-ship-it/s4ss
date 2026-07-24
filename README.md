# Evolver Linux

Evolver Linux is a verified two-level Linux self-evolution prototype:

```text
host
└── outer QEMU (KVM when available)
    └── Linux kernel 1 + trusted nucleus
        ├── persistent last-known-good store
        ├── UID-1000 isolated kernel builder
        └── nested QEMU
            └── Linux kernel 2 + user shell + real Pi CLI
                ├── complete writable Linux source
                ├── writable evolvable Pi harness
                ├── proposal mailbox
                └── persistent Pi memory/config
```

The build pins kernel.org Linux 6.12.96, Node.js 24.18.0, and Pi 0.81.1.
Kernel 2 runs Pi against its complete source tree and the live harness at
`.evolver/harness/pi-evolve`. Kernel 1 alone validates proposals, builds a new
bzImage, boots it under probation, and atomically promotes it or restores the
last-known-good generation.

## Build and test

```sh
make test
```

The suite verifies real Linux boot, the full source/harness boundary, the real
Pi CLI and its tool call, an isolated real Kbuild, the user-facing nested shell,
promotion, validation rejection, panic and watchdog rollback, recovery, stable
agent identity, and persistent generation 1 → 2 → 3 lineage. Tests requiring
the full outer lifecycle report `SKIP` if `/dev/kvm` is unavailable; this is not
reported as a pass.

The real-Pi tests use a loopback-only deterministic OpenAI-compatible model
stub. The model is the test double; `/opt/pi/bin/pi`, its model protocol, tool
execution, source mutation, and both QEMU layers are real.

## Configure a model and run

Pi configuration enters only through the nucleus-owned agent-memory device.
Prepare a directory containing at least `provider` and `model`, plus Pi's
`models.json` and/or authentication configuration. Then build the system:

```sh
EVOLVER_PI_CONFIG=/secure/path/to/pi-config make system
scripts/run-outer-qemu pass
```

Credentials are not included when `EVOLVER_PI_CONFIG` is omitted. The layout in
`tests/pi-memory/pi` is a credential-free example for a custom OpenAI-compatible
provider; it points at the test server rather than a production model.

To expose the selected kernel 2 directly to the user's terminal through kernel
1, run:

```sh
scripts/run-outer-qemu shell
```

Exit the inner shell to shut down kernel 2 and then kernel 1 cleanly.

Useful focused gates:

```sh
make test-pi          # real Pi in a direct kernel 2 VM
make test-outer-pi    # real Pi → kernel 1 build/probation/promotion
make test-outer       # promotion plus fault rollback and persistent lineage
make test-outer-shell # user console reaches the nested kernel 2 shell
```

See [docs/architecture.md](docs/architecture.md) for trust boundaries and the
exact completion evidence.
