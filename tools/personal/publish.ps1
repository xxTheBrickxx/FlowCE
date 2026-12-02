# Publish the personal edition (Windows PowerShell 5.1). Run from anywhere:
#   powershell -ExecutionPolicy Bypass -File C:\Users\galle\Projects\flowce-personal\tools\personal\publish.ps1 [-Release personal-1]
# What it does, in order (each step is skipped when already done, so it can be run again):
#   1. GitHub CLI: installed with winget if missing; you sign in once in the browser (gh auth login).
#   2. Your fork of tommyb3ll/FlowCE (<you>/FlowCE): created if missing; this repo's main pushed to it.
#   3. The page: _site/ (tools/personal/site_build.sh) committed on the fork's gh-pages branch, on top of the
#      previous page (its history keeps every earlier page); GitHub Pages served from that branch.
#   4. A GitHub release <Release> with every bundle of releases/<Release> (earlier releases stay).
#   5. Waits for the page, then checks that https://<you>.github.io/FlowCE/files/FlowCE.b84 is the Calc 3 build.
param([string]$Release = 'personal-1')
$ErrorActionPreference = 'Continue' # (5.1: a native command's stderr under Stop would end the script; exit codes are checked)
$Repo = Split-Path -Parent (Split-Path -Parent $PSScriptRoot)
Set-Location $Repo
function Fail($m) { Write-Host "STOPPED: $m" -ForegroundColor Red; exit 1 }
function Run($exe, [string[]]$a) { & $exe @a; if ($LASTEXITCODE -ne 0) { Fail "$exe $($a -join ' ') failed ($LASTEXITCODE)" } }

# this window's PATH may predate Git's or gh's install: the saved PATH, then Git's usual places
$env:Path = [Environment]::GetEnvironmentVariable('Path', 'Machine') + ';' + [Environment]::GetEnvironmentVariable('Path', 'User') + ';' + $env:Path
foreach ($g in @("$env:ProgramFiles\Git\cmd", "$env:LOCALAPPDATA\Programs\Git\cmd", "$env:LOCALAPPDATA\hermes\git\cmd")) {
  if (-not (Get-Command git -ErrorAction SilentlyContinue) -and (Test-Path "$g\git.exe")) { $env:Path = "$g;$env:Path" }
}
if (-not (Get-Command git -ErrorAction SilentlyContinue)) { Fail "git not found: install Git for Windows (winget install Git.Git), then run this again" }
if (-not (Test-Path "_site\files\FlowCE.b84")) { Fail "no _site: build the page first (tools/personal/site_build.sh $Release)" }
if (-not (Test-Path "releases\$Release\FlowCE.b84")) { Fail "no releases\$Release (tools/personal/packs_build.sh $Release)" }
& python tools\personal\verify_bundle.py _site\files\FlowCE.b84 --expect calc3
if ($LASTEXITCODE -ne 0) { Fail "_site\files\FlowCE.b84 is not the Calc 3 build" }
$dirty = git status --porcelain --untracked-files=no
if ($dirty) { Fail "uncommitted changes in the repo: commit them first" }

# 1. GitHub CLI and sign-in
if (-not (Get-Command gh -ErrorAction SilentlyContinue)) {
  Write-Host "Installing GitHub CLI (winget)..."
  winget install --id GitHub.cli -e --silent --accept-source-agreements --accept-package-agreements
  $env:Path = [Environment]::GetEnvironmentVariable('Path', 'Machine') + ';' + [Environment]::GetEnvironmentVariable('Path', 'User')
  if (-not (Get-Command gh -ErrorAction SilentlyContinue)) { Fail "gh not found after install: open a new PowerShell and run this again" }
}
gh auth status 2>$null | Out-Null
if ($LASTEXITCODE -ne 0) {
  Write-Host "Sign in to GitHub in the browser:"
  gh auth login --web --hostname github.com --git-protocol https
  gh auth status 2>$null | Out-Null
  if ($LASTEXITCODE -ne 0) { Fail "GitHub sign-in did not complete" } # (its git step may fail alone: setup-git below)
}
Run gh @('auth', 'setup-git')
$Owner = (gh api user --jq .login).Trim()
if (-not $Owner) { Fail "could not read your GitHub login" }
$Slug = "$Owner/FlowCE"; $Url = "https://github.com/$Slug"; $Page = "https://$($Owner.ToLower()).github.io/FlowCE/"
Write-Host "Fork: $Url   Page: $Page"

# 2. the fork, main pushed
gh repo view $Slug --json name 2>$null | Out-Null
if ($LASTEXITCODE -ne 0) { Run gh @('repo', 'fork', 'tommyb3ll/FlowCE', '--clone=false', '--default-branch-only'); Start-Sleep -Seconds 5 }
$remotes = git remote
if ($remotes -notcontains 'origin') { Run git @('remote', 'add', 'origin', "$Url.git") } else { Run git @('remote', 'set-url', 'origin', "$Url.git") }
Run git @('push', 'origin', 'main:main')

# 3. the page on gh-pages (the fork's GitHub link in it), on top of the previous page
$idx = "_site\index.html"
(Get-Content $idx -Raw -Encoding UTF8).Replace('<a href="https://github.com/tommyb3ll/FlowCE">GitHub</a>', "<a href=`"$Url`">GitHub</a>") | Set-Content $idx -Encoding UTF8 -NoNewline
New-Item -ItemType File -Force "_site\.nojekyll" | Out-Null
git fetch origin gh-pages 2>$null
$parent = $null; if ($LASTEXITCODE -eq 0) { $parent = (git rev-parse FETCH_HEAD).Trim() }
$env:GIT_INDEX_FILE = Join-Path $env:TEMP "flowce-pages-index"
Remove-Item $env:GIT_INDEX_FILE -ErrorAction SilentlyContinue
Run git @('--work-tree=_site', 'add', '-A', '-f', '.')
$tree = (git write-tree).Trim()
Remove-Item Env:\GIT_INDEX_FILE
$msg = "Page: $Release (from main $((git rev-parse --short HEAD).Trim()))"
if ($parent) { $commit = (git commit-tree $tree -p $parent -m $msg).Trim() } else { $commit = (git commit-tree $tree -m $msg).Trim() }
Run git @('push', 'origin', "${commit}:refs/heads/gh-pages")
gh api "repos/$Slug/pages" 2>$null | Out-Null
if ($LASTEXITCODE -ne 0) { Run gh @('api', '-X', 'POST', "repos/$Slug/pages", '-f', 'source[branch]=gh-pages', '-f', 'source[path]=/') }
else { gh api -X PUT "repos/$Slug/pages" -f 'source[branch]=gh-pages' -f 'source[path]=/' | Out-Null }

# 4. the release (its bundles; earlier releases are kept)
gh release view $Release --repo $Slug 2>$null | Out-Null
if ($LASTEXITCODE -ne 0) {
  $files = Get-ChildItem "_site\files\*.b84" | ForEach-Object { $_.FullName } # (the page's own bytes: the tested files)
  $notes = "Personal edition of FlowCE, two editions. Math: FlowCE.b84 (Calc 3 + Differential equations; the other .b84 files: its add-on combinations). AP Physics C: Mechanics: FlowCE-Physics.b84 (opens on the physics guide). Install from $Page"
  Run git @('tag', '-f', $Release)
  Run git @('push', '-f', 'origin', "refs/tags/$Release")
  Run gh (@('release', 'create', $Release, '--repo', $Slug, '--title', "FlowCE personal edition: $Release", '--notes', $notes, '--latest') + $files)
}

# 5. the live page's download
$want = (Get-FileHash "_site\files\FlowCE.b84" -Algorithm SHA256).Hash
Write-Host "Waiting for GitHub Pages to serve FlowCE.b84 with SHA-256 $want ..."
$tmp = Join-Path $env:TEMP "flowce-served.b84"
for ($i = 0; $i -lt 30; $i++) {
  Start-Sleep -Seconds 20
  try { Invoke-WebRequest -UseBasicParsing -Uri "$($Page)files/FlowCE.b84?nocache=$(Get-Random)" -OutFile $tmp -Headers @{ 'Cache-Control' = 'no-cache' } } catch { continue }
  $got = (Get-FileHash $tmp -Algorithm SHA256).Hash
  Write-Host "  served: $got"
  if ($got -eq $want) {
    & python tools\personal\verify_bundle.py $tmp --expect calc3
    Write-Host "LIVE: $Page serves the tested FlowCE.b84 (SHA-256 $want)" -ForegroundColor Green
    if (Test-Path "_site\files\FlowCE-Physics.b84") { # (the Physics edition's bundle too)
      $wantP = (Get-FileHash "_site\files\FlowCE-Physics.b84" -Algorithm SHA256).Hash
      $tmpP = Join-Path $env:TEMP "flowce-served-physics.b84"
      for ($j = 0; $j -lt 30; $j++) {
        try { Invoke-WebRequest -UseBasicParsing -Uri "$($Page)files/FlowCE-Physics.b84?nocache=$(Get-Random)" -OutFile $tmpP -Headers @{ 'Cache-Control' = 'no-cache' } } catch { Start-Sleep -Seconds 20; continue }
        $gotP = (Get-FileHash $tmpP -Algorithm SHA256).Hash
        Write-Host "  served FlowCE-Physics.b84: $gotP"
        if ($gotP -eq $wantP) { & python tools\personal\verify_bundle.py $tmpP --expect physics; Write-Host "LIVE: FlowCE-Physics.b84 is the tested bundle (SHA-256 $wantP)" -ForegroundColor Green; exit 0 }
        Start-Sleep -Seconds 20
      }
      Fail "the page did not serve the tested FlowCE-Physics.b84 within 10 minutes"
    }
    exit 0
  }
}
Fail "the page did not serve the tested FlowCE.b84 within 10 minutes: check $Url/settings/pages"
