#!/bin/bash
# The Math edition's regression in CEmu (the user's ROM): a clean install of a bundle, launch, more > Calc 3 >
# Implicit > dy/dx with x^2+x*y+y^2=7 at (1,2) (y' = -4/5), quit, relaunch.
#   bash tests/calc3/cemu_math_regression.sh <bundle.b84 (Windows path)> [tag]
set -u
B=$(cd "$(dirname "$1")" && pwd)/$(basename "$1"); T=${2:-mathreg}
W="/mnt/$(echo "${B:1:1}" | tr 'A-Z' 'a-z')${B:2}"
E="bash $(dirname "$0")/../../tools/personal/emu/emu.sh"
ST=/home/aegis/flowce/states
$E $ST/apps_menu.ce $T key:clear run:500 bundle:$W key:clear run:500 key:prgm run:1000 key:enter run:500 key:enter run:6000 \
  key:enter run:4000 key:enter run:30000 wait:900000 shot:01_success key:enter run:8000 key:clear run:500 key:apps run:1500 \
  key:2 run:5000 shot:02_splash key:enter run:16000 wake run:3000 wake shot:03_main \
  key:f5 run:2000 shot:04_more key:enter run:2500 shot:05_calc3 key:2 run:2500 shot:06_implicit key:1 run:2500 \
  "type:x^2+x*y+y^2=7" key:enter run:800 key:enter run:800 "type:(1,2)" shot:07_filled key:enter run:30000 wake shot:08_answer \
  key:2nd run:200 key:mode run:4000 shot:09_quit key:clear run:500 key:apps run:1500 key:2 run:16000 wake run:2000 wake shot:10_relaunch
