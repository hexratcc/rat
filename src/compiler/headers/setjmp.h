#ifndef _RATCC_SETJMP_H
#define _RATCC_SETJMP_H

typedef struct {
	long long __rat_jb[32];
} __rat_jmp_buf_record;
typedef __rat_jmp_buf_record jmp_buf[1];

int setjmp(jmp_buf env);
void longjmp(jmp_buf env, int val);

#endif
