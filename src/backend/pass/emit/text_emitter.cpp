#include "pass/emit/text_emitter.h"

#include "ir/function.h"
#include "ir/module.h"
#include "ir/node.h"

#include <ostream>

namespace rat {
	String TextEmitterPass::quoteBytes(const List<U8>& bytes) {
		// raw bytes as a quoted string: printable ASCII verbatim, everything
		// else (and " and \) as a \HH hex escape, so the form round-trips
		static const C8* hex = "0123456789abcdef";
		String out = "\"";
		for(U8 b : bytes) {
			if(b >= 0x20 && b <= 0x7e && b != '"' && b != '\\') {
				out.push_back((C8)b);
			} else {
				out.push_back('\\');
				out.push_back(hex[b >> 4]);
				out.push_back(hex[b & 0xf]);
			}
		}
		out.push_back('"');
		return out;
	}

	void TextEmitterPass::ref(const Node* node) {
		if(!node) {
			*os << "<null>";
			return;
		}
		U32 id = node->getId();
		*os << TempColors[id % std::size(TempColors)] << 'v' << id << Reset;
	}

	void TextEmitterPass::emitOperands(const Node* node) {
		for(U32 i = 0; i < node->getInputCount(); ++i) {
			*os << (i ? ", " : " ");
			ref(node->getInput(i));
		}
	}

	void TextEmitterPass::emitNode(const Node* node) {
		*os << "  ";
		ref(node);
		*os << " = " << node->getMnemonic() << " : ";
		node->getType()->print(*os);

		if(const ProjNode* proj = dyn_cast<ProjNode>(node)) {
			*os << Green << "  #" << proj->getIndex() << Reset;
			if(*proj->getLabel())
				*os << Green << " \"" << proj->getLabel() << "\"" << Reset;
			*os << Green << " of " << Reset;
			ref(proj->getProducer());
			return;
		}
		Opcode op = node->getOpcode();
		String payload;
		if(op == Opcode::Constant)
			payload = std::to_string(node->getImm());
		else if(op == Opcode::Extract || op == Opcode::Shuffle)
			payload = "#" + std::to_string(node->getImm());
		else if(const CallNode* call = dyn_cast<CallNode>(node))
			payload = "\"" + call->getCallee() + (call->isVarArgs() ? "\"" : "\" fixed");
		else if(const GlobalNode* global = dyn_cast<GlobalNode>(node))
			payload = "\"" + global->getSymbol() + "\"";
		else if(const AsmNode* inlineAsm = dyn_cast<AsmNode>(node))
			payload = quoteBytes(List<U8>(inlineAsm->getText().begin(), inlineAsm->getText().end()));
		else if(const AllocNode* alloc = dyn_cast<AllocNode>(node))
			payload = alloc->getAllocType()->str();
		else if(node->hasFlag(NodeFlag::LoopHeader))
			payload = "loop";
		else if(node->hasFlag(NodeFlag::Volatile))
			payload = "volatile";
		else if(node->hasFlag(NodeFlag::Nsw))
			payload = "nsw";
		if(!payload.empty())
			*os << Green << "  " << payload << Reset;

		emitOperands(node);
	}

	void TextEmitterPass::emitFunction(const Function& fn) {
		*os << "func " << fn.getName() << "(";
		for(U32 i = 0; i < fn.getParamCount(); ++i) {
			if(i)
				*os << ", ";
			fn.getParamType(i)->print(*os);
			if(i < kMaxRestrictParams && (fn.getAttrs().restrictParams >> i & 1))
				*os << " restrict";
		}
		*os << ") -> ";
		if(fn.returnsValue())
			fn.getReturnType()->print(*os);
		else
			*os << "void";
		if(fn.getAttrs().noInline)
			*os << " noinline";
		*os << " {\n";

		for(const Node* node : fn) {
			emitNode(node);
			*os << "\n";
		}

		*os << "}\n";
	}

	TextEmitterPass::TextEmitterPass(std::ostream& os)
	: os(&os) {}

	B32 TextEmitterPass::run(Module& module, const TargetInfo&) {
		B32 any = false;
		for(const Global* g : module.globals()) {
			*os << (g->isConstant() ? "const " : "var ") << g->getName() << " : ";
			g->getType()->print(*os);
			*os << " = " << quoteBytes(g->getInit()) << "\n";
			any = true;
		}

		for(const Function* fn : module) {
			if(any)
				*os << "\n";
			any = true;
			emitFunction(*fn);
		}
		return false;
	}
} // namespace rat
