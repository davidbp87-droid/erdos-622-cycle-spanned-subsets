#!/bin/sh
set -e
cd "$(dirname "$0")"
gcc -O2 -o code/enum_complements code/enum_complements.c
{ nice -n 10 ./code/enum_complements 4 0
  nice -n 10 ./code/enum_complements 6 1
  nice -n 10 ./code/enum_complements 8 2
  nice -n 10 ./code/enum_complements 10 3
} > data/reps.txt
nice -n 10 python3 code/upper.py
nice -n 10 python3 code/verify.py
