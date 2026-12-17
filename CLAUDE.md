# FlowCE personal edition

Fork of tommyb3ll/FlowCE (remote `upstream`) for one student's TI-84 Plus CE. Each math unit is a
**pack**, like upstream's series/vectors packs: its own makefile flag, menu, forms and steps code. Units stay
in source when the next one comes; the installer page lets the student pick which are in the bundle.

**Standing rule: every unit ever offered stays available as an optional checkbox** (both editions). Never silently
untick a choice or drop an older unit. A combination that doesn't fit: first reduce duplication (shared text,
`tools/personal/phzip.sh`'s compression, code that plan lines can replace), then the page shows that combination's
measured size and the limit beside the boxes and offers the bundles that exist (installer.js `showPacks`/
`alternatives`); Install and the download send exactly what is ticked, or nothing. Keep direct links working
(`FlowCE.b84`, `FlowCE-Physics.b84`, every file a live catalog listed) and older versions in the GitHub releases.
`tools/personal/catalog_check.py` (run by `site_build.sh` and `publish.ps1`) fails if a unit or file of the live
page's catalog would disappear; `live_check.py` (end of `publish.ps1`) checks every published file's SHA-256.

**Permanent rule (all three editions: Math, AP Physics C, Aerospace Engineering): never remove an older unit when
publishing a new one.** Every unit ever released stays an optional checkbox on the page, and its bundle stays
downloadable.

When the user says **"Here's my next unit recap"**, do the steps below in order.

## Units so far
| Pack | Flag | Menu | Code | Tests |
|---|---|---|---|---|
| calc3 | `CALC3=1` / `FLOWCE_CALC3` | more → Calc 3 → Sets 32-38 (19 tools) | `src/steps_c3.inc`, `m_c3`/`AF_C3` in `src/focus_menu.cc` | `tests/calc3/` |
| physics: momentum (Physics edition) | `PHYS=1` / `FLOWCE_PHYS`, unit `PHMOM=1` / `FLOWCE_PH_MOM` | at launch, or more → Physics → Collisions and momentum (56 problems, 10 concepts), Physics Math Tools | `src/steps_ph_rows.inc` (rows 1-56), `src/steps_ph.inc`, `#ifdef FLOWCE_PHYS` in `src/focus_menu.cc` | `tests/physics/` (cases.txt) |
| extrema (Math, its own app) | `C3X=1` / `FLOWCE_C3X` (with `PHYS=1`, no other pack), variant `en-steps-q0000010001-i30b-v15` (10th digit) | opens at launch: 0 Search a question, 1 Lagrange (2 Qs) ... 7 Bonus geometry, 8 Practice run, 9 Math tools; more → Extrema | `src/steps_cx_rows.inc` (+ `_z`, `_ids.h`, `_src.inc`, `_nodes.h`), builtins `src/steps_cx.inc` (`&xlag` `&xdist` `&xcrit` `&xfail` ...), search `src/focus_cxidx.h` (index) + `src/focus_cxq.inc` (ranking) + `focus_qsearch` in `focus_catalog.cc`, lists `ND_*` in `focus_menu.cc` | `tests/cx/` (cases.txt 57, independent_check.py, search_test.cc, cemu_cx.sh) |
| physics: uniform circular motion | `PHUCM=1` / `FLOWCE_PH_UCM` | Physics guide → Uniform circular motion: Solve by situation (A-G), FRQ Coach (6 FRQs, packet order), Formulas & diagrams (85 rows) | `src/steps_ph_ucm.inc` (u0-u84), lists `u0..u16` in `focus_menu.cc` | `tests/physics/ucm_cases.txt`, `ucm_check.py`, `cemu_ucm.sh` |

Pack code digits (site/packs.py order): `series vectors stats diffeq calc3 extrema`. A new unit appends a digit.

**Math units rule (every Math unit, now and later): each is an optional checkbox under Math on the same page, and
stays one.** A unit too big to share an app (Calc 3: Extrema & Optimization: its own app, 2,815,335 B, 2.7 KB left)
is its own bundle (`FlowCE-extrema.b84`, `?packs=extrema`); ticking it with other add-ons keeps every box as ticked
and shows that combination's size and the limit: `site_personalize.py` writes a lower bound for each such
combination from `too_big.json`'s `extrema_with` (each add-on's measured cost), labelled as an estimate, not a
build; the page then offers the bundles that exist. The earlier Math bundles are copied unchanged (byte-identical).

### Calc 3: Extrema & Optimization (personal-7)
- Built on the Physics guide's engine (rows, forms, plans, steps) with its own rows and menus; `tools/personal/
  cx_bundle.sh <rel> extrema-N` builds and bundles it (`-i30b`: it fits no other way). `phzip.sh` also compresses
  its rows. Host: `HGV=cx bash tools/personal/hostbuild.sh`, `HGV=cx python tests/physics/run_phys_tests.py
  tests/cx/cases.txt`, `python tests/cx/independent_check.py`; search ranking: compile `tests/cx/search_test.cc` in
  WSL (`g++ -std=c++17 -I src`). CEmu: `bash tests/cx/cemu_cx.sh <bundle> <tag> [install search solve]`.
- Question search: 0 or any letter in its lists opens it; the query (up to 79 chars, symbols + - * / ^ = ( ) , .
  kept as typed, words only ranked) is kept while the app runs; a result opened then left goes back to it. Ranking:
  phrases (question openings) > '!' words > plain words; abbreviations and plurals normalized (cx_word); results
  below 40% of the best are hidden.
- personal-7 lesson: the app stopped at launch with ERR: BAD ADDRESS although the 0xFC guard was in (see personal-4):
  a stale AppIns name in the VAT pointed into flash the app now occupies, at a byte that happened to be 0xFC.
  `remove_installer_vars` now also checks the record's type (0x15), its own address (record +6..+8), the name's
  length (+9) and the name (+10) before `_DelVarArc`. Applies to every FLOWCE_PHYS build from now on (Physics and
  Aerospace bundles were not rebuilt for it). Find such a failure: save a state after install, launch with
  `CEMU_TRACE_DUMP=4000000` and `trace`, count `_DelVarArc` (0x021434) calls from the app against a good bundle's.

## Aerospace Engineering edition (third edition, personal-6)
- Variant `en-steps-q000001001` (9th digit AERO=1, makefile `AERO`: `-DFLOWCE_PHYS -DFLOWCE_AERO -DFLOWCE_PH_AE`, no
  Physics unit). The Physics guide's engine (`steps_ph.inc`, its `PH_EXT` extensions) with its own rows and menu:
  `src/steps_ae_rows.inc` (X-macro `AE(id, ax, fl, pl, an, cd)`; ids in `steps_ae_ids.h`, text in `steps_ae_src.inc`,
  compressed by `phzip.sh` into `steps_ae_z.inc` with its own grammar, so Physics' `steps_ph_z.inc` never changes),
  builtins and unit fields in `src/steps_ae.inc` (`|<dim>name`: any unit, converted to SI with the step shown; `_name`
  text; `&mt` W&B / composite centroid, `&vor` `&vorb` `&vorq`, `&conv`), menus `ND_*` in `focus_menu.cc`
  (`#ifdef FLOWCE_AERO`), diagrams from `tools/personal/ae_gen.py` (`src/steps_ae_dg.h`; draw_diag adds X Y Z D).
- Size: 2,815,847 (-i20, 2.2 KB left). Write builtins with `aePT`/`aePN` (snprintf), never std::string chains: the
  first version (string chains, an airfoil drawing) was 39 KB over.
- Host tests: `HGV=aero bash tools/personal/hostbuild.sh`, `HGV=aero python tests/physics/run_phys_tests.py
  tests/aero/cases.txt` (row = 1 + index). CEmu: `bash tests/aero/cemu_aero.sh <bundle> <tag>`.
- Bundle `FlowCE-Aerospace.b84` (versions.txt `aerospace-N`), site: `files/aerospace.json` (unit `aero1`), the
  chooser's third radio, `?edition=aerospace`. A new Aerospace unit: its rows (a flag `FLOWCE_AE_U<n>` around them),
  a variant digit, a list in `ND_HOME`, a tile in site/index.html, a unit in aerospace.json / PACK_NAMES, a marker in
  verify_bundle.py.
- Not yet in the app (personal-6 was built in a hurry for a test): the reference pages (AOPA lessons, history,
  anatomy, stability, navigation systems, chart symbols), the airfoil drawing, practice beyond VOR. Diagrams for them
  are already generated in steps_ae_dg.h. PLTW's "two main reasons for technology development" wording: not found.
- site/build.sh: upstream's Inequalz download no longer matches its pinned hash; use the pinned copy from gh-pages
  (`git show origin/gh-pages:artifice-v3/Inequalz.8ek`, SHA-256 1899cf87...) with `FLOWCE_INEQUALZ_FILE`.

## Two editions (installer: "Choose your edition" at the top)
- **Math**: `FlowCE.b84` = `en-steps-q00011-i20-v15` (calc3 + diffeq), its add-on combinations beside it. Its app must
  stay byte-identical when Physics changes: every Physics change is under `FLOWCE_PHYS`, or keeps the Math build's
  preprocessed code the same. Check: rebuild it and compare `_DEMO.bin` with `~/flowce/ref/math-personal-3_DEMO.bin`
  (SHA-256 `ab4609...`, the app of the tested `FlowCE.b84` 2db73f68...).
- **AP Physics C: Mechanics**: units as checkboxes (installer: "Units", `files/physics.json`, same shape as
  packs.json). Variant `en-steps-q000001XY-i20-v15`: 6th digit PHYS=1, 7th PHMOM, 8th PHUCM. Bundles
  (`tools/personal/physics_build.sh <rel> <version>`): `FlowCE-Physics-collisions.b84`, `-circular.b84`,
  `-collisions-circular.b84`, and `FlowCE-Physics.b84` = the default (both). It opens on its guide (console.cc sets
  `focus_guide_start` at the first key). Site: `releases/<rel>/versions.txt` gives each bundle's version,
  `physics-sizes.txt` the sizes; `site_personalize.py` writes `files/editions.json`, `physics.json`, `catalog.json`
  (+ SHA-256s), `version-physics.txt`, the chooser; `tools/personal/too_big.json`: sizes measured for combinations
  that don't fit (shown on the page).
- Sizes (v15.0, -i20, personal-5): Collisions 2,767,335; Circular 2,802,759; both 2,814,775 (3.3 KB left).
  Before compression both were 2,848,679 (30.6 KB over) and Circular alone 2,823,431.
- **Rows are compressed**: the problems' text is `src/steps_ph_rows.inc` + `steps_ph_ucm.inc` (PH_SRC[], never in the
  app); `bash tools/personal/phzip.sh` writes `src/steps_ph_z.inc` (Re-Pair grammar + canonical Huffman, 63 KB of
  text -> 30 KB; each unit's strings only under its flag), decoded one row at a time by `phrow(k)`. **Run phzip.sh
  after any row change**: the host build compares every decoded row with PH_SRC and stops ("stale") otherwise.
- **Physics guide** (`src/steps_ph.inc`): each problem one row (axis, fields, plan, answers, card; format at
  the file's top), the menus in `focus_menu.cc` (`#ifdef FLOWCE_PHYS`: `c3n0..c3n13`, `u0..u16`, `C3T` rows = row - 1,
  `UL(k)`/`UR(k)` for circular motion's lists/rows, <= -100 concept cards `steps_ph_concepts.inc`, rows with a
  template or action = Physics Math Tools). A row with no fields is a page (its steps open at once). A new physics
  unit: its own `FLOWCE_PH_<X>` flag and rows file, a makefile flag and variant digit, a list in c3n0, `phzip.py`'s
  units, cases + SymPy checks, a CEmu script, a checkbox (physics.json, PACK_NAMES, a tile in site/index.html).
  Plan extras (UCM): `%spec` diagrams (focus_steps.cc draw_diag: f force, a acceleration, v velocity, c component),
  `<expr|pos|neg|zero` sign notes, `?Title~x=e` (only if x not typed), `&dir`, `&fit`, `&trials`; field types `*`
  rate (2s, 2.5Hz, 33rpm, 4rad/s), `%` sense, `[` list, `@` angle (top/bottom/left/right, rad, symbols); default
  `?` = optional. Numeric angles become decimals in UCM rows (exact sin/tan of 30 deg nested giac past the stack).
  A field typed with the others' letters (2m*g) gets their values; a symbolic two-root solve keeps the root without
  a leading minus. Rows and form indices pass 127 (UCM rows 57-141): `ph_row` is a short, `af_k`/`af_last` are
  `af_idx` (short under FLOWCE_PHYS only, so the Math app stays identical); a char there opens row -120's garbage.
  The form sends `phy(row,"field",...)`: strings, so 3m, v0, 10,E and point lists reach the solver as typed.
  Values are kept by field name within a list (ph_mem: an FRQ is one list, so a part takes an earlier part's given
  or an edited value; back one step, edit, compute again).
- Tests: `python tests/physics/run_phys_tests.py` (66), `python tests/physics/independent_check.py` (SymPy),
  `python tests/physics/run_phys_tests.py tests/physics/ucm_cases.txt` (84), `python tests/physics/ucm_check.py`
  (SymPy, 119 values), `bash tests/physics/cemu_physics.sh <bundle> <tag> [sessions]` (CEmu: the nine collision
  acceptance problems; works on any bundle with Collisions), `bash tests/physics/cemu_ucm.sh <bundle> <tag>` (circular
  motion: all FRQs, edit propagation, formula card, F4 pi, relaunch, a Collisions answer).
- Class material (the unit's PDF packets: MC with key, FRQ with solutions) stays off the site and out of git; the
  app's explanations are original. Packet key notes: FRQ 6's key used the bowl radius as the circle's (68 deg; right:
  66.6 deg, h = 0.0603 m); FRQ 4's graph label 4 pi r^2/g is a typo for 4 pi^2 r/g; FRQ 1(e) accepts no (strictly).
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
   A Physics unit: `bash tools/personal/physics_build.sh personal-N physics-K` (the Math bundles copied from the
   previous release when Math is unchanged, `versions.txt` kept).
2. `bash tools/personal/site_build.sh personal-N` → `_site/` (verifies FlowCE.b84 has the units, each Physics
   bundle its units, and runs catalog_check.py against the live page).
3. Commit, then the user runs (PowerShell 5.1, needs their GitHub sign-in):
   `powershell -ExecutionPolicy Bypass -File C:\Users\galle\Projects\flowce-personal\tools\personal\publish.ps1 -Release personal-N`
   Same page every time: `https://<user>.github.io/FlowCE/` (gh-pages branch; its history and the GitHub
   releases keep every earlier version). The script ends with live_check.py: every published bundle and catalog, by SHA-256.
- The page is upstream's installer (backup and erase prompts unchanged) minus upstream's chat, bug form and
  visitor counter. Physical installation is the user's.

## Environment
WSL Ubuntu-24.04: `~/flowce/cedev15/CEdev` (CE toolchain v15.0), `~/flowce/hostgiac` (host build),
`~/flowce/kb` (CE build trees and outputs). Upstream's releases use a 2026-10 nightly toolchain (~30 KB smaller
apps) that is no longer downloadable; the newest nightly does not compile this tree (toolchain_compat.h).
