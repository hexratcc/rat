// lowers DebugInfo plus what the x86-64 encoder recorded per function to DWARF 5 and .eh_frame
#pragma once

#include "core.h"

#include "ir/debug_info.h"
#include "target/object_file.h"

namespace rat {
	struct Function;
	struct Module;

	// a call frame rule change at a code offset, regs are dwarf numbers
	struct CfiOp {
		enum class Kind : U8 {
			DefCfa, // cfa = reg + value
			Offset	// reg saved at cfa + value
		};
		U32 at;
		Kind kind;
		U32 reg;
		I32 value;
	};

	struct LineRow {
		U32 at;
		SrcLoc loc;
	};

	struct PcRange {
		U32 start;
		U32 end;
	};

	// where a variable lives over a pc range
	struct VarLoc {
		enum class Kind : U8 {
			None,
			Reg,	 // in register reg
			Frame, // at the cfa + value
			Const	 // is value
		};
		Kind kind = Kind::None;
		U32 reg = 0;
		I64 value = 0;

		B32 operator==(const VarLoc& o) const;
	};

	struct VarRange {
		U32 start;
		U32 end;
		VarLoc loc; // reg is a dwarf number
	};

	constexpr I32 kNoFrameSlot = INT32_MIN;

	struct EncodedFunc {
		const Function* fn;
		U32 textOff;
		U32 size;
		List<CfiOp> cfi;
		List<LineRow> lines;
		List<List<PcRange>> scopes; // per DebugBody scope, 0 unused
		List<I32> varFrameOff;			// per DebugBody var, its frame slot from the cfa or kNoFrameSlot
		List<List<VarRange>> varRanges; // per DebugBody var without a frame slot
	};

	// .eh_frame always, the .debug_* sections when the module carries debug info
	// These sections must be empty in obj, because offsets count from the section start
	void writeDwarf(const Module& mod, const List<EncodedFunc>& funcs, ObjectFile& obj);

	namespace detail {
		U8 baseEncoding(DebugType::Kind kind);
		U32 typeTag(DebugType::Kind kind);
		B32 hasByteSize(U32 tag);
		U32 varTag(const DebugVar& v);
		void locExpr(List<U8>& out, const VarLoc& loc, B32 indirect);
		void offsetPair(List<U8>& out, U32 textOff, U32 start, U32 end);

		struct ScopeTree {
			const EncodedFunc& func;
			const DebugBody& body;
			List<List<U32>> kids; // scope -> child scopes
			List<List<U32>> vars; // scope -> var insts
			List<U8> inInlined;		// scope -> it is part of an inlined call
		};

		struct DieWriter {
			DieWriter(const Module& m, ObjectFile& o)
			: mod(m),
				obj(o) {}

			const Module& mod;
			ObjectFile& obj;
			List<U8>& info = obj.bytesOf(ObjectFile::DebugInfo);
			List<U8>& abbrev = obj.bytesOf(ObjectFile::DebugAbbrev);
			List<U8>& rnglists = obj.bytesOf(ObjectFile::DebugRnglists);
			List<U8>& loclists = obj.bytesOf(ObjectFile::DebugLoclists);
			Map<String, U32> abbrevCode;			 // encoded declaration -> code
			Map<const void*, U32> dieOff;			 // type, func or var -> its die, 0 = queued
			List<Pair<U32, const void*>> refs; // ref4 slots in info to patch
			List<const DebugType*> pendingTypes;
			List<const DebugFunc*> pendingFuncs; // abstract instances of inlined funcs
			// Tag, children flag, attr and form pairs of the open die. Empty when no die is open
			String decl;
			U32 dieAt = 0;

			void openDie();
			void attr(U32 name, U32 form);
			void string(U32 name, const String& s);
			void udata(U32 name, U64 v);
			void reloc(U32 name, U32 form, U32 symIndex, I64 addend);
			void ref(U32 name, const void* target);
			void type(U32 name, const DebugType* t);
			void declLoc(SrcLoc loc);
			void callLoc(SrcLoc loc);
			void describeVar(const DebugVar& v);
			void describeFunc(const DebugFunc& f);
			U32 emit(U32 tag, B32 children = false);
			void pcRanges(const List<PcRange>& r, U32 textOff);
			void typeDie(const DebugType* t);
			void typeChildren(const DebugType& t);
			void endChildren(B32 variadic);
			B32 hasStorage(const DebugVar& v);
			void globalDie(const DebugVar& v);
			void instDie(const ScopeTree& tree, U32 inst);
			void scopeDie(const ScopeTree& tree, U32 scope);
			void scopeChildren(const ScopeTree& tree, U32 scope);
			B32 hasDies(const ScopeTree& tree, U32 scope);
			ScopeTree indexScopes(const EncodedFunc& func);
			void funcDie(const EncodedFunc& func);
			void abstractDie(const DebugFunc* f);
			void unit(const List<EncodedFunc>& funcs);
		};

		void unitHeader(List<U8>& out);
		void writeLineSequence(List<U8>& out, const EncodedFunc& func, ObjectFile& obj);
		void writeLineTable(const DebugInfo& di, const List<EncodedFunc>& funcs, ObjectFile& obj);
		void cfiOp(List<U8>& out, const CfiOp& op);
		void closeRecord(List<U8>& out, U32 start);
		void advanceCfa(List<U8>& out, U32 delta);
		void writeFde(List<U8>& out, const EncodedFunc& func, ObjectFile& obj);
		void writeEhFrame(const List<EncodedFunc>& funcs, ObjectFile& obj);
	} // namespace detail
} // namespace rat
