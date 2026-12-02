#!/bin/bash
# The Test Guide in CEmu on the user's ROM (tools/personal/emu): install a bundle, then the nine representative problems
# (1 gradient, 2 implicit, 2 chain, 2 directional, 1 linear, 1 related rates) through more > Calc 3 > Test Guide, the
# formula card on blank forms, symbol entry (2nd x^2, F4's prime and pi mid-field), a cancelled card, an error at its
# field, a value changed and solved again, clear back up the lists, quit and relaunch.
#   bash tests/calc3/cemu_guide.sh <bundle.b84 (Windows path)> [tag]
# Screens: \\wsl.localhost\Ubuntu-24.04\home\<user>\flowce\shots\<tag>-s0 ... -s5
set -u
B=$(cd "$(dirname "$1")" && pwd)/$(basename "$1"); T=${2:-guide}
W="/mnt/$(echo "${B:1:1}" | tr 'A-Z' 'a-z')${B:2}"
E="bash $(dirname "$0")/../../tools/personal/emu/emu.sh"
ST=/home/aegis/flowce/states
GUIDE="key:f5 run:2000 key:enter run:2500 key:enter run:2500"   # more > Calc 3 (row 1 kept) > Test Guide
$E $ST/apps_menu.ce $T-s0 key:clear run:500 bundle:$W key:clear run:500 key:prgm run:1000 key:enter run:500 key:enter run:6000 \
  key:enter run:4000 key:enter run:30000 wait:900000 shot:01_success key:enter run:8000 key:clear run:500 key:apps run:1500 \
  key:2 run:5000 shot:02_splash key:enter run:16000 wake run:3000 wake shot:03_main save:$ST/$T-main.ce
$E $ST/$T-main.ce $T-s1 $GUIDE shot:01_guide key:1 run:2500 key:1 run:2500 key:f5 run:2500 shot:02_q1_formula_blank key:clear run:2500 \
  "type:x/(x^2+y^2)" key:enter run:800 "type:(3,4)" key:enter run:30000 wake shot:03_q1 \
  $GUIDE key:2 run:2500 key:1 run:2500 key:f5 run:2500 shot:04_q2_formula_blank key:clear run:2500 "type:x^2+x*y+y^2=7" key:enter run:800 \
  key:enter run:800 "type:(1,2)" key:enter run:30000 wake shot:05_q2 key:enter run:30000 wake key:up run:1500 shot:06_q2_steps_last key:clear run:3000 wake \
  $GUIDE key:2 run:2500 key:2 run:2500 key:clear run:800 "type:x^2+y^2+z^2=14" key:enter run:800 key:enter run:800 key:clear run:800 \
  "type:(1,2,3)" key:enter run:30000 wake shot:07_q3 save:$ST/$T-q3.ce
$E $ST/$T-q3.ce $T-s2 $GUIDE key:3 run:2500 key:1 run:2500 "type:x^2*y+3*y^2" key:enter run:800 "type:t^2" key:enter run:800 "type:e^t" \
  key:enter run:800 key:enter run:800 "type:=2" shot:01_q4_form key:enter run:40000 wake shot:02_q4 \
  $GUIDE key:3 run:2500 key:3 run:2500 key:clear run:800 "type:x^2+y^2" key:enter run:800 key:enter run:800 key:enter run:800 key:enter run:800 \
  shot:03_q5_form key:enter run:40000 wake shot:04_q5 \
  $GUIDE key:4 run:2500 key:2 run:2500 "type:x^2+y^2" key:enter run:800 "type:(3,4)" key:enter run:800 "type:(3,4)" key:enter run:30000 wake \
  shot:05_q6_Q_is_P key:clear run:800 "type:(0,0)" key:enter run:30000 wake shot:06_q6 \
  $GUIDE key:4 run:2500 key:4 run:2500 key:clear run:800 "type:x^2*y" key:enter run:800 key:clear run:800 "type:(1,2)" key:enter run:800 \
  "type:60" key:enter run:30000 wake shot:07_q7 save:$ST/$T-q7.ce
$E $ST/$T-q7.ce $T-s3 $GUIDE key:5 run:2500 key:1 run:2500 key:clear run:800 key:2nd run:200 key:sq run:800 "type:x^2+y^2" key:enter run:800 \
  key:clear run:800 "type:(3,4)" key:enter run:800 "type:(3.01,3.99)" shot:01_q8_form key:enter run:45000 wake shot:02_q8 \
  $GUIDE key:6 run:2500 shot:03_q9_kinds key:2 run:2500 key:1 run:2500 shot:04_q9_prefilled key:f5 run:2500 shot:05_q9_formula key:clear run:2500 \
  key:enter run:800 "type:r=3,h=8" key:enter run:800 type:r key:f4 run:2500 key:down run:800 key:down run:800 key:enter run:2500 "type:=1/2,h" \
  key:f4 run:2500 key:enter run:2500 "type:=-1" key:enter run:800 key:enter run:800 "type:cm^3" key:right run:300 "type:/s" shot:06_q9_filled \
  key:enter run:40000 wake shot:07_q9 save:$ST/$T-q9.ce
$E $ST/$T-q9.ce $T-s4 $GUIDE key:6 run:2500 key:2 run:2500 key:1 run:2500 shot:01_reopen_kept key:enter run:800 key:enter run:800 \
  key:left run:500 key:left run:500 key:left run:500 key:left run:500 shot:02_caret_mid key:f2 run:2500 shot:03_f2_card key:clear run:2500 \
  shot:04_after_cancel key:f4 run:2500 key:up run:800 key:up run:800 key:enter run:2500 shot:05_pi_mid key:del run:800 key:del run:800 \
  shot:06_pi_removed key:right run:400 key:right run:400 key:right run:400 key:right run:400 key:right run:400 key:del run:800 type:2 \
  shot:07_h_changed key:enter run:800 key:enter run:800 key:enter run:40000 wake shot:08_resolved \
  $GUIDE key:6 run:2500 shot:09_rates_kinds key:clear run:2500 shot:10_up_guide key:clear run:2500 shot:11_up_calc3 key:clear run:2500 \
  shot:12_closed save:$ST/$T-s4.ce
$E $ST/$T-s4.ce $T-s5 key:2nd run:200 key:mode run:4000 shot:01_quit key:clear run:500 key:apps run:1500 key:2 run:16000 wake run:2000 wake \
  shot:02_relaunch $GUIDE shot:03_guide_again key:clear run:2500 key:clear run:2500 save:$ST/$T-s5.ce
# upstream's own forms after Calc 3 (shared field slots): calculus > Applications > Area between curves, empty, y=x and y=x^2: 1/6
$E $ST/$T-s5.ce $T-s6 key:f2 run:2500 key:0 run:2500 key:1 run:2500 shot:01_area_form_empty "type:x" key:enter run:800 "type:x^2" \
  key:enter run:800 key:enter run:800 key:enter run:30000 wake shot:02_area_one_sixth
