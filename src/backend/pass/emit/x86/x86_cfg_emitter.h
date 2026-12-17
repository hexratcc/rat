// Graphviz DOT dump of the machine block CFG

#pragma once

#include "core.h"
#include "pass/pass.h"

#include <iosfwd>

namespace rat {
	struct X86CfgEmitterPass : MachinePass {
		explicit X86CfgEmitterPass(std::ostream& os);

		B32 run(Module& module, const Function& fn, MachineFunc& mf, const TargetInfo& target) override;
		void finish(Module& module, const TargetInfo& target) override;
	private:
		std::ostream* os;
		U32 fnIndex = 0;
	};
} // namespace rat
