#!/bin/sh
set -e
cd "$(dirname "$0")"
rat=../../bin/rat
for f in *.rat; do
	$rat -emit dot "$f" | dot -Granksep=0.15 -Gnodesep=0.15 -Tsvg -o "${f%.rat}.svg"
done
for job in fold:fold gvn:gvn max:simplifycfg forward:memoryopt; do
	$rat -passes "${job#*:}" -emit dot "${job%%:*}.rat" | dot -Granksep=0.15 -Gnodesep=0.15 -Tsvg -o "${job%%:*}-${job#*:}.svg"
done
