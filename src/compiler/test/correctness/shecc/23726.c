// expect: 3
#  if 0
#  if 1
#
#  else
#  endif
#  define RESULT 0
#  elif 1
#	define RESULT 3
#  endif
int main(void) { return RESULT; }
