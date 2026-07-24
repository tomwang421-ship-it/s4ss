# Architecture and completion evidence

## Runtime authority

The host assembles artifacts and launches outer QEMU. After boot, Linux kernel
1's nucleus owns generation selection, proposal validation, compilation,
probation policy, promotion, rollback, history, and the atomic last-known-good
pointer. The host never performs those decisions on its behalf.

Linux kernel 2 is a real bzImage in nested QEMU. Its PID 1 mounts three virtio
devices:

| Device | Inner mount | Purpose |
|---|---|---|
| source workspace | `/source` | Disposable writable copy of the selected generation's complete Linux source and `.evolver/harness/pi-evolve` |
| proposal mailbox | `/proposal` | Bounded changed-path list, hashes, and candidate manifest |
| agent memory | `/memory` | Stable identity plus Pi model configuration, state, and journal |

The trusted generation store is never attached to kernel 2. A compromised
generation can damage only disposable input and its proposal. Kernel 1 checks
lineage, canonical agent identity, safe paths, file count, hashes, version, and
manifest shape before building.

## Evolution lifecycle

1. Kernel 1 mounts the persistent store and selects generation N from `state/lkg`.
2. It materializes the full source baseline plus all accepted lineage overlays.
3. It boots N in nested QEMU. Kernel 2 exposes its workload/shell and runs the
   real Pi CLI from its persistent configuration.
4. Pi may edit both Linux and its harness. It records every intended changed
   path and the harness produces a hashed proposal.
5. Kernel 1 validates the proposal without trusting kernel 2's verdict.
6. A UID-1000 `no_new_privs` chroot builds with a read-only toolchain, no store
   mount, and a watchdog. A trusted seed Kbuild cache comes from that read-only
   image after the agent-writable output is cleared; Kbuild recompiles changed
   inputs.
7. Kernel 1 installs the result as `candidate`, atomically records `pending`,
   and boots the candidate with a clean probation userspace.
8. Nucleus-owned kernel markers, PID 1, workload, exit status, and watchdog
   decide promotion. Any failure marks the candidate rejected and boots N in
   recovery mode.
9. A `pending` record found after interruption is treated as failed probation,
   so the previous last-known-good generation remains authoritative.

The `shell` scenario is separate from evolution: kernel 1 runs nested QEMU in
the foreground and connects kernel 2's serial shell to the user's outer-QEMU
terminal.

## Verified gates

The following gates passed in this workspace:

- `test-inner-qemu`: real Linux reaches inner PID 1; the fixture harness mutates
  source and returns a persisted hashed proposal.
- `test-full-source-agent`: the running writable harness sees the complete
  pinned kernel.org source tree.
- `test-pi-agent-qemu`: the bundled real Pi 0.81.1 CLI reaches a model, accepts
  a `bash` tool call inside kernel 2, edits Linux, and produces generation 2.
- `test-builder-qemu`: the UID-1000 isolated builder runs a genuine Kbuild and
  emits a Linux x86 bzImage.
- `test-outer-pi-qemu`: real Pi runs in nested kernel 2, crosses both QEMU
  network layers, proposes an edit, and kernel 1 builds, probation-boots, and
  promotes it as the new last-known-good generation.
- `test-outer-qemu`: kernel 1 passes normal promotion, corrupted-manifest
  rejection, panic rollback, hang/watchdog rollback, recovery boot, stable
  identity, and persistent generation 1 → 2 → 3 lineage.
- `test-outer-shell-qemu`: the user's terminal reaches kernel 2's interactive
  shell through kernel 1 and both QEMU layers.

The outer gates require KVM and explicitly skip when it is absent. They passed
when run with KVM access in the managed environment; direct kernel 2 and builder
gates also pass under TCG.
