#!/bin/bash
# Renders the three matched views from the one world and lays them beside their photographs.
# usage: tools/pairs.sh OUTDIR [height]   (needs the local master crops listed in evidence/ledger.md)
cd "$(dirname "$0")/.."; O=${1:-captures}; H=${2:-1295}; EV=${EV:-out/ref}; mkdir -p "$O"
eval "$(python3 - "$H" <<'P'
import json,sys
H=int(sys.argv[1]);d=json.load(open('evidence/fit_other.json'));import math;d['S29']=[-44.6,8.9,-246.4,math.radians(134.3),-0.16579,2989.8,0.01774,849.0] # bank-constrained solution, same as web/places.js; the free fit in fit_other.json contradicts M01
k=H/2590
for n in('S39','S29'):
    x,y,z,yaw,pit,f,ro,cx=d[n];hw=max(cx,2440-cx);W=round(2*hw*k);W+=W%2
    print(f'{n}="{W} {H} {x} {y} {z} {yaw} {pit} {hw/f} {1295/f} 0 {ro}"; {n}C="{round(2440*k)}:{H}:{round((hw-cx)*k)}:0"')
print(f'W={round(2440*k)}')
P
)"
one(){ ffmpeg -v error -y -i "$EV/$1.png" -i "$O/$2.png" -filter_complex "[0]scale=$W:$H[a];[a][1]hstack" -q:v 2 "$O/$2_pair.jpg"; }
( ./out/shoreline shot "$O/s36_live.png" $W $H && one s36 s36_live ) &
for n in S39 S29; do ( set -- ${!n}; C=${n}C; l=$(echo $n|tr A-Z a-z); ./out/shoreline shot "$O/$l.tmp.png" $1 $2 $3 $4 $5 $6 $7 $8 $9 ${10} ${11} && ffmpeg -v error -y -i "$O/$l.tmp.png" -vf crop=${!C} "$O/${l}_live.png" && rm "$O/$l.tmp.png" && one $l ${l}_live ) & done; wait
