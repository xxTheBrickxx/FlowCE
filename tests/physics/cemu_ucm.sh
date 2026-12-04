#!/bin/bash
# Uniform circular motion (the Physics edition's unit 2) in CEmu on the user's ROM: install a bundle with it on a clean
# state, launch (the guide), then through the real menus: every FRQ list, an experiment page, a symbolic derivation,
# the trials table, a value edited and carried to the next part, a graph from typed data, a diagram-based written answer,
# Formulas & diagrams, a form's formula card with blank fields, pi inserted from F4, the turntable and bowl solvers,
# quit and relaunch, and Collisions (unit 1) still answering.
#   bash tests/physics/cemu_ucm.sh <bundle.b84 (Windows path)> [tag] [sessions: 0 1 2 ...]
# Screens: \\wsl.localhost\Ubuntu-24.04\home\<user>\flowce\shots\<tag>-s0 ... -s5
set -u
B=$(cd "$(dirname "$1")" && pwd)/$(basename "$1"); T=${2:-ucm}; shift; shift
W="/mnt/$(echo "${B:1:1}" | tr 'A-Z' 'a-z')${B:2}"
E="bash $(dirname "$0")/../../tools/personal/emu/emu.sh"
ST=/home/aegis/flowce/states
ONLY=" ${*:-0 1 2 3 4 5} "
go() { case "$ONLY" in *" $1 "*) return 0 ;; esac; return 1; }
PH="key:f5 run:2000 key:1 run:3000"            # more > Physics: the list of the last problem
CK="key:enter run:45000 wake"                    # enter on the last field: computed
EN="key:enter run:800"                           # next field (an empty one: its default)
DN="key:down run:700"
STEPS="key:enter run:30000 wake"                 # the answer's steps
# s0: install, launch: the guide (Collisions, Uniform circular motion, Physics Math Tools); circular motion's three ways in
go 0 && $E $ST/apps_menu.ce $T-s0 key:clear run:500 bundle:$W key:clear run:500 key:prgm run:1000 key:enter run:500 key:enter run:6000 \
  key:enter run:4000 key:enter run:30000 wait:900000 shot:01_success key:enter run:8000 key:clear run:500 key:apps run:1500 \
  key:2 run:5000 shot:02_splash key:enter run:16000 wake run:3000 wake shot:03_guide_at_launch save:$ST/$T-guide.ce \
  key:2 run:2500 shot:04_ucm_root
# s1: FRQ Coach: the six FRQ lists; FRQ 1 (a) the experiment page; (b) derive g (symbols: empty fields); (c) the trials table
go 1 && $E $ST/$T-guide.ce $T-s1 key:2 run:2500 key:2 run:2500 shot:01_frq_list key:1 run:2500 shot:02_frq1 \
  key:1 run:30000 wake shot:03_frq1a_page $DN $DN $DN $DN shot:04_frq1a_more $DN $DN $DN $DN $DN $DN shot:05_frq1a_more $DN $DN $DN $DN $DN $DN shot:06_frq1a_end \
  key:clear run:3000 wake shot:07_back_list key:2 run:2500 shot:08_frq1b_form $EN $EN $EN $CK shot:09_frq1b_answer $STEPS shot:10_frq1b_steps \
  $DN $DN $DN $DN shot:11_frq1b_steps $DN $DN $DN $DN $DN $DN shot:12_frq1b_steps_end key:clear run:3000 wake \
  $PH key:3 run:2500 shot:13_frq1c_form $EN $EN $EN $EN $CK shot:14_frq1c_answer $STEPS shot:15_frq1c_steps $DN $DN $DN $DN $DN $DN shot:16_frq1c_steps key:clear run:3000 wake \
  $PH key:clear run:2500 shot:17_frq_list_again key:2 run:2500 shot:18_frq2 key:clear run:2500 key:3 run:2500 shot:19_frq3 key:clear run:2500 \
  key:4 run:2500 shot:20_frq4 key:clear run:2500 key:5 run:2500 shot:21_frq5 key:clear run:2500 key:6 run:2500 shot:22_frq6 save:$ST/$T-s1.ce
# s2: FRQ 5: (c) with the packet's values, (d) the period; L edited in (c), carried to (d); (e) the rod moved inward
go 2 && $E $ST/$T-guide.ce $T-s2 key:2 run:2500 key:2 run:2500 key:5 run:2500 key:3 run:2500 shot:01_frq5c_form $EN $EN $EN $EN $CK shot:02_frq5c_answer \
  $STEPS shot:03_frq5c_steps $DN $DN $DN shot:04_frq5c_diagram $DN $DN $DN $DN $DN shot:05_frq5c_steps $DN $DN $DN $DN $DN $DN shot:06_frq5c_end key:clear run:3000 wake \
  $PH key:4 run:2500 shot:07_frq5d_form $EN $EN $EN $EN $CK shot:08_frq5d_answer \
  $PH key:3 run:2500 type:0.6 run:1500 shot:09_frq5c_L_edited $EN $EN $EN $EN $CK shot:10_frq5c_new \
  $PH key:4 run:2500 shot:11_frq5d_L_carried $EN $EN $EN $EN $CK shot:12_frq5d_new \
  $PH key:5 run:2500 shot:13_frq5e_form $EN $EN $EN $EN $CK shot:14_frq5e_answer save:$ST/$T-s2.ce
# s3: FRQ 4 (c): the graph page, then a fit of typed data (the graph drawn from it); FRQ 3 (c)(i): the written answer with its diagram
go 3 && $E $ST/$T-guide.ce $T-s3 key:2 run:2500 key:2 run:2500 key:4 run:2500 key:3 run:30000 wake shot:01_frq4c_graph $DN $DN $DN $DN shot:02_frq4c_text \
  $DN $DN $DN $DN $DN $DN shot:03_frq4c_end key:clear run:3000 wake key:4 run:2500 shot:04_fit_form "type:0.05,0.08,0.1,0.12" $EN "type:0.7096,0.8976,1.0035,1.0993" \
  shot:05_fit_filled $EN $EN $CK shot:06_fit_answer $STEPS shot:07_fit_steps $DN $DN $DN $DN shot:08_fit_graph $DN $DN $DN $DN shot:09_fit_end key:clear run:3000 wake \
  $PH key:clear run:2500 key:3 run:2500 shot:10_frq3 key:4 run:30000 wake shot:11_frq3ci_page $DN $DN $DN $DN shot:12_frq3ci_text key:clear run:3000 wake \
  key:2 run:30000 wake shot:13_frq3b_page $DN $DN $DN $DN $DN $DN shot:14_frq3b_more $DN $DN $DN $DN $DN $DN shot:15_frq3b_more save:$ST/$T-s3.ce
# s4: Formulas & diagrams (a page at once); a form's formula card with its fields blank; pi from F4; turntable (MC 25); bowl
go 4 && $E $ST/$T-guide.ce $T-s4 key:2 run:2500 key:3 run:2500 shot:01_formulas_list key:7 run:30000 wake shot:02_conical_page $DN $DN $DN shot:03_conical_more key:clear run:3000 wake \
  key:clear run:2500 key:1 run:2500 shot:04_situations key:2 run:2500 shot:05_flat_list key:6 run:2500 shot:06_form_blank key:f5 run:2500 shot:07_formula_card_blank \
  key:clear run:2500 shot:08_form_again type:2 $EN type:2 $EN type:5s $EN type:0.8 $EN type:0.5 shot:09_filled $CK shot:10_mc25_answer \
  $PH key:clear run:2500 key:1 run:2500 key:1 run:2500 shot:11_convert_form type:4 key:f4 run:2500 shot:12_f4_card key:enter run:2500 type:rad/s shot:13_pi_inserted \
  $EN $CK shot:14_convert_answer $STEPS shot:14b_convert_steps key:clear run:3000 wake $PH key:clear run:2500 key:7 run:2500 key:1 run:2500 type:0.1 $EN type:2.5hz $CK shot:15_bowl_answer \
  $STEPS shot:16_bowl_steps $DN $DN $DN $DN shot:17_bowl_more key:clear run:3000 wake save:$ST/$T-s4.ce
# s5: quit, relaunch: the guide; Collisions (unit 1) still answers: a floor bounce, p_f - p_i = 30
go 5 && $E $ST/$T-s4.ce $T-s5 key:2nd run:200 key:mode run:4000 shot:01_quit key:clear run:500 key:apps run:1500 key:2 run:16000 wake run:2000 wake \
  shot:02_relaunch_guide key:1 run:2500 shot:03_collisions key:1 run:2500 key:1 run:2500 key:1 run:2500 type:3 $EN type:-7 $EN type:3 $CK shot:04_bounce_answer \
  key:2nd run:200 key:mode run:4000 shot:05_quit_again
