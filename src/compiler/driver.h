#ifndef RAT_CC_DRIVER_H
#define RAT_CC_DRIVER_H

#include "core.h"
#include "linker.h"

namespace rat::cc {
	namespace detail {
		String escapeDepPath(const String& path);
		I32 createExecMemfd();
	} // namespace detail

	struct DepFileOptions {
		B32 enabled = false;
		B32 skipBuiltinHeaders = false; // -MMD
		B32 phonyHeaders = false;				// -MP
		String path;										// -MF
		String target;									// -MT
	};

	B32 isSourceInput(const String& path);
	String objectNameOf(const String& source);
	B32 writeDepFile(const DepFileOptions& deps,
									 const String& object,
									 const String& source,
									 const List<String>& headers,
									 String& err);
	B32 makeTempObject(String& path, String& err);
	void removeTempObjects();
	// keeps devices like /dev/null
	void removeFailedOutput(const String& path);
	// returns only on failure
	void linkAndRun(LinkOptions& link, const List<String>& programArgs, String& err);
} // namespace rat::cc

#endif
