#!/bin/sh
# sheet.sh out.png columns a.pgm b.pgm ...: contact sheet with square pixels
o=$1; c=$2; shift 2
montage -label '%f' "$@" -filter Lanczos -resize '461x576!' -tile ${c}x -geometry +4+4 -background '#333' -fill white "$o"
