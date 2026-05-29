# MPSC Ring Buffer

A multi-producer single-consumer (MPSC) lock-free ring buffer written in C23, built with Meson.

## Goal

Build a thread-safe ring buffer that safely handles **multiple concurrent producers** writing into a shared queue while **one consumer** drains it — without locks wherever possible, relying instead on C23 atomics for coordination.

The intended design:
- Slot-based storage with a fixed element size, allocated externally (no internal heap use)
- Producers atomically claim a write slot before copying data in, allowing them to operate concurrently without serialising through a mutex
- The single consumer reads from the tail without competing with other readers, making the pop path contention-free
- Built with Meson, linking against pthreads, and exercised under a multi-threaded test harness

## Current State

The core ring buffer logic is functional and correct for **single-threaded use**.

### What works

- Fixed-capacity, slot-based ring buffer (`RingBuffer` in `include/ring.h`)
- External memory ownership — the caller provides the backing buffer; the ring holds no heap allocation
- `rb_push` / `rb_pop` using `memcpy`, with full and empty guards via index arithmetic (indices are allowed to grow monotonically; wrapping is done with `% capacity`, which keeps full/empty detection unambiguous)
- A concrete `Message` payload type (`include/message.h`) used to exercise the buffer in `src/main.c`
- Meson build configured for C23 (`c_std=c2x`), warning level 3, and with `threads` declared as a dependency

### What is missing

| Goal | Status |
|---|---|
| Atomic `write_idx` / `read_idx` | Not yet — both are plain `u32` |
| Per-slot claim mechanism for concurrent producers | Not implemented |
| Lock-free producer path | Not implemented |
| Multi-threaded demo / stress test | Not implemented |
| `threads_dep` actually used in source | Declared in `meson.build` but no `<threads.h>` or `<stdatomic.h>` usage yet |

The `threads` dependency in `meson.build` is a forward declaration of intent — no source file currently uses it.

## Building

```sh
meson setup build
cd build && ninja
./ring_demo
```

## Project layout

```
include/
  types.h      — fixed-width integer typedefs
  message.h    — example payload type (Message)
  ring.h       — RingBuffer struct and API
src/
  ring.c       — push / pop implementation
  message.c    — message_type_str helper
  main.c       — single-threaded demo
meson.build
```
