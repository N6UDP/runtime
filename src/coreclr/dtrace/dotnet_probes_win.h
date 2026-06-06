/*
 * dotnet_probes_win.h — Windows USDT probe stubs for CoreCLR
 *
 * On Windows, DTrace 1.13.1 supports `dtrace -h` (header generation) but
 * NOT `dtrace -G` (the post-link step that resolves __dtrace_* symbols).
 *
 * This header provides:
 *   1. Stub implementations of all __dtrace_dotnet___* extern functions
 *   2. IS_ENABLED stubs that always return 1 (probes always fire)
 *   3. #include of the dtrace-generated header (dotnet_probes_gen.h)
 *
 * DTrace traces these stub functions via the pid provider at runtime:
 *   dtrace -n 'pid$target:MODULE:_dtrace_dotnet___gc__begin:entry { ... }'
 *
 * The stub functions are NOT no-ops in the dtrace -G sense (NOPs that get
 * patched). They are real function calls that DTrace intercepts at entry.
 * This means there is a small overhead per probe call (~1 function call),
 * but it is negligible compared to the GC/JIT operations being traced.
 *
 * IMPORTANT: The binary must export these symbols for DTrace visibility.
 * Use __declspec(dllexport) (MSVC) or -Wl,--export-all-symbols (MinGW).
 */

#ifndef _DOTNET_PROBES_WIN_H
#define _DOTNET_PROBES_WIN_H

#ifdef _WIN32

#include <stdint.h>

/* Define _DTRACE_VERSION so the generated header uses the active probe path */
#ifndef _DTRACE_VERSION
#define _DTRACE_VERSION 1
#endif

/* Include the dtrace -h generated header (post-processed by build-windows.ps1) */
#include "dotnet_probes_gen.h"

/*
 * Export annotation: ensures symbols are in the PE export table.
 * DTrace's pid provider on Windows requires exported symbols.
 */
#ifdef _MSC_VER
#define DTRACE_STUB_EXPORT __declspec(dllexport)
#else
#define DTRACE_STUB_EXPORT __attribute__((visibility("default")))
#endif

/* Prevent the compiler from optimizing away these "empty" functions.
 * The function body must survive optimization so DTrace can set breakpoints. */
#ifdef _MSC_VER
#pragma optimize("", off)
#endif

/* === Probe fire stubs ===
 * Each stub matches the extern declaration in the generated header.
 * The function body is intentionally empty — DTrace intercepts at entry. */

DTRACE_STUB_EXPORT void __dtrace_dotnet___gc__begin(uint32_t a, uint32_t b, uint32_t c)
    { (void)a; (void)b; (void)c; }
DTRACE_STUB_EXPORT void __dtrace_dotnet___gc__end(uint32_t a, uint64_t b)
    { (void)a; (void)b; }
DTRACE_STUB_EXPORT void __dtrace_dotnet___gc__suspend__begin(uint32_t a, uint32_t b)
    { (void)a; (void)b; }
DTRACE_STUB_EXPORT void __dtrace_dotnet___gc__suspend__end(uint32_t a, uint32_t b)
    { (void)a; (void)b; }
DTRACE_STUB_EXPORT void __dtrace_dotnet___method__compile__begin(
    char* a, uint64_t b, char* c, uint64_t d, char* e, uint64_t f, uint64_t g)
    { (void)a; (void)b; (void)c; (void)d; (void)e; (void)f; (void)g; }
DTRACE_STUB_EXPORT void __dtrace_dotnet___method__compile__end(
    char* a, uint64_t b, char* c, uint64_t d, char* e, uint64_t f,
    uint64_t g, uint32_t h, uint64_t i)
    { (void)a; (void)b; (void)c; (void)d; (void)e; (void)f; (void)g; (void)h; (void)i; }
DTRACE_STUB_EXPORT void __dtrace_dotnet___exception__throw(
    char* a, uint64_t b, char* c, uint64_t d, uint64_t e)
    { (void)a; (void)b; (void)c; (void)d; (void)e; }
DTRACE_STUB_EXPORT void __dtrace_dotnet___thread__start(
    uint64_t a, uint64_t b, char* c, uint64_t d, uint32_t e)
    { (void)a; (void)b; (void)c; (void)d; (void)e; }
DTRACE_STUB_EXPORT void __dtrace_dotnet___thread__stop(
    uint64_t a, uint64_t b, char* c, uint64_t d, uint32_t e)
    { (void)a; (void)b; (void)c; (void)d; (void)e; }
DTRACE_STUB_EXPORT void __dtrace_dotnet___method__entry(
    char* a, uint64_t b, char* c, uint64_t d)
    { (void)a; (void)b; (void)c; (void)d; }
DTRACE_STUB_EXPORT void __dtrace_dotnet___method__return(
    char* a, uint64_t b, char* c, uint64_t d)
    { (void)a; (void)b; (void)c; (void)d; }
DTRACE_STUB_EXPORT void __dtrace_dotnet___gc__heap__summary(
    uint64_t a, uint64_t b, uint64_t c, uint64_t d,
    uint64_t e, uint64_t f, uint64_t g)
    { (void)a; (void)b; (void)c; (void)d; (void)e; (void)f; (void)g; }
DTRACE_STUB_EXPORT void __dtrace_dotnet___monitor__contended__enter(
    uint64_t a, char* b, uint64_t c)
    { (void)a; (void)b; (void)c; }
DTRACE_STUB_EXPORT void __dtrace_dotnet___monitor__contended__exit(
    uint64_t a, char* b, uint64_t c, uint64_t d)
    { (void)a; (void)b; (void)c; (void)d; }
DTRACE_STUB_EXPORT void __dtrace_dotnet___assembly__load(
    char* a, uint64_t b, char* c, uint64_t d, uint64_t e)
    { (void)a; (void)b; (void)c; (void)d; (void)e; }
DTRACE_STUB_EXPORT void __dtrace_dotnet___class__load(
    char* a, uint64_t b, char* c, uint64_t d, uint64_t e, uint64_t f)
    { (void)a; (void)b; (void)c; (void)d; (void)e; (void)f; }

/* === IS_ENABLED stubs (always return 1 — probes always fire) === */

DTRACE_STUB_EXPORT int __dtraceenabled_dotnet___gc__begin(void) { return 1; }
DTRACE_STUB_EXPORT int __dtraceenabled_dotnet___gc__end(void) { return 1; }
DTRACE_STUB_EXPORT int __dtraceenabled_dotnet___gc__suspend__begin(void) { return 1; }
DTRACE_STUB_EXPORT int __dtraceenabled_dotnet___gc__suspend__end(void) { return 1; }
DTRACE_STUB_EXPORT int __dtraceenabled_dotnet___method__compile__begin(void) { return 1; }
DTRACE_STUB_EXPORT int __dtraceenabled_dotnet___method__compile__end(void) { return 1; }
DTRACE_STUB_EXPORT int __dtraceenabled_dotnet___exception__throw(void) { return 1; }
DTRACE_STUB_EXPORT int __dtraceenabled_dotnet___thread__start(void) { return 1; }
DTRACE_STUB_EXPORT int __dtraceenabled_dotnet___thread__stop(void) { return 1; }
DTRACE_STUB_EXPORT int __dtraceenabled_dotnet___method__entry(void) { return 1; }
DTRACE_STUB_EXPORT int __dtraceenabled_dotnet___method__return(void) { return 1; }
DTRACE_STUB_EXPORT int __dtraceenabled_dotnet___gc__heap__summary(void) { return 1; }
DTRACE_STUB_EXPORT int __dtraceenabled_dotnet___monitor__contended__enter(void) { return 1; }
DTRACE_STUB_EXPORT int __dtraceenabled_dotnet___monitor__contended__exit(void) { return 1; }
DTRACE_STUB_EXPORT int __dtraceenabled_dotnet___assembly__load(void) { return 1; }
DTRACE_STUB_EXPORT int __dtraceenabled_dotnet___class__load(void) { return 1; }

#ifdef _MSC_VER
#pragma optimize("", on)
#endif

#endif /* _WIN32 */
#endif /* _DOTNET_PROBES_WIN_H */
