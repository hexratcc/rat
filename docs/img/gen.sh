#!/bin/sh
set -e
cd "$(dirname "$0")"
rat=../../bin/rat
for f in *.rat; do
	$rat -emit dot "$f" | dot -Tsvg -o "${f%.rat}.svg"
done
for job in fold:fold gvn:gvn max:simplifycfg forward:memoryopt; do
	$rat -passes "${job#*:}" -emit dot "${job%%:*}.rat" | dot -Tsvg -o "${job%%:*}-${job#*:}.svg"
done
