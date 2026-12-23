// expect: 9
#
#  define SIX 6
#	define THREE 3
 # /* comment */ ifdef SIX
%:  define NINE (SIX + THREE)
#	 endif
#	
# // a null directive with a comment
#/* a comment
   across lines */
int main(void) { return NINE; }
#
