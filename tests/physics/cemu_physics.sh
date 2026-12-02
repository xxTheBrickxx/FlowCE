#!/bin/bash
# The Physics edition in CEmu on the user's ROM (tools/personal/emu): install a bundle on a clean state, launch (the
# guide opens by itself), then the nine acceptance problems through the real menus (Collisions > family > situation >
# what to find), the formula card with blank fields, pi inserted from F4 midway through F(t) and taken out, a given
# corrected by going back one screen (more > Physics reopens the last list, the values kept), quit and relaunch.
#   bash tests/physics/cemu_physics.sh <bundle.b84 (Windows path)> [tag] [sessions: 0 1 2 ...]
# Screens: \\wsl.localhost\Ubuntu-24.04\home\<user>\flowce\shots\<tag>-s0 ... -s5
set -u
B=$(cd "$(dirname "$1")" && pwd)/$(basename "$1"); T=${2:-phys}; shift; shift
W="/mnt/$(echo "${B:1:1}" | tr 'A-Z' 'a-z')${B:2}"
E="bash $(dirname "$0")/../../tools/personal/emu/emu.sh"
ST=/home/aegis/flowce/states
ONLY=" ${*:-0 1 2 3 4 5} "
go() { case "$ONLY" in *" $1 "*) return 0 ;; esac; return 1; }
PH="key:f5 run:2000 key:1 run:3000"            # more > Physics: the list of the last problem (one step back)
CK="key:enter run:45000 wake"                    # enter on the last field: computed
# s0: install, launch: the guide by itself
go 0 && $E $ST/apps_menu.ce $T-s0 key:clear run:500 bundle:$W key:clear run:500 key:prgm run:1000 key:enter run:500 key:enter run:6000 \
  key:enter run:4000 key:enter run:30000 wait:900000 shot:01_success key:enter run:8000 key:clear run:500 key:apps run:1500 \
  key:2 run:5000 shot:02_splash key:enter run:16000 wake run:3000 wake shot:03_guide_at_launch save:$ST/$T-guide.ce
# s1: angled sticking (formula card blank first), its steps; elastic with symbols
go 1 && $E $ST/$T-guide.ce $T-s1 key:1 run:2500 shot:01_collisions key:5 run:2500 shot:02_angle_list key:1 run:2500 shot:03_form_blank \
  key:f5 run:2500 shot:04_formula_blank key:clear run:2500 shot:05_form_again \
  type:8 key:enter run:800 type:10,e key:enter run:800 type:3 key:enter run:800 type:20,s shot:06_filled $CK shot:07_answer \
  key:enter run:30000 wake shot:08_steps key:down run:800 key:down run:800 key:down run:800 key:down run:800 key:down run:800 key:down run:800 shot:09_steps_more \
  key:down run:800 key:down run:800 key:down run:800 key:down run:800 key:down run:800 key:down run:800 key:down run:800 key:down run:800 shot:10_steps_end key:clear run:3000 wake \
  $PH key:clear run:2500 shot:11_back_collisions key:4 run:2500 key:1 run:2500 \
  type:m key:enter run:800 type:v key:enter run:800 type:3m key:enter run:800 shot:12_elastic_filled key:enter run:800 $CK shot:13_elastic save:$ST/$T-s1.ce
# s2: F(t): pi from F4 midway, taken out, 6 typed there; J and v_f. The graph, v_i typed wrong, then corrected one screen back
go 2 && $E $ST/$T-s1.ce $T-s2 $PH key:clear run:2500 key:2 run:2500 shot:01_force_list key:2 run:2500 \
  type:10+t^2 key:left run:400 key:left run:400 key:left run:400 key:left run:400 shot:02_caret_before_t key:f4 run:2500 shot:03_f4_card \
  key:enter run:2500 shot:04_pi_inserted key:del run:600 shot:05_pi_removed type:6 shot:05_six_there key:enter run:800 key:enter run:800 \
  type:5 key:enter run:800 type:30 key:enter run:800 shot:06_filled $CK shot:07_answer \
  $PH key:4 run:2500 "type:(0,0),(2,4),(4,0),(6,-2)" key:enter run:800 type:2 key:enter run:800 type:1 shot:08_graph_vi_wrong $CK shot:09_answer_wrong \
  $PH shot:10_back_one_screen key:enter run:2500 shot:11_values_kept key:down run:600 key:down run:600 key:clear run:600 type:-1 shot:12_corrected \
  $CK shot:13_answer_right key:enter run:30000 wake shot:14_steps key:down run:800 key:down run:800 key:down run:800 key:down run:800 shot:15_steps_areas key:clear run:3000 wake save:$ST/$T-s2.ce
# s3: the rebound (floor), the puck (wall)
go 3 && $E $ST/$T-s2.ce $T-s3 $PH key:clear run:2500 key:1 run:2500 shot:01_bounce_list key:1 run:2500 shot:02_floor_list key:1 run:2500 \
  shot:03_form type:3 key:enter run:800 type:-7 key:enter run:800 type:3 $CK shot:04_answer key:enter run:30000 wake key:down run:800 key:down run:800 \
  key:down run:800 key:down run:800 key:down run:800 key:down run:800 shot:05_steps_sizes key:down run:800 key:down run:800 key:down run:800 key:down run:800 shot:06_steps_end key:clear run:3000 wake \
  $PH key:clear run:2500 key:2 run:2500 shot:07_wall_list key:4 run:2500 type:0.5 key:enter run:800 type:6.4 key:enter run:800 type:-3.6 key:enter run:800 type:0.05 \
  $CK shot:08_puck save:$ST/$T-s3.ce
# s4: the explosion with symbols, the successive collisions, the maximum compression
go 4 && $E $ST/$T-s3.ce $T-s4 $PH key:clear run:2500 key:clear run:2500 key:6 run:2500 shot:01_explode_list key:1 run:2500 \
  type:3m/4 key:right run:300 key:enter run:800 type:-v0/2 key:right run:300 key:enter run:800 type:m/4 key:right run:300 key:enter run:800 type:v0 shot:02_filled $CK shot:03_explosion \
  $PH key:clear run:2500 key:7 run:2500 shot:04_stages_list key:1 run:2500 type:6 key:enter run:800 type:6 key:enter run:800 type:6 key:enter run:800 type:5 $CK shot:05_stages \
  $PH key:2 run:2500 key:clear run:600 type:1 key:enter run:800 type:4 key:enter run:800 type:1 key:enter run:800 key:enter run:800 type:100 shot:06_spring_filled $CK shot:07_spring \
  key:enter run:30000 wake key:down run:800 key:down run:800 key:down run:800 key:down run:800 key:down run:800 key:down run:800 key:down run:800 key:down run:800 shot:08_spring_steps key:clear run:3000 wake save:$ST/$T-s4.ce
# s5: quit, relaunch: the guide again; a concept card over its list
go 5 && $E $ST/$T-s4.ce $T-s5 key:2nd run:200 key:mode run:4000 shot:01_quit key:clear run:500 key:apps run:1500 key:2 run:16000 wake run:2000 wake \
  shot:02_relaunch_guide key:1 run:2500 key:8 run:2500 shot:03_concepts key:1 run:2500 shot:04_concept_card key:clear run:2500 shot:05_list_again \
  key:clear run:2500 key:clear run:2500 key:2 run:2500 shot:06_math_tools key:clear run:2500 key:clear run:2500 shot:07_closed
