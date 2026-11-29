#ifndef RAT_PASS_EMIT_GRAPHEMITTER_H
#define RAT_PASS_EMIT_GRAPHEMITTER_H

#include "core.h"
#include "pass/pass.h"

#include <iosfwd>

namespace rat {
	struct Function;
	struct Node;
	struct Type;

	namespace detail {
		// one use of a value, depth is the longest input path of the user
		struct Use {
			const Node* user;
			U32 input;
			U32 depth;

			B32 operator<(const Use& other) const { return depth < other.depth; }
		};

		void writeId(std::ostream& os, U32 fnIndex, const Node* n);
		void writeHtml(std::ostream& os, const String& s);
		String memOperandName(const Node* n, U32 k);
		String portName(const Node* n, U32 i);
		void writeTitle(std::ostream& os, const Node* n);
		U32 outCount(const Node* n);
		U32 outElem(const Node* from, const Node* to);
		String outName(const Node* n, U32 e);
		void writeCell(std::ostream& os, C8 side, U32 port, U32 span, const String& text);
		void writeNode(std::ostream& os, U32 fnIndex, const Node* n);
		const Type* carriedType(const Node* from, const Node* to);
		const C8* edgeColor(const Type* t);
		const C8* edgeStyle(const Type* t);
		U32 depthOf(const Node* n, Map<const Node*, U32>& depth, Set<const Node*>& walking);
		void writeSplit(std::ostream& os, U32 fnIndex, const Node* n, U32 elem, U32 level);
		void writeUse(std::ostream& os, U32 fnIndex, const Use& use, const C8* style);
		void writeValue(std::ostream& os, U32 fnIndex, const Node* n, U32 elem, List<Use>& uses);
		void emitFunction(std::ostream& os, U32 index, const Function& fn);
	} // namespace detail

	struct GraphEmitterPass : Pass {
		explicit GraphEmitterPass(std::ostream& os);

		B32 run(Module& module, const TargetInfo& target) override;
	private:
		std::ostream* os;
	};
} // namespace rat

#endif
