#!/bin/bash
# Calc 3: Extrema & Optimization in CEmu on the user's ROM. Phase "install": the bundle on a clean state, launch (the
# quiz menu opens by itself), state saved. Phase "search": every required question opening, partial, ambiguous and
# zero-result queries, a result opened and left (the query kept). Phase "solve": forms filled, answers, steps, an edit
# and recompute, quit and relaunch. Screens: \\wsl.localhost\Ubuntu-24.04\home\<user>\flowce\shots\<tag>-<phase>\
#   bash tests/cx/cemu_cx.sh <bundle.b84 (Windows path)> <tag> [install|search|solve ...]
set -u
B=$(cd "$(dirname "$1")" && pwd)/$(basename "$1"); T=$2; shift 2
W="/mnt/$(echo "${B:1:1}" | tr 'A-Z' 'a-z')${B:2}"
EMU="$(dirname "$0")/../../tools/personal/emu/emu.sh"
ST=/home/aegis/flowce/states
S0=$ST/cx_$T.ce
q() { printf 'key:clear\nrun:1500\ntype:%s\nrun:4000\nshot:%s\n' "$1" "$2"; } # (in the search: a new query, its results)
for P in "${@:-install search solve}"; do case $P in
install) bash "$EMU" $ST/apps_menu.ce $T-install key:clear run:500 bundle:$W key:clear run:500 key:prgm run:1000 key:enter run:500 key:enter run:6000 \
  key:enter run:4000 key:enter run:30000 wait:900000 shot:01_success key:enter run:8000 key:clear run:500 key:apps run:1500 \
  key:2 run:5000 shot:02_splash key:enter run:16000 wake run:3000 wake shot:03_menu_at_launch save:$S0 ;;
search) IFS=$'\n'; bash "$EMU" $S0 $T-search key:0 run:3000 shot:00_all_topics \
  $(q "find the point on the plane closest to" 01_closest) $(q "find the maximum and minimum values of f subject to" 02_subject_to) \
  $(q "maximize xyz given x+y+z" 03_xyz) $(q "find the least squares line through these points" 04_lsq) \
  $(q "find the line of best fit" 05_best_fit) $(q "find the absolute max and min on the closed region" 06_closed_region) \
  $(q "find the extrema on and inside the triangle" 07_triangle) $(q "use the second derivative test to" 08_second_deriv) \
  $(q "classify each critical point" 09_classify) $(q "find all critical points of" 10_all_crit) \
  $(q "find a critical point where a partial derivative does not exist" 11_dne) \
  $(q "find the dimensions of the box with largest volume" 12_box) $(q "find the distance from a point to a line" 13_point_line) \
  $(q "max and min" 14_ambiguous) $(q "lagr" 15_partial) $(q "crit pts" 16_abbrev) $(q "qwzx" 17_no_match) \
  key:clear run:1500 shot:18_cleared key:clear run:3000 shot:19_back_to_topics \
  key:0 run:3000 shot:20_search_again_query_kept $(q "on and inside the triangle" 21_triangle) key:enter run:4000 shot:22_form_opened \
  key:clear run:4000 shot:23_back_query_kept key:down run:1500 shot:24_moved key:clear run:1500 key:clear run:3000 key:clear run:3000 \
  key:1 run:2500 shot:25_lagrange_list type:c run:3000 shot:26_letter_opens_search "type:{2nd}+y" run:3000 shot:27_symbols_kept ;;
solve) IFS=$'\n'; CK=$'key:enter\nrun:60000\nwake\nrun:2000\nwake'; DN=$'key:down\nrun:800\nkey:down\nrun:800\nkey:down\nrun:800\nkey:down\nrun:800'
  HOME_=$'key:2nd\nrun:200\nkey:mode\nrun:4000\nkey:clear\nrun:500\nkey:apps\nrun:1500\nkey:2\nrun:16000\nwake\nrun:30000\nwake'
  # (an answer, on the main screen: quit (2nd mode) and launch again: the home list (a relaunch each time). Counting
  # clears is no way home: one too many on the main screen asks "Clear the history?")
  ST_=$'key:enter\nrun:30000\nwake' # (an answer: its steps)
  # (a form's fields open empty, or with a value of the same name typed earlier in that list: clear it first then;
  # clear on an empty field closes the form)
  bash "$EMU" $S0 $T-solve key:0 run:3000 "type:find the point on the plane closest to" run:4000 shot:01_q key:enter run:4000 shot:02_dist_form \
  "type:(1,2,3)" key:enter run:800 type:x+y+z=0 run:800 shot:03_filled $CK shot:04_dist_answer \
  $ST_ shot:05_steps $DN shot:06_steps_more key:clear run:3000 wake \
  key:f5 run:2500 key:1 run:3000 shot:07_back_in_guide key:0 run:3000 shot:08_query_kept \
  key:clear run:1500 "type:classify each critical point" run:4000 shot:09_q key:enter run:4000 shot:10_form \
  type:x^4+y^4 run:800 $CK shot:11_x4y4_answer $ST_ shot:12_steps $DN $DN shot:13_d0_reasoning key:clear run:3000 wake \
  key:f5 run:2500 key:1 run:3000 shot:14_list_again key:3 run:4000 shot:15_form_kept key:clear run:500 type:x^4-y^4 run:800 $CK shot:16_edited_answer \
  $HOME_ shot:17_home key:1 run:2500 key:3 run:4000 type:x*y key:enter run:800 type:x^2+y^2=1 key:enter run:800 shot:18_lag_form $CK shot:19_lag_answer $ST_ run:60000 wake $DN shot:20_lag_steps key:clear run:3000 wake \
  $HOME_ key:2 run:2500 key:3 run:4000 "type:(0,1),(1,2),(2,2)" run:800 $CK shot:21_lsq_answer $ST_ $DN $DN shot:22_lsq_steps $DN $DN shot:23_lsq_more key:clear run:3000 wake \
  $HOME_ key:3 run:2500 key:3 run:4000 type:x^2+y^2 key:enter run:800 "type:(0,0),(2,0),(0,2)" run:800 $CK shot:24_tri_answer $ST_ $DN $DN $DN shot:25_tri_steps key:clear run:3000 wake \
  $HOME_ key:3 run:2500 $DN $DN key:down run:800 shot:26_abs_list key:enter run:8000 wake shot:27_edge_example $DN $DN shot:28_edge_more key:clear run:3000 wake \
  key:clear run:2500 key:5 run:2500 key:3 run:4000 type:12 key:enter run:800 type:12 run:800 $CK shot:29_box_answer $ST_ $DN shot:30_box_steps key:clear run:3000 wake \
  $HOME_ key:6 run:2500 key:3 run:4000 type:x^3-3*x+y^3-3*y run:800 $CK shot:31_crit_answer $ST_ $DN $DN shot:32_crit_steps key:clear run:3000 wake \
  key:f5 run:2500 key:1 run:3000 key:4 run:4000 key:clear run:500 key:math run:1500 key:3 run:1500 type:x key:right run:300 type:+y^2 run:800 shot:33_fail_form $CK shot:34_fail_answer $ST_ $DN shot:35_fail_steps key:clear run:3000 wake \
  $HOME_ key:8 run:2500 key:1 run:2500 shot:36_q1_list key:1 run:8000 wake shot:37_q1_problem key:clear run:3000 wake key:2 run:8000 wake shot:38_q1_hint1 key:clear run:3000 wake \
  key:4 run:60000 wake run:2000 wake shot:39_q1_solution $DN $DN shot:40_q1_solution_more key:clear run:3000 wake \
  key:clear run:2500 key:clear run:2500 key:clear run:2500 key:2nd run:200 key:mode run:4000 shot:41_quit key:clear run:500 key:apps run:1500 key:2 run:16000 wake run:2000 wake shot:42_relaunch ;;
esac; done
