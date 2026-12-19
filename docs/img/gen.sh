#!/bin/sh
set -e
cd "$(dirname "$0")"
rat=../../bin/rat
for f in *.rat; do
	$rat -emit dot "$f" | dot -Tsvg -o "${f%.rat}.svg"
done
