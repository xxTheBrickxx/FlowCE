#!/bin/bash
# Aerospace in CEmu: Convert units (speed 100kt: 51.4444 m/s, 115.078 mph; temperature 59F: 288.15 K, 15 C) and
# Find CG with limits (1000,200,100 at 40,70,100, limits 35,47: aft of the limit).
#   bash tests/aero/cemu_conv.sh <bundle.b84> [tag]
set -u
B=$(cd "$(dirname "$1")" && pwd)/$(basename "$1"); T=${2:-aeroconv}
W="/mnt/$(echo "${B:1:1}" | tr 'A-Z' 'a-z')${B:2}"
E="bash $(dirname "$0")/../../tools/personal/emu/emu.sh"
ST=/home/aegis/flowce/states
PH="key:f5 run:2000 key:1 run:3000"
CK="key:enter run:45000 wake"
ST8="key:enter run:30000 wake key:down run:800 key:down run:800 key:down run:800"
$E $ST/apps_menu.ce $T-s0 key:clear run:500 bundle:$W key:clear run:500 key:prgm run:1000 key:enter run:500 key:enter run:6000 \
  key:enter run:4000 key:enter run:30000 wait:900000 key:enter run:8000 key:clear run:500 key:apps run:1500 \
  key:2 run:5000 key:enter run:16000 wake run:3000 wake shot:01_menu \
  key:7 run:2500 key:1 run:2500 type:100kt $CK shot:02_kt_answer $ST8 shot:03_kt_steps key:clear run:3000 wake \
  $PH key:clear run:2500 key:7 run:2500 key:6 run:2500 type:59F $CK $ST8 shot:04_temp_steps key:clear run:3000 wake \
  $PH key:clear run:2500 key:4 run:2500 key:1 run:2500 key:enter run:800 type:1000,200,100 key:enter run:800 type:40,70,100 key:enter run:800 type:35,47 $CK shot:05_wb_lim $ST8 key:down run:800 key:down run:800 shot:06_wb_lim_steps
