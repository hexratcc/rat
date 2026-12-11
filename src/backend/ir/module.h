#ifndef RAT_IR_MODULE_H
#define RAT_IR_MODULE_H

#include "core.h"
#include "ir/debug_info.h"
#include "ir/function.h"
#include "ir/type.h"

namespace rat {
	// a relocation inside a global's initializer
	struct Reloc {
		U32 offset = 0;
		String symbol;
		I64 addend = 0;
	};

	// module-level data symbol
	struct Global {
		Global(String name, Type* type, B32 isConst, List<U8> init, List<Reloc> relocs = {});

		const String& getName() const { return name; }
		Type* getType() const { return type; }
		B32 isConstant() const { return isConst; }
		const List<U8>& getInit() const { return init; }
		const List<Reloc>& getRelocs() const { return relocs; }

		using Linkage = rat::Linkage;
		void setLinkage(Linkage l) { linkage = l; }
		B32 isInternal() const { return linkage == Linkage::Internal; }

		const String& getAliasTarget() const { return aliasOf; }
		B32 isAlias() const { return !aliasOf.empty(); }
		void setAliasTarget(String target) { aliasOf = std::move(target); }

		U32 getAlign() const { return align; }
		void setAlign(U32 v) { align = v; }
	private:
		String name;
		Type* type;
		B32 isConst;
		List<U8> init;
		List<Reloc> relocs;
		Linkage linkage = Linkage::External;
		String aliasOf;
		U32 align = 0;
	};

	struct Module : TypeContext {
		Function* createFunction(const String& name, const List<Type*>& params, Type* ret);
		Function* getFunction(const String& name) const;
		void removeFunction(Function* fn);

		Global* createGlobal(
				const String& name, Type* type, B32 isConst, List<U8> init, List<Reloc> relocs = {});
		Global* createAlias(const String& name, const String& target, Type* type);
		Global* getGlobal(const String& name) const;

		const List<Global*>& globals() const { return globs; }

		DebugInfo* getDebugInfo() const { return debug.get(); }
		void setDebugInfo(UniquePtr<DebugInfo> d) { debug = std::move(d); }

		List<Function*>::const_iterator begin() const { return funcs.begin(); }
		List<Function*>::const_iterator end() const { return funcs.end(); }
	private:
		List<Function*> funcs;
		List<Global*> globs;
		UniquePtr<DebugInfo> debug;

		Map<String, Global*> globIndex;
	};
} // namespace rat

#endif
