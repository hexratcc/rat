#!/bin/sh
set -e
cd "$(dirname "$0")"
rat=../../bin/rat

# compact style so the graph is readable at the height of its code
# a single output goes into the label row, bigger text, less padding
draw() {
	perl -pe 's{<tr><td colspan="(\d+)">&#160;([^<]*?)&#160;</td></tr><tr><td port="o0" colspan="\1" valign="bottom">&#160;([^<]*?)&#160;</td></tr></table>}{<tr><td port="o0" colspan="$1">&#160;$2 : $3&#160;</td></tr></table>}g; s/cellpadding="3"/cellpadding="1"/g; s/fontsize=10/fontsize=17/' |
		dot -Granksep=0.05 -Gnodesep=0.05 -Tsvg -o "$1"
}

for f in *.rat; do
	$rat -emit dot "$f" | draw "${f%.rat}.svg"
done
for job in fold:fold gvn:gvn max:simplifycfg forward:memoryopt; do
	$rat -passes "${job#*:}" -emit dot "${job%%:*}.rat" | draw "${job%%:*}-${job#*:}.svg"
done
