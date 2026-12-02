# FlowCE personal edition

Fork of tommyb3ll/FlowCE (remote `upstream`) for one student's TI-84 Plus CE. Each math unit is a
**pack**, like upstream's series/vectors packs: its own makefile flag, menu, forms and steps code. Units stay
in source when the next one comes; the installer page lets the student pick which are in the bundle.

When the user says **"Here's my next unit recap"**, do the steps below in order.

## Units so far
| Pack | Flag | Menu | Code | Tests |
|---|---|---|---|---|
| calc3 | `CALC3=1` / `FLOWCE_CALC3` | more → Calc 3 → Sets 32-38 (19 tools) | `src/steps_c3.inc`, `m_c3`/`AF_C3` in `src/focus_menu.cc` | `tests/calc3/` |
| physics: momentum (Physics edition) | `PHYS=1` / `FLOWCE_PHYS` | at launch, or more → Physics → Collisions and momentum (56 problems, 10 concepts), Physics Math Tools | `src/steps_ph.inc`, `#ifdef FLOWCE_PHYS` in `src/focus_menu.cc` | `tests/physics/` |

Pack code digits (site/packs.py order): `series vectors stats diffeq calc3`. A new unit appends a digit.

## Two editions (installer: "Choose your edition" at the top)
- **Math**: `FlowCE.b84` = `en-steps-q00011-i20-v15` (calc3 + diffeq), its add-on combinations beside it. Its app must
  stay byte-identical when Physics changes: every Physics change is under `FLOWCE_PHYS`, or keeps the Math build's
  preprocessed code the same. Check: rebuild it and compare `_DEMO.bin` with `~/flowce/ref/math-personal-3_DEMO.bin`
  (SHA-256 `ab4609...`, the app of the tested `FlowCE.b84` 2db73f68...).
- **AP Physics C: Mechanics**: `FlowCE-Physics.b84` = `en-steps-q000001-v15` (6th digit PHYS=1, no other pack; it
  opens on its guide: console.cc sets `focus_guide_start` at the first key). Site: `releases/<rel>/versions.txt`
  gives each bundle's version; `site_personalize.py` writes `files/editions.json`, `version-physics.txt`, the chooser.
- **Physics guide** (`src/steps_ph.inc`): each problem one row of `PH[]` (axis, fields, plan, answers, card; format at
  the file's top), the menus in `focus_menu.cc` (`#ifdef FLOWCE_PHYS`: `c3n0..c3n13`, `C3T` rows = PH index - 1,
  <= -100 concept cards `steps_ph_concepts.inc`, rows with a template or action = Physics Math Tools). A new physics
  unit: rows appended to PH[], a family list, cases in `tests/physics/cases.txt` + `independent_check.py`.
  The form sends `phy(row,"field",...)`: strings, so 3m, v0, 10,E and point lists reach the solver as typed.
  A value is kept for the next form of the same list with the same field (back one step, edit, compute again).
- Tests: `python tests/physics/run_phys_tests.py` (66), `python tests/physics/independent_check.py` (SymPy),
  `bash tests/physics/cemu_physics.sh <bundle> <tag> [sessions]` (CEmu: the nine acceptance problems by the menus).
- personal-4 lesson: the first Physics build stopped at launch with ERR: BAD ADDRESS (as upstream's own 3.0 bundle
  does on OS 5.8.0): `remove_installer_vars` (main.cc) called `_DelVarArc` on an AppIns name whose archive record
  was no longer live. Physics deletes a name only when its record's flag is 0xFC. Tools: `tools/personal/emu/
  flashcmp.py` (installed app = image?), `arcscan.py` (AppIns records in flash), `CEMU_TRACE_DUMP=4000000` with the
  trace ring (4M instructions) to find the app's last instruction before an OS error. The Math build keeps the
  old code (it passes on this ROM); consider the same guard there when Math changes anyway.

### Calc 3 menus and the Test Guide (src/focus_menu.cc)
- Lists are nodes `C3N[12]` (node 0: more > Calc 3; node 1: Test Guide, topics in the recap's order with question
  counts). Each row: `C3T[node][row]` = a form index (>= 0, `AF_C3 + i`) or `-1 - node` (a sub-list); `C3P` = a
  pre-fill (`C3PRE`: fields as `<role digit><text>` lines, roles F G A B X = 0..4, and what the symbols mean).
  clear in a list goes back up (`c3up` stack). Forms: `C3_SPEC`/`C3_NAME` (14: impl3 ... rates3, chaing).
- In a form: F1-F4 and math open the main screen's cards (insert at the caret), F5 the formula card (one table,
  `C3FML` in steps_c3.inc, also the steps' first step). enter on the last field runs `steps_c3_check_ui` first: an
  error shows at its field (`c3fail(msg, field)`); the console reuses that answer (no second computation).
- A field keeps its text across forms only if the next form uses that role for the same field code (`af_kind`).
- Input goes through the TI pre-pass: every letter is its own variable (dr/dt = d*r/(d*t), handled; `deg` is
  rewritten to `*pi/180` by af_call; units are passed as a string). Capitals: alpha, alpha, 2nd, letter, alpha.
- CEmu check of the whole guide: `bash tests/calc3/cemu_guide.sh <bundle.b84> <tag>` (about 40 min).

## 1. Check existing coverage first
- Read the recap, list each problem type. For each, check what already exists: upstream's menus
  (`src/focus_menu.cc`: `m_calc`, `m_apps`, vectors `m_vapps`), giac commands, and earlier units' tools.
- Try worksheet examples through the host build before writing anything:
  `bash tools/personal/hg.sh -k -p -e "<expr>"` (answer, as the calculator's console) and `-S` (steps).
- Only add what's missing. Reuse the pattern of `steps_c3.inc`: a call per tool (`name(field,field,..)`),
  answer via `steps_cX_answer` hooked in `answer.cc` `answer_before`, steps via `cX_steps` in `steps_of`,
  rules appended to the `R_*` enum and `RULES[]` in `steps.cc` (SP texts), `steps_able` in `focus_steps.cc`.

## 2. Add what's missing
- New pack: makefile flag (copy the `CALC3` lines), `-DFLOWCE_<UNIT>`, a 6th digit in
  `tools/dev/wsl_build_v15.sh` (`en-steps-q...` cases), `site/packs.py` PACKS, `site/installer.js` PACK_NAMES/
  PACK_SHORT, a tile in `site/index.html`, a `--pk-<name>` color in `site/style.css`, a marker in
  `tools/personal/verify_bundle.py` MARKERS.
- Menu: a list like `m_c3` opened from the *more* card (an `FA_` action), each item a form: field codes
  (`af_field_of`), spec/name arrays (`AF_SPEC`/`AF_NAME`, offset like `AF_C3`). Forms keep their values, so the
  student edits the last input instead of retyping. Labels <= 31 chars; fonts have π θ · ± × ≤ ≈ but no ∇ Δ ∂ ° ².
- Size: write step lines with the `CL(rule,"%p=%d",&g,..)` formatter, never `std::string` `+` chains
  (they doubled the unit's flash cost). uSTL: `substr(pos)` without a length is broken; no default npos.

## 3. Test worksheet examples
- `bash tools/personal/hostbuild.sh` (host binary in WSL, ~1 min incremental), then
  `python tests/calc3/run_calc3_tests.py` (40 cases; copy the runner/cases for a new unit, `--steps` prints steps).
- Check expected answers independently (`tests/calc3/independent_check.py`, SymPy), never only by our own code.
  Test past the recap's worked examples (the calc3 recap's C1 had a typo invisible at t=1).
- See the real steps screen: `python tools/personal/render_steps.py <dir> "<call>"` (PNGs of focus_steps.cc).
- No emulator here: CEmu needs a ROM dumped from the user's calculator (none on this PC). Menus/forms are only
  exercised for real on the calculator; say so.

## 4. Check size
- `bash tools/personal/ce_build.sh en-steps-q<code>-v15` (toolchain v15.0 in WSL; `-i20`/`-i30b` = less inlining).
  Limit 2,818,045 B (43 flash pages). `python tools/personal/mapdiff.py <variantA> <variantB>` shows what grew.
- Measured (v15.0): no packs 2,717,431; +diffeq 2,784,807; +stats 2,778,807; calc3 alone 2,754,151;
  calc3+diffeq 2,798,535 (-i20, the page's standard FlowCE.b84); calc3+stats 2,815,607; calc3+vectors 2,817,543
  (-i20b). calc3+stats+diffeq and calc3+series (2,905,575) do not fit.
- Never run two builds at once: they share `~/flowce/kb/src15` (a stopped Git Bash job keeps running in WSL;
  check `pgrep -af wsl_build` in WSL first).
- If a unit must replace an add-on, change `DEFAULT` in `site/packs.py` and the banner in
  `tools/personal/site_personalize.py`, and tell the user which add-on left.

## 4b. Test in the emulator before any release (required)
The user's ROM (OS 5.8.0.0022, boot 5.6.1) is in WSL `~/flowce/rom/`, never in the repo. Headless CEmu:
`bash tools/personal/emu/build.sh` (see its header; source in git-ignored `emu/CEmu`, v2.0). Scenarios:
`bash tools/personal/emu/emu.sh <rom|state.ce> <shotdir> steps...` (steps in `tools/personal/emu/run.py`;
`bundle:PATH.b84` sends A+INST to RAM and AppIns to archive in one USB transfer each). Clean start state:
`~/flowce/states/apps_menu.ce`. Install = prgm, enter, enter (arTIfiCE shell), enter (INST), enter, wait;
"Success! Will now reset" + enter gives NMI resets + RAM Cleared: expected (INST returns into new flash).
Then apps, 2, splash, enter, `key:on` (FlowCE's idle power-off fires within seconds in the emulator: black
screen, LCD off, not a crash), f5 = more. Screens: `\\wsl.localhost\Ubuntu-24.04\home\aegis\flowce\shots\`.
A reset prints `[CEmu] NMI ...` and a `[TRACE]` dump in `<shotdir>/stderr.log`: map it with
`python tools/personal/emu/where.py <DEMO.map> --log <stderr.log>`. Don't save states mid-animation.
Test the exact `_site/files/FlowCE.b84` you will publish (record its SHA-256), through: launch, key, main
screen, more > Calc 3 > Implicit (x^2+x*y+y^2=7, y, (1,2) gives y'=-4/5), quit (2nd mode), relaunch.

personal-1 lesson: toolchain v15.0 miscompiled ui_band_load (IX, the frame pointer, loaded with 0xD40000,
then `ld sp, ix`): every v15.0 build reset when the start screen faded out. `tools/personal/ix_clobbercheck.py`
now refuses such builds in `wsl_build_v15.sh`; ui_gfx.c's band_copy is noinline. In CEmu on OS 5.8.0,
upstream's own FlowCE 3.0 bundle stops with ERR: BAD ADDRESS (not investigated).

## 5. Release and update the same installer page
1. `bash tools/personal/packs_build.sh personal-N <codes with the new digit>` → `releases/personal-N/`
   (copies upstream v3.0 bundles for combinations without units: `releases/upstream-v3.0/`, from
   github.com/tommyb3ll/FlowCE/releases/tag/v3.0, git-ignored).
2. `bash tools/personal/site_build.sh personal-N` → `_site/` (verifies FlowCE.b84 has the units).
3. Commit, then the user runs (PowerShell 5.1, needs their GitHub sign-in):
   `powershell -ExecutionPolicy Bypass -File C:\Users\galle\Projects\flowce-personal\tools\personal\publish.ps1 -Release personal-N`
   Same page every time: `https://<user>.github.io/FlowCE/` (gh-pages branch; its history and the GitHub
   releases keep every earlier version). The script ends by verifying the live FlowCE.b84.
- The page is upstream's installer (backup and erase prompts unchanged) minus upstream's chat, bug form and
  visitor counter. Physical installation is the user's.

## Environment
WSL Ubuntu-24.04: `~/flowce/cedev15/CEdev` (CE toolchain v15.0), `~/flowce/hostgiac` (host build),
`~/flowce/kb` (CE build trees and outputs). Upstream's releases use a 2026-10 nightly toolchain (~30 KB smaller
apps) that is no longer downloadable; the newest nightly does not compile this tree (toolchain_compat.h).
