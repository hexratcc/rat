#pragma once

#include "core.h"

#include <string_view>

namespace rat {
	namespace le {
		// little-endian value of the len bytes at p
		inline U64 rd(const U8* p, U32 len) {
			U64 v = 0;
			std::memcpy(&v, p, len);
			return v;
		}
		inline U16 rd16(const U8* p) { return (U16)(p[0] | (p[1] << 8)); }
		inline U32 rd32(const U8* p) { return (U32)rd(p, 4); }
		inline U64 rd64(const U8* p) { return (U64)rd32(p) | ((U64)rd32(p + 4) << 32); }

		// store the low len bytes of v
		inline void wr(U8* p, U64 v, U32 len) {
			static_assert(__BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__);
			std::memcpy(p, &v, len);
		}

		template <typename Record> void putRecord(List<U8>& b, const Record& record) {
			U64 at = b.size();
			b.resize(at + sizeof(Record));
			std::memcpy(&b[at], &record, sizeof(Record));
		}
		inline void put8(List<U8>& b, U8 v) { b.push_back(v); }
		inline void put16(List<U8>& b, U16 v) {
			const U8 tmp[2] = {(U8)v, (U8)(v >> 8)};
			b.insert(b.end(), tmp, tmp + 2);
		}
		inline void put32(List<U8>& b, U32 v) { putRecord(b, v); }
		inline void put64(List<U8>& b, U64 v) { putRecord(b, v); }

		inline void padTo(List<U8>& b, U64 to) {
			if(b.size() < to) b.resize(to);
		}

		inline void patch32(List<U8>& b, U32 at, U32 v) { wr(&b[at], v, 4); }

		inline void uleb(List<U8>& b, U64 v) {
			do {
				U8 byte = v & 0x7f;
				v >>= 7;
				if(v) byte |= 0x80; // more bytes follow
				b.push_back(byte);
			} while(v);
		}

		inline void sleb(List<U8>& b, I64 v) {
			for(;;) {
				U8 byte = v & 0x7f;
				v >>= 7;
				B32 signBit = (byte & 0x40) != 0;
				B32 done = (v == 0 && !signBit) || (v == -1 && signBit);
				if(!done) byte |= 0x80; // more bytes follow
				b.push_back(byte);
				if(done) return;
			}
		}

		inline U32 putString(List<U8>& b, std::string_view text) {
			U32 offset = (U32)b.size();
			b.insert(b.end(), text.begin(), text.end());
			b.push_back(0);
			return offset;
		}
	} // namespace le
} // namespace rat
