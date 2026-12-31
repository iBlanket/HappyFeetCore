#ifndef _HF_BASE_CHARACTER_H
#define _HF_BASE_CHARACTER_H

#include "HF/IntegralTypes.h"

namespace _HF {

	//
	// CAscii
	//
	template<class _ItemType, _ItemType _NullTerminator = _ItemType(0)>
	class CAscii {
	public:

		//
		//
		//
		using ItemType = _ItemType;

		//
		//
		//
		constexpr static ItemType NullTerminator = _NullTerminator;

		//
		// 
		//
		constexpr static inline bool IsTerminator(const ItemType& Value) noexcept {
			if (Value == NullTerminator) {
				return true;
			}
			return false;
		}

		//
		// CAscii::IsExtended
		//  Is character extended ( extended ascii )
		// 
		// NOTE:
		//  Treated as invalid character by most of our code.
		//
		constexpr static inline bool IsExtended(const ItemType& Value) noexcept {
			if (Value > ItemType(127)) {
				return true;
			}
			return false;
		}

		//
		// 
		//
		constexpr static inline bool IsBlank(const ItemType& Value) noexcept {
			if (Value <= ItemType(32)) {
				return true;
			}
			return false;
		}
	};


}

#endif