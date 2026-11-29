#include "pass/emit/graph_emitter.h"

#include "ir/function.h"
#include "ir/module.h"
#include "ir/node.h"

#include <algorithm>
#include <numeric>
#include <ostream>

namespace rat {
	namespace detail {
		void writeId(std::ostream& os, U32 fnIndex, const Node* n) {
			os << "f" << fnIndex << "_v" << n->getId();
		}

		void writeHtml(std::ostream& os, const String& s) {
			for(C8 ch : s) {
				if(ch == '&')
					os << "&amp;";
				else if(ch == '<')
					os << "&lt;";
				else if(ch == '>')
					os << "&gt;";
				else
					os << ch;
			}
		}

		// inputs after ctrl and mem
		String memOperandName(const Node* n, U32 k) {
			switch(n->getOpcode()) {
			case Opcode::Load:
				return "addr";
			case Opcode::Store:
				return k == 0 ? "addr" : "val";
			case Opcode::Call:
				if(cast<CallNode>(n)->isIndirect())
					return k == 0 ? "tgt" : std::to_string(k - 1);
				return std::to_string(k);
			case Opcode::StackAlloc:
				return "size";
			case Opcode::StackRestore:
				return "saved";
			default:
				return std::to_string(k);
			}
		}

		String portName(const Node* n, U32 i) {
			switch(n->getOpcode()) {
			case Opcode::If:
				return i == 0 ? "ctrl" : "cond";
			case Opcode::Switch:
				return i == 0 ? "ctrl" : "sel";
			case Opcode::Load:
			case Opcode::Store:
			case Opcode::Return:
			case Opcode::Asm:
			case Opcode::Call:
			case Opcode::StackAlloc:
			case Opcode::StackSave:
			case Opcode::StackRestore:
				if(i < 2)
					return i == 0 ? "ctrl" : "mem";
				return memOperandName(n, i - 2);
			case Opcode::Phi:
				return i == 0 ? "region" : std::to_string(i - 1);
			case Opcode::Proj:
				return "src";
			case Opcode::Stop:
				return "ret";
			case Opcode::Splat:
				return "val";
			case Opcode::Extract:
				return "vec";
			default:
				return std::to_string(i);
			}
		}

		void writeTitle(std::ostream& os, const Node* n) {
			os << "v" << n->getId() << " " << n->getMnemonic();
			switch(n->getOpcode()) {
			case Opcode::Constant:
				os << " " << cast<ConstantNode>(n)->getValue();
				break;
			case Opcode::Proj: {
				const auto* p = cast<ProjNode>(n);
				os << " #" << p->getIndex();
				if(*p->getLabel()) {
					os << " ";
					writeHtml(os, p->getLabel());
				}
				break;
			}
			case Opcode::Call:
				os << " ";
				writeHtml(os, cast<CallNode>(n)->getCallee());
				break;
			case Opcode::Asm:
				os << " ";
				writeHtml(os, cast<AsmNode>(n)->getText());
				break;
			case Opcode::Region:
				if(cast<RegionNode>(n)->isLoopHeader())
					os << " (loop)";
				break;
			default:
				break;
			}
		}

		U32 outCount(const Node* n) {
			const Type* t = n->getType();
			return t->isTuple() ? t->getTupleElementCount() : 1;
		}

		// which output element an edge leaves from
		U32 outElem(const Node* from, const Node* to) {
			if(from->getType()->isTuple() && to->getOpcode() == Opcode::Proj)
				return cast<ProjNode>(to)->getIndex();
			return 0;
		}

		// a labeled proj names the tuple element it extracts
		String outName(const Node* n, U32 e) {
			const Type* t = n->getType();
			if(!t->isTuple())
				return t->str();
			for(const Node* u : n->getUsers())
				if(u->getOpcode() == Opcode::Proj) {
					const auto* p = cast<ProjNode>(u);
					if(p->getIndex() == e && *p->getLabel())
						return p->getLabel();
				}
			return t->getTupleElement(e)->str();
		}

		void writeCell(std::ostream& os, C8 side, U32 port, U32 span, const String& text) {
			os << "<td port=\"" << side << port;
			os << "\" colspan=\"" << span << "\" valign=\"bottom\">&#160;";
			writeHtml(os, text);
			os << "&#160;</td>";
		}

		// one output cell per tuple element, its uses share the edge leaving it
		void writeNode(std::ostream& os, U32 fnIndex, const Node* n) {
			U32 in = n->getInputCount();
			U32 out = outCount(n);
			U32 cols = std::lcm(in ? in : 1, out);

			os << "    ";
			writeId(os, fnIndex, n);
			os << " [label=<<table border=\"0\" cellborder=\"1\" cellspacing=\"0\" cellpadding=\"3\">";
			if(in) {
				os << "<tr>";
				for(U32 i = 0; i < in; ++i)
					writeCell(os, 'i', i, cols / in, portName(n, i));
				os << "</tr>";
			}
			os << "<tr><td colspan=\"" << cols << "\">&#160;";
			writeTitle(os, n);
			os << "&#160;</td></tr><tr>";
			for(U32 e = 0; e < out; ++e)
				writeCell(os, 'o', e, cols / out, outName(n, e));
			os << "</tr></table>>];\n";
		}

		// a proj edge carries whatever the proj extracts, not the tuple
		const Type* carriedType(const Node* from, const Node* to) {
			const Type* t = from->getType();
			if(t->isTuple() && to->getOpcode() == Opcode::Proj)
				t = to->getType();
			return t;
		}

		const C8* edgeColor(const Type* t) {
			if(t->isControl())
				return "#cc0000";
			if(t->isMemory())
				return "#0000ff";
			return "#000000";
		}

		const C8* edgeStyle(const Type* t) {
			if(t->isControl())
				return "color=\"#cc0000\", weight=4"; // control spine
			if(t->isMemory())
				return "color=\"#0000ff\""; // memory thread
			return "color=\"#000000\"";		// data
		}

		// longest input path, a node already on the walk counts as 0 so loops end
		U32 depthOf(const Node* n, Map<const Node*, U32>& depth, Set<const Node*>& walking) {
			if(auto it = depth.find(n); it != depth.end())
				return it->second;
			if(!walking.insert(n).second)
				return 0;
			U32 d = 0;
			for(U32 i = 0, e = n->getInputCount(); i < e; ++i)
				if(const Node* in = n->getInput(i))
					d = std::max(d, depthOf(in, depth, walking) + 1);
			walking.erase(n);
			depth[n] = d;
			return d;
		}

		void writeSplit(std::ostream& os, U32 fnIndex, const Node* n, U32 elem, U32 level) {
			writeId(os, fnIndex, n);
			os << "_o" << elem << "_d" << level;
		}

		void writeUse(std::ostream& os, U32 fnIndex, const Use& use, const C8* style) {
			writeId(os, fnIndex, use.user);
			os << ":i" << use.input << ":n [" << style << "];\n";
		}

		// one edge leaves the cell, it splits at a point just above each depth of its users
		void writeValue(std::ostream& os, U32 fnIndex, const Node* n, U32 elem, List<Use>& uses) {
			const Type* type = carriedType(n, uses.front().user);
			const C8* style = edgeStyle(type);
			os << "    ";
			writeId(os, fnIndex, n);
			os << ":o" << elem << ":s -> ";
			if(uses.size() == 1) {
				writeUse(os, fnIndex, uses.front(), style);
				return;
			}
			std::stable_sort(uses.begin(), uses.end());
			for(U32 k = 0; k < uses.size(); ++k) {
				U32 level = uses[k].depth;
				// a lone last user needs no split, the trunk ends in it
				if(k + 1 == uses.size() && k != 0 && level != uses[k - 1].depth) {
					os << "    ";
					writeSplit(os, fnIndex, n, elem, uses[k - 1].depth);
					os << " -> ";
					writeUse(os, fnIndex, uses[k], style);
					return;
				}
				if(k == 0 || level != uses[k - 1].depth) {
					if(k != 0) {
						os << "    ";
						writeSplit(os, fnIndex, n, elem, uses[k - 1].depth);
						os << " -> ";
					}
					writeSplit(os, fnIndex, n, elem, level);
					os << " [" << style << ", arrowhead=none];\n    ";
					writeSplit(os, fnIndex, n, elem, level);
					os << " [shape=point, width=0.05, color=\"" << edgeColor(type) << "\"];\n";
				}
				os << "    ";
				writeSplit(os, fnIndex, n, elem, level);
				os << " -> ";
				writeUse(os, fnIndex, uses[k], style);
			}
		}

		void emitFunction(std::ostream& os, U32 index, const Function& fn) {
			Map<const Node*, List<List<Use>>> uses;
			Map<const Node*, U32> depth;
			Set<const Node*> walking;
			for(const Node* n : fn) {
				uses[n].resize(outCount(n));
				depthOf(n, depth, walking);
			}
			for(const Node* n : fn)
				for(U32 i = 0, e = n->getInputCount(); i < e; ++i)
					if(const Node* in = n->getInput(i))
						uses[in][outElem(in, n)].push_back({n, i, depth.at(n)});

			os << "  subgraph cluster_" << index << " {\n    penwidth=0;\n";
			for(const Node* n : fn)
				writeNode(os, index, n);
			os << "\n";
			for(const Node* n : fn)
				for(U32 e = 0; e < outCount(n); ++e)
					if(!uses[n][e].empty())
						writeValue(os, index, n, e, uses[n][e]);
			os << "  }\n";
		}
	} // namespace detail

	GraphEmitterPass::GraphEmitterPass(std::ostream& os)
	: os(&os) {}

	B32 GraphEmitterPass::run(Module& module, const TargetInfo&) {
		*os << "digraph rat {\n"
					 "  rankdir=TB;\n"
					 "  graph [fontsize=11, labeljust=l];\n"
					 "  node [shape=plain, fontsize=10];\n"
					 "  edge [fontsize=9, arrowsize=0.8];\n\n";
		U32 index = 0;
		for(const Function* fn : module)
			detail::emitFunction(*os, index++, *fn);
		*os << "}\n";
		return false;
	}
} // namespace rat
