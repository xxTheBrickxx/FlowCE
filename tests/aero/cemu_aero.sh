#!/bin/bash
# The Aerospace edition in CEmu on the user's ROM: install a bundle on a clean state, launch (its menu opens by
# itself), Lift + drag + L/D (1.225 default, 50, 20, 0.5, 0.04) and its steps; Weight & balance > Find CG (1000,200,100
# at 40,70,100: 1300, 64000, 49.2308); Several changes (-100 at 100, +100 at 60: 46.1538); VOR A (radial 090, OBS
# 270: TO, centered) and its instrument; quit and relaunch.
#   bash tests/aero/cemu_aero.sh <bundle.b84 (Windows path)> [tag]
set -u
B=$(cd "$(dirname "$1")" && pwd)/$(basename "$1"); T=${2:-aero}
W="/mnt/$(echo "${B:1:1}" | tr 'A-Z' 'a-z')${B:2}"
E="bash $(dirname "$0")/../../tools/personal/emu/emu.sh"
ST=/home/aegis/flowce/states
PH="key:f5 run:2000 key:1 run:3000" # (more > Aerospace: the last list)
CK="key:enter run:45000 wake"
$E $ST/apps_menu.ce $T-s0 key:clear run:500 bundle:$W key:clear run:500 key:prgm run:1000 key:enter run:500 key:enter run:6000 \
  key:enter run:4000 key:enter run:30000 wait:900000 shot:01_success key:enter run:8000 key:clear run:500 key:apps run:1500 \
  key:2 run:5000 shot:02_splash key:enter run:16000 wake run:3000 wake shot:03_menu_at_launch \
  key:1 run:2500 key:enter run:800 type:50 key:enter run:800 type:20 key:enter run:800 type:0.5 key:enter run:800 type:0.04 $CK shot:04_lift_answer \
  $PH key:4 run:2500 key:1 run:2500 key:enter run:800 type:1000,200,100 key:enter run:800 type:40,70,100 key:enter run:800 shot:05_wb_filled $CK shot:06_wb_answer \
  key:enter run:30000 wake key:down run:800 key:down run:800 key:down run:800 key:down run:800 shot:07_wb_steps key:clear run:3000 wake \
  $PH key:2 run:2500 key:clear run:500 type:1000,200,100 key:enter run:800 key:clear run:500 type:40,70,100 key:enter run:800 key:clear run:500 type:-100,100 key:enter run:800 key:clear run:500 type:100,60 key:enter run:800 $CK shot:08_change_answer \
  $PH key:clear run:2500 key:6 run:2500 key:1 run:2500 key:clear run:500 type:90 key:enter run:800 key:clear run:500 type:270 key:enter run:800 key:enter run:800 $CK shot:09_vor_answer \
  key:enter run:30000 wake key:down run:800 key:down run:800 key:down run:800 shot:10_vor_instrument key:down run:800 key:down run:800 shot:11_vor_more key:clear run:3000 wake \
  key:2nd run:200 key:mode run:4000 key:clear run:500 key:apps run:1500 key:2 run:16000 wake run:2000 wake shot:12_relaunch
