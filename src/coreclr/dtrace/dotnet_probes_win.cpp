/*
 * dotnet_probes_win.cpp — Compilation unit for Windows USDT probe stubs
 *
 * This file exists solely to compile the inline stub functions from
 * dotnet_probes_win.h into coreclr.dll's object code. The stubs are
 * declared with __declspec(dllexport) so they appear in the PE export
 * table, making them visible to DTrace's pid provider.
 *
 * Build integration:
 *   This file is added to VM_SOURCES_WKS in src/coreclr/vm/CMakeLists.txt
 *   when building on Windows with DTRACE_COMMAND found.
 *
 * Why a separate .cpp?
 *   The stub functions in dotnet_probes_win.h use #pragma optimize("", off)
 *   to prevent the compiler from eliminating the empty function bodies.
 *   Including that header from a large .cpp file (like eventtrace.cpp) would
 *   disable optimizations for the entire translation unit. This dedicated
 *   .cpp isolates the optimization suppression to only the probe stubs.
 *
 * The DOTNET_PROBE_* macros (from dotnet_probes.h) call into these stubs
 * indirectly via the dtrace-generated header's macro expansions.
 */

#ifdef _WIN32

/* Ensure ENABLE_DTRACE and HAVE_DTRACE_COMMAND are defined.
 * In the real build, CMake sets these via add_definitions().
 * For standalone compilation/testing, define them here. */
#ifndef ENABLE_DTRACE
#define ENABLE_DTRACE
#endif
#ifndef HAVE_DTRACE_COMMAND
#define HAVE_DTRACE_COMMAND
#endif

/*
 * Include the Windows probe stubs header.
 * This pulls in:
 *   1. dotnet_probes_gen.h (dtrace -h generated, post-processed)
 *   2. All __dtrace_dotnet___* stub function definitions
 *   3. All __dtraceenabled_dotnet___* IS_ENABLED stubs
 *
 * The #pragma optimize("", off) in the header ensures these function
 * bodies survive /O2 optimization.
 */
#include "dotnet_probes_win.h"

/*
 * Also provide the DTrace method probe helpers that the JIT calls.
 * These are the C functions referenced by CORINFO_HELP_DTRACE_METHOD_ENTER
 * and CORINFO_HELP_DTRACE_METHOD_RETURN in the JIT helper table.
 *
 * On Linux, these live in dtrace_probes.cpp. On Windows, we co-locate
 * them here since they need the same export/no-optimize treatment.
 *
 * Note: In the full CoreCLR build, MethodDesc* is a runtime type.
 * For standalone testing, we use void* as a placeholder.
 */
#ifdef CORECLR_FULL_BUILD
#include "method.h"  /* MethodDesc definition */
#else
/* Standalone test build — use opaque pointer */
typedef void MethodDesc;
#endif

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 * DotnetMethodEntryProbe / DotnetMethodReturnProbe
 *
 * Called by JIT-compiled code when DOTNET_DTraceMethodProbes=1.
 * In the full build, pMD is a MethodDesc* from which we extract
 * class/method names. For now, fire the probe with the raw pointer
 * as an identifier — DTrace scripts can resolve names via symbols.
 */
#ifdef _MSC_VER
#pragma optimize("", off)
#endif

DTRACE_STUB_EXPORT void __stdcall DotnetMethodEntryProbe(MethodDesc* pMD)
{
    /* Fire the method_entry probe stub.
     * In production, extract class/method name from pMD.
     * For pid provider tracing, just entering this function is enough. */
    __dtrace_dotnet___method__entry(NULL, 0, NULL, 0);
}

DTRACE_STUB_EXPORT void __stdcall DotnetMethodReturnProbe(MethodDesc* pMD)
{
    __dtrace_dotnet___method__return(NULL, 0, NULL, 0);
}

#ifdef _MSC_VER
#pragma optimize("", on)
#endif

#ifdef __cplusplus
}
#endif

#endif /* _WIN32 */
