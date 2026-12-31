#ifndef _HF_MEMORY_LITERAL_DATA_H
#define _HF_MEMORY_LITERAL_DATA_H

#include "HF/IntegralTypes.h"
#include "HF/Memory/BaseArray.h"

namespace _HF {

	//
	// CStrL
	// 
	//  compile-time only wrapper aroung CArr allowing for 'template<CStrL>'
	//
	template<cpp::CharacterPrimitiveType _ItemType, USize _Length>
	class CStrL : public CArr<_ItemType, _Length> {
	public:

		//
		// BaseArrayType
		//
		using BaseArrayType = CArr<_ItemType, _Length>;

		//
		// CStrL::CStrL
		//
		constexpr CStrL() noexcept : BaseArrayType() {
		}

		//
		// CStrL::CStrL
		//
		constexpr CStrL(const _ItemType(&Data)[_Length]) noexcept : BaseArrayType(Data) {
		}

		//
		// CStrL::CStrL
		//
		constexpr CStrL(const BaseArrayType& Arr) noexcept : BaseArrayType(Arr) {
		}

		//
		// CStrL::StringLength
		//
		constexpr USize StringLength() const noexcept {
			return BaseArrayType::GetLength() - USize(BaseArrayType::GetLength() != 0);
		}

	};

	//
	// CStrL
	//
	template<typename _ItemType, size_t _Length>
	CStrL(const _ItemType(&)[_Length]) -> CStrL<_ItemType, _Length>;


} // namespace _HF

#endif