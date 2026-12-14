# Build selected programs in the bin directory.

$ErrorActionPreference = "Stop"

$RepoRoot = (Resolve-Path (Join-Path $PSScriptRoot "../config")).Path
$CommonRules = Join-Path $RepoRoot "winbuild_common.ps1"

. $CommonRules

$serialTargets = @(
    "gnu_cost",
    "gnu_eff",
    "gnu_sp",
    "max_times",
    "min_times"
)

foreach ($target in $serialTargets) {
    Build-C `
        -Source (Join-Path $PSScriptRoot "$target.c") `
        -Output (Join-Path $PSScriptRoot "$target.exe")
}