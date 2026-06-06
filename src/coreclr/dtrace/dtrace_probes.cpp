// Licensed to the .NET Foundation under one or more agreements.
// The .NET Foundation licenses this file to you under the MIT license.

// dtrace_probes.cpp — USDT probe wrapper functions for method entry/exit.
// These live in libcoreclr.so so the USDT NOP sleds are in the ELF binary
// and discoverable by bpftrace. The JIT emits calls to these functions
// when DOTNET_DTraceMethodProbes=1 (same pattern as Java's
// SharedRuntime::dtrace_method_entry in libjvm.so).

#include "common.h"
#include "method.hpp"
#include "../dtrace/dotnet_probes.h"

#ifdef ENABLE_DTRACE

static const char* const kUnknown = "<unknown>";

// Build a fully-qualified class name ("Namespace.ClassName") into |buf|.
// Returns a pointer to a NUL-terminated C string that is valid for the
// duration of the probe fire — either |buf| (when namespace was prepended)
// or the raw |className| pointer (when no namespace is available).
//
// Safe to call on any MethodDesc the JIT hands us, including partially-
// initialized ones during early bootstrap.  Every dereference is guarded
// so the worst case is falling back to the short class name or "<unknown>".
static const char* BuildClassName(MethodDesc* pMD, char* buf, size_t bufLen)
{
    // --- guard 1: null MethodDesc ---
    if (pMD == NULL)
        return kUnknown;

    // --- guard 2: null / not-yet-wired MethodTable ---
    MethodTable* pMT = pMD->GetMethodTable();
    if (pMT == NULL)
        return kUnknown;

    // --- safe path: get namespace + class name ---
    LPCUTF8 pNamespace = NULL;
    LPCUTF8 className  = pMT->GetFullyQualifiedNameInfo(&pNamespace);

    // GetFullyQualifiedNameInfo returns NULL for arrays and on metadata failure.
    if (className == NULL)
        return kUnknown;

    // No namespace (NULL or empty string) — return short class name as-is.
    if (pNamespace == NULL || pNamespace[0] == '\0')
        return className;

    // Concatenate "Namespace.ClassName" into the caller-provided buffer.
    // Use manual copy instead of snprintf — this function may be called
    // with a misaligned stack (injected by the JIT before the first basic
    // block), and libc's snprintf uses SSE movaps which requires 16-byte
    // stack alignment.
    size_t nsLen  = strlen(pNamespace);
    size_t clsLen = strlen(className);
    if (nsLen + 1 + clsLen >= bufLen)
        return className;  // truncation — fall back to short name

    memcpy(buf, pNamespace, nsLen);
    buf[nsLen] = '.';
    memcpy(buf + nsLen + 1, className, clsLen);
    buf[nsLen + 1 + clsLen] = '\0';

    return buf;
}

// Called by JIT-emitted code in method prologues.
// The JIT loads compMethodHnd into ARG_0 before the call.
EXTERN_C void STDCALL DotnetMethodEntryProbe(MethodDesc* pMD)
{
    char fqn[512];
    const char* className  = BuildClassName(pMD, fqn, sizeof(fqn));
    const char* methodName = (pMD != NULL) ? pMD->GetName() : kUnknown;
    if (methodName == NULL)
        methodName = kUnknown;

    DOTNET_PROBE_METHOD_ENTRY(className, (uint64_t)strlen(className),
                              methodName, (uint64_t)strlen(methodName));
}

// Called by JIT-emitted code before method returns.
EXTERN_C void STDCALL DotnetMethodReturnProbe(MethodDesc* pMD)
{
    char fqn[512];
    const char* className  = BuildClassName(pMD, fqn, sizeof(fqn));
    const char* methodName = (pMD != NULL) ? pMD->GetName() : kUnknown;
    if (methodName == NULL)
        methodName = kUnknown;

    DOTNET_PROBE_METHOD_RETURN(className, (uint64_t)strlen(className),
                               methodName, (uint64_t)strlen(methodName));
}

#endif // ENABLE_DTRACE
