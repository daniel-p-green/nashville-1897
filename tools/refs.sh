#!/bin/bash
# Makes the small, local-only copies of the 1897 photographs shown on the place cards. Reads Research, writes web/local-reference only.
cd "$(dirname "$0")/.."; R=../Research; O=web/local-reference; mkdir -p "$O"
one(){ f=$(ls "$R"/Photos/$1*.jpg "$R"/Plates/$1*.jpg 2>/dev/null | head -1); ffmpeg -v error -y -i "$f" -vf "$2" -q:v 4 "$O/$1.jpg"; }
eye="crop=iw*.392:ih*.80:iw*.099:ih*.068"           # left half of the stereo card
for k in S15 S16 S17 S19 S22 S23 S24 S25 S27 S30 S32 S34 S37 S38; do one $k "$eye" & done
plate(){ one $1 "crop=iw*$2:ih*$3:iw*$4:ih*$5,scale=1100:-1" & }
plate R46 .54 .70 .185 .185; plate R48 .705 .885 .145 .065; plate R51 .715 .87 .135 .07; plate R52 .735 .87 .11 .07; plate R54 .74 .875 .135 .07; plate R56 .76 .87 .12 .08; plate R47 .87 .885 .05 .04
wait; for k in s29 s39; do ffmpeg -v error -y -i out/ref/$k.png -vf scale=1465:-1 -q:v 4 "$O/$k-left-eye.jpg"; done; ls "$O"
