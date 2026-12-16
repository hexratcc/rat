#include "ir/opcode.h"

namespace rat {
	namespace detail {
		const OpcodeInfo kOpcodeInfo[] = {
#define OP(name, ...) {__VA_ARGS__},
#include "ir/opcodes.inc"
#undef OP
		};
	} // namespace detail

	const OpcodeInfo& getOpcodeInfo(Opcode op) { return detail::kOpcodeInfo[(U32)op]; }
} // namespace rat
