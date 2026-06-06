# CoreCLR DTrace/USDT Probes

USDT (Userland Statically Defined Tracing) probes for the .NET runtime. These enable zero-overhead observability of GC, JIT, exceptions, and threads via `bpftrace`, `bcc`, and `libbpf` on Linux.

## Files

| File | Purpose |
|------|---------|
| `dotnet.d` | DTrace provider definition — declares the `dotnet` provider and its probes |
| `dotnet_probes.h` | Wrapper macros for use in CoreCLR source — `#include` this at probe call sites |
| `CMakeLists.txt` | Build integration — detects USDT support and sets `ENABLE_DTRACE` |

## Enabling USDT Probes

**Linux (primary):** Install `systemtap-sdt-dev` (Debian/Ubuntu) or `systemtap-sdt-devel` (Fedora/RHEL) to provide `sys/sdt.h`. CMake will detect it automatically and define `ENABLE_DTRACE`.

**Windows:** No-op in Phase 1. ETW already provides equivalent tracing via `dtrace -n 'etw:Microsoft-Windows-DotNETRuntime:*'`.

## Usage at Call Sites

```c
#include "dotnet_probes.h"

// Next to an existing FireEtwGCStart_V2() call:
DOTNET_PROBE_GC_BEGIN(generation, reason, type);
```

When `ENABLE_DTRACE` is not defined, all `DOTNET_PROBE_*()` macros compile to nothing.

## Consuming Probes

```sh
# List available probes
bpftrace -l 'usdt:./dotnet:dotnet:*'

# Trace GC events
bpftrace -e 'usdt:./dotnet:dotnet:gc_begin { printf("GC gen %d\n", arg0); }'
```

## Phase 1 Probes

| Probe | Category | Arguments |
|-------|----------|-----------|
| `gc-begin` | GC | generation, reason, type |
| `gc-end` | GC | generation, pause_duration_ns |
| `gc-suspend-begin` | GC | reason, generation |
| `gc-suspend-end` | GC | reason, generation |
| `method-compile-begin` | JIT | class, method, signature, method_id |
| `method-compile-end` | JIT | class, method, signature, method_id, success, code_size |
| `exception-throw` | Exception | type, message, thread_id |
| `thread-start` | Thread | managed_id, os_id, name, is_threadpool |
| `thread-stop` | Thread | managed_id, os_id, name, is_threadpool |
