<#
.SYNOPSIS
    Generates and post-processes the USDT probe header for Windows DTrace.

.DESCRIPTION
    Runs `dtrace -h -s dotnet.d` to generate the C header with probe macros,
    then applies MSVC compatibility fixes:
      1. Removes #include <unistd.h> (not available on Windows)
      2. Fixes tab-separated preprocessor directives (cosmetic)
      3. Ensures the include guard is a valid C token

    The output is dotnet_probes_gen.h, which dotnet_probes_win.h includes.

    Requirements:
      - Windows DTrace 1.13.1+ (C:\Program Files\DTrace\dtrace.exe or in PATH)
      - bcdedit /set dtrace on (test signing must be enabled)
      - Administrator privileges

    NOTE: Windows DTrace does NOT support `dtrace -G`. The linker step that
    resolves __dtrace_* extern symbols is unavailable. Instead, we provide
    stub implementations in dotnet_probes_win.h. DTrace traces these stubs
    via the pid provider at runtime.

.PARAMETER OutputDir
    Directory to write dotnet_probes_gen.h. Defaults to the script's directory.

.EXAMPLE
    .\build-windows.ps1
    .\build-windows.ps1 -OutputDir C:\build\out
#>
param(
    [string]$OutputDir = $PSScriptRoot
)

$ErrorActionPreference = 'Stop'

# Locate dtrace
$dtrace = Get-Command dtrace -ErrorAction SilentlyContinue
if (-not $dtrace) {
    $dtrace = Get-Command "C:\Program Files\DTrace\dtrace.exe" -ErrorAction SilentlyContinue
}
if (-not $dtrace) {
    Write-Error "dtrace not found. Install Windows DTrace and ensure bcdedit /set dtrace on."
    exit 1
}

Write-Host "Using dtrace: $($dtrace.Source)"
& $dtrace.Source -V

# Paths
$dotnetD = Join-Path $PSScriptRoot "dotnet.d"
$genHeader = Join-Path $OutputDir "dotnet_probes_gen.h"

if (-not (Test-Path $dotnetD)) {
    Write-Error "dotnet.d not found at $dotnetD"
    exit 1
}

# Step 1: Generate header
Write-Host "`nGenerating header from dotnet.d..."
& $dtrace.Source -h -s $dotnetD -o $genHeader
if ($LASTEXITCODE -ne 0) {
    Write-Error "dtrace -h failed with exit code $LASTEXITCODE"
    exit 1
}
Write-Host "Generated: $genHeader"

# Step 2: Post-process for MSVC compatibility
Write-Host "Post-processing for MSVC compatibility..."
$content = [System.IO.File]::ReadAllText($genHeader)

# Fix 1: Remove unistd.h (Windows doesn't have it)
$content = $content -replace '#include <unistd\.h>', '/* #include <unistd.h> -- removed for Windows */'

# Fix 2: Normalize the include guard to a portable C token
# Windows dtrace generates guards from the output filename which may include paths
$content = $content -replace '(#ifndef\s+)_?[A-Z]:\\[^\r\n]+', '${1}_DOTNET_PROBES_GEN_H'
$content = $content -replace '(#define\s+)_?[A-Z]:\\[^\r\n]+', '${1}_DOTNET_PROBES_GEN_H'

# Fix 3: Add __declspec(dllexport) to extern declarations so they match the
# stub definitions in dotnet_probes_win.h (MSVC requires matching linkage)
$content = $content -replace 'extern void (__dtrace_dotnet)', '__declspec(dllexport) void $1'
$content = $content -replace 'extern int (__dtraceenabled_dotnet)', '__declspec(dllexport) int $1'

[System.IO.File]::WriteAllText($genHeader, $content)
Write-Host "Post-processing complete."

# Step 3: Verify
$lines = (Get-Content $genHeader | Measure-Object).Count
$probeCount = (Get-Content $genHeader | Select-String 'extern void __dtrace_dotnet' | Measure-Object).Count
Write-Host "`nResult: $genHeader ($lines lines, $probeCount probe extern declarations)"

# Step 4: Remind about dtrace -G
Write-Host @"

=== Build Integration Notes ===

Windows DTrace 1.13.1 does NOT support 'dtrace -G' (the post-link step).
The __dtrace_* extern symbols must be resolved by stub implementations.

dotnet_probes_win.h provides:
  - Stub functions for all 16 probe fire functions (empty bodies)
  - Stub functions for all 16 IS_ENABLED guards (return 1)
  - #include of dotnet_probes_gen.h with _DTRACE_VERSION defined

To trace probes at runtime, use the DTrace pid provider:
  dtrace -n 'pid`$target:MODULE:_dtrace_dotnet___gc__begin:entry { trace(arg0); }' -p <PID>

Compile with: -Wl,--export-all-symbols (MinGW) or __declspec(dllexport) (MSVC)
to ensure probe symbols appear in the PE export table for DTrace visibility.
"@
