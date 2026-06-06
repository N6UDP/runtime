/* dotnet.d — .NET Runtime USDT Provider Definition */
/* Provider: dotnet */
/* Target: CoreCLR (dotnet/runtime) */
/* Phase 1: 9 probes. Keep it small. */

provider dotnet {
    /* === GC Lifecycle (4 probes) === */
    probe gc__begin(uint32_t, uint32_t, uint32_t);       /* generation, reason, type */
    probe gc__end(uint32_t, uint64_t);                    /* generation, pause_duration_ns */
    probe gc__suspend__begin(uint32_t, uint32_t);         /* reason, generation */
    probe gc__suspend__end(uint32_t, uint32_t);           /* reason, generation */

    /* === JIT Compilation (2 probes) === */
    probe method__compile__begin(char*, uint64_t, char*, uint64_t, char*, uint64_t, uint64_t);
    /* class_name, class_name_len, method_name, method_name_len, signature, sig_len, method_id */

    probe method__compile__end(char*, uint64_t, char*, uint64_t, char*, uint64_t, uint64_t, uint32_t, uint64_t);
    /* class_name, class_name_len, method_name, method_name_len, signature, sig_len, method_id, success, native_code_size */

    /* === Exception Handling (1 probe) === */
    probe exception__throw(char*, uint64_t, char*, uint64_t, uint64_t);
    /* exception_type, type_len, message, message_len, thread_id */

    /* === Thread Lifecycle (2 probes) === */
    probe thread__start(uint64_t, uint64_t, char*, uint64_t, uint32_t);
    /* managed_thread_id, os_thread_id, thread_name, name_len, is_threadpool */

    probe thread__stop(uint64_t, uint64_t, char*, uint64_t, uint32_t);

    /* === Method Entry/Exit (gated by DOTNET_DTraceMethodProbes=1) === */
    probe method__entry(char*, uint64_t, char*, uint64_t);
    /* class_name, class_name_len, method_name, method_name_len */

    probe method__return(char*, uint64_t, char*, uint64_t);
    /* class_name, class_name_len, method_name, method_name_len */

    /* managed_thread_id, os_thread_id, thread_name, name_len, is_threadpool */

    /* === Tier 2 — uncomment when needed ===
    probe gc__heap__summary(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
    probe compiled__method__load(char*, uint64_t, char*, uint64_t, void*, uint64_t);
    probe assembly__load(char*, uint64_t, char*, uint64_t, uint64_t);
    probe class__load(char*, uint64_t, char*, uint64_t, uint64_t, uint64_t);
    probe object__alloc(char*, uint64_t, uint64_t, uint64_t);
    probe monitor__contended__enter(uint64_t, char*, uint64_t);  /* SHELVED: needs native QCall bridge */
    probe monitor__contended__exit(uint64_t, char*, uint64_t, uint64_t);  /* SHELVED: needs native QCall bridge */
    */
};

#pragma D attributes Evolving/Evolving/Common provider dotnet provider
#pragma D attributes Private/Private/Unknown provider dotnet module
#pragma D attributes Private/Private/Unknown provider dotnet function
#pragma D attributes Evolving/Evolving/Common provider dotnet name
#pragma D attributes Evolving/Evolving/Common provider dotnet args
