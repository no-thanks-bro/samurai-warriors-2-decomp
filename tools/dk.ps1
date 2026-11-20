# Run a command inside the decomp toolchain container, repo mounted at /work.
#
#   .\tools\dk.ps1 --build [docker build args...]   build/rebuild the image
#   .\tools\dk.ps1 --versions                       print tool versions in the image
#   .\tools\dk.ps1 --shell                          interactive bash in the container
#   .\tools\dk.ps1 <cmd> [args...]                  run one command, e.g.
#   .\tools\dk.ps1 bash /work/tools/smoke_test.sh
#   .\tools\dk.ps1 mips-linux-gnu-objdump -d build/foo.o
#
# Arguments arrive in the container exactly as PowerShell parsed them (they are
# base64-encoded in transit, see below), so quotes, spaces and empty strings are
# safe. For pipes, globs or && use bash -c:
#   .\tools\dk.ps1 bash -c 'ls -l "/work/Samurai Warriors 2 (USA).iso" | head'
#
# Env overrides: $env:SW2_IMAGE (image tag), $env:DK_TTY = '0'|'1'.
#
# Deliberately uses $args instead of a param() block so that tokens such as
# -march=r5900 or -o are passed to the container instead of being parsed by
# PowerShell.

$ErrorActionPreference = 'Stop'

$image = if ($env:SW2_IMAGE) { $env:SW2_IMAGE } else { 'sw2-decomp-toolchain:latest' }
$repoRoot = (Resolve-Path (Join-Path $PSScriptRoot '..')).Path
$hostRoot = $repoRoot -replace '\\', '/'

$cmdArgs = @($args)
$wantTty = $env:DK_TTY

if ($cmdArgs.Count -eq 0) {
    Write-Error 'usage: tools\dk.ps1 --build | --versions | --shell | <command> [args...]'
    exit 2
}

switch ($cmdArgs[0]) {
    '--build' {
        $rest = @()
        if ($cmdArgs.Count -gt 1) { $rest = $cmdArgs[1..($cmdArgs.Count - 1)] }
        & docker build -t $image -f "$hostRoot/docker/Dockerfile" @rest "$hostRoot/docker"
        exit $LASTEXITCODE
    }
    '--versions' { $cmdArgs = @('cat', '/opt/toolchain-versions.txt') }
    '--shell' {
        $rest = @()
        if ($cmdArgs.Count -gt 1) { $rest = $cmdArgs[1..($cmdArgs.Count - 1)] }
        $cmdArgs = @('bash') + $rest
        if (-not $wantTty) { $wantTty = '1' }
    }
}

& docker image inspect $image *> $null
if ($LASTEXITCODE -ne 0) {
    Write-Error "image '$image' not found - run: .\tools\dk.ps1 --build"
    exit 1
}

# Mirror the current directory under /work when it is inside the repo.
$workdir = '/work'
$cwd = (Get-Location).ProviderPath
if ($cwd.StartsWith($repoRoot, [System.StringComparison]::OrdinalIgnoreCase)) {
    $rel = $cwd.Substring($repoRoot.Length) -replace '\\', '/'
    $workdir = "/work$rel"
}

# -i always, so piped input reaches the container ("x" | .\tools\dk.ps1 cat).
$runArgs = @('run', '--rm', '--init', '-i', '-v', "${hostRoot}:/work", '-w', $workdir, '-e', 'TERM=xterm')

if (-not $wantTty) {
    $wantTty = if ([Console]::IsInputRedirected -or [Console]::IsOutputRedirected) { '0' } else { '1' }
}
if ($wantTty -eq '1') { $runArgs += '-t' }

# Windows PowerShell 5.1 mangles embedded double quotes, empty strings and
# trailing backslashes when calling native programs. To pass every argument
# through byte-exact, send each one base64-encoded ("b64:<data>": no spaces,
# no quotes) and let /opt/tools/bin/dk-exec in the image decode and exec them.
$encArgs = @($cmdArgs | ForEach-Object {
    'b64:' + [Convert]::ToBase64String([Text.Encoding]::UTF8.GetBytes([string]$_))
})

if ($MyInvocation.ExpectingInput) {
    # Forward pipeline input (text; Windows PowerShell re-encodes it).
    $input | & docker @runArgs $image dk-exec @encArgs
} else {
    & docker @runArgs $image dk-exec @encArgs
}
exit $LASTEXITCODE
