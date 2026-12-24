#!/bin/bash
# Usage: validate.sh <pluginval> <level> <plugin>...  Prints the log, and repeats its tail as an annotation on failure.
PV=$1; L=$2; shift 2; R=0
for f in "$@"; do
  $PV --strictness-level "$L" --validate "$f" > pv.log 2>&1; c=$?; cat pv.log
  if [ $c -ne 0 ]; then R=1; echo "::error title=pluginval $(basename "$f") exit $c::$( { grep -iE '!!!|fail|error|crash' pv.log | head -20; tail -25 pv.log; } | tr -d '\r' | sed 's/%/%25/g' | awk '{printf "%s%%0A",$0}')"; fi
done
exit $R
