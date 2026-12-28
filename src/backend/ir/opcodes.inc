// One row per Opcode in enum order, see opcode.h
// name          mnemonic        cfg side comm ctrl min max  input names

// control / structural
OP(Start,        "start",        1,  0,   0,   -1,   0,   0,  "")
OP(Stop,         "stop",         1,  1,   0,   -1,   0,  -1,  "")
OP(Return,       "return",       1,  1,   0,    0,   2,   3,  "ctrl mem")
OP(Region,       "region",       1,  0,   0,   -1,   1,  -1,  "")
OP(If,           "if",           1,  0,   0,    0,   2,   2,  "ctrl cond")
OP(Proj,         "proj",         0,  0,   0,   -1,   1,   1,  "src")
OP(Phi,          "phi",          0,  0,   0,    0,   1,  -1,  "region")

// constants
OP(Constant,     "const",        0,  0,   0,   -1,   0,   0,  "")

// binary arithmetic / logic
OP(Add,          "add",          0,  0,   1,   -1,   2,   2,  "")
OP(Sub,          "sub",          0,  0,   0,   -1,   2,   2,  "")
OP(Mul,          "mul",          0,  0,   1,   -1,   2,   2,  "")
OP(SDiv,         "sdiv",         0,  0,   0,   -1,   2,   2,  "")
OP(UDiv,         "udiv",         0,  0,   0,   -1,   2,   2,  "")
OP(SRem,         "srem",         0,  0,   0,   -1,   2,   2,  "")
OP(URem,         "urem",         0,  0,   0,   -1,   2,   2,  "")
OP(And,          "and",          0,  0,   1,   -1,   2,   2,  "")
OP(Or,           "or",           0,  0,   1,   -1,   2,   2,  "")
OP(Xor,          "xor",          0,  0,   1,   -1,   2,   2,  "")
OP(Shl,          "shl",          0,  0,   0,   -1,   2,   2,  "")
OP(LShr,         "lshr",         0,  0,   0,   -1,   2,   2,  "")
OP(AShr,         "ashr",         0,  0,   0,   -1,   2,   2,  "")
OP(Rotl,         "rotl",         0,  0,   0,   -1,   2,   2,  "")
OP(Rotr,         "rotr",         0,  0,   0,   -1,   2,   2,  "")
// floating-point arithmetic
OP(FAdd,         "fadd",         0,  0,   1,   -1,   2,   2,  "")
OP(FSub,         "fsub",         0,  0,   0,   -1,   2,   2,  "")
OP(FMul,         "fmul",         0,  0,   1,   -1,   2,   2,  "")
OP(FDiv,         "fdiv",         0,  0,   0,   -1,   2,   2,  "")

// unary
OP(Neg,          "neg",          0,  0,   0,   -1,   1,   1,  "")
OP(Not,          "not",          0,  0,   0,   -1,   1,   1,  "")
// bit counts
OP(Clz,          "clz",          0,  0,   0,   -1,   1,   1,  "")
OP(Ctz,          "ctz",          0,  0,   0,   -1,   1,   1,  "")
OP(Popcnt,       "popcnt",       0,  0,   0,   -1,   1,   1,  "")
OP(Bswap,        "bswap",        0,  0,   0,   -1,   1,   1,  "")
OP(FNeg,         "fneg",         0,  0,   0,   -1,   1,   1,  "")
OP(FSqrt,        "fsqrt",        0,  0,   0,   -1,   1,   1,  "")
OP(FAbs,         "fabs",         0,  0,   0,   -1,   1,   1,  "")

// comparisons
OP(Eq,           "eq",           0,  0,   1,   -1,   2,   2,  "")
OP(Ne,           "ne",           0,  0,   1,   -1,   2,   2,  "")
OP(Slt,          "slt",          0,  0,   0,   -1,   2,   2,  "")
OP(Sle,          "sle",          0,  0,   0,   -1,   2,   2,  "")
OP(Ult,          "ult",          0,  0,   0,   -1,   2,   2,  "")
OP(Ule,          "ule",          0,  0,   0,   -1,   2,   2,  "")
// floating-point comparisons
OP(FEq,          "feq",          0,  0,   1,   -1,   2,   2,  "")
OP(FNe,          "fne",          0,  0,   1,   -1,   2,   2,  "")
OP(FLt,          "flt",          0,  0,   0,   -1,   2,   2,  "")
OP(FLe,          "fle",          0,  0,   0,   -1,   2,   2,  "")
OP(FGt,          "fgt",          0,  0,   0,   -1,   2,   2,  "")
OP(FGe,          "fge",          0,  0,   0,   -1,   2,   2,  "")

// conversions
OP(Trunc,        "trunc",        0,  0,   0,   -1,   1,   1,  "")
OP(SExt,         "sext",         0,  0,   0,   -1,   1,   1,  "")
OP(ZExt,         "zext",         0,  0,   0,   -1,   1,   1,  "")
// int<->float and float<->float conversions
OP(SIToFP,       "sitofp",       0,  0,   0,   -1,   1,   1,  "")
OP(UIToFP,       "uitofp",       0,  0,   0,   -1,   1,   1,  "")
OP(FPToSI,       "fptosi",       0,  0,   0,   -1,   1,   1,  "")
OP(FPToUI,       "fptoui",       0,  0,   0,   -1,   1,   1,  "")
OP(FPExt,        "fpext",        0,  0,   0,   -1,   1,   1,  "")
OP(FPTrunc,      "fptrunc",      0,  0,   0,   -1,   1,   1,  "")
// the same bits as another scalar type of the same width
OP(Bitcast,      "bitcast",      0,  0,   0,   -1,   1,   1,  "")

// memory
OP(Load,         "load",         0,  0,   0,    0,   3,   3,  "ctrl mem addr")
OP(Store,        "store",        0,  1,   0,    0,   4,   4,  "ctrl mem addr val")

// calls
OP(Call,         "call",         0,  1,   0,    0,   2,  -1,  "ctrl mem")

// assembly
OP(Asm,          "asm",          0,  1,   0,    0,   2,  -1,  "ctrl mem")

// storage, a pointer to a module global or a fixed-size frame slot
OP(Global,       "global",       0,  0,   0,   -1,   0,   0,  "")
OP(Alloc,        "alloc",        0,  0,   0,   -1,   0,   0,  "")

// dynamic stack
OP(StackAlloc,   "stackalloc",   0,  1,   0,    0,   3,   3,  "ctrl mem size")
OP(StackSave,    "stacksave",    0,  1,   0,    0,   2,   2,  "ctrl mem")
OP(StackRestore, "stackrestore", 0,  1,   0,    0,   3,   3,  "ctrl mem saved")

// multi-way branch, control and selector in, one control proj per slot, the selector
// must be in [0, slots) (emitter guards it)
OP(Switch,       "switch",       1,  0,   0,    0,   2,   2,  "ctrl sel")

// vector lane ops
OP(Splat,        "splat",        0,  0,   0,   -1,   1,   1,  "val")
OP(Extract,      "extract",      0,  0,   0,   -1,   1,   1,  "vec")
OP(Pack,         "pack",         0,  0,   0,   -1,   1,  -1,  "")
OP(Shuffle,      "shuffle",      0,  0,   0,   -1,   2,   2,  "")

// branch-free choice
OP(Select,       "select",       0,  0,   0,   -1,   3,   3,  "")
