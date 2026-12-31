#ifndef _HF_MEMORY_ARRAY_H
#define _HF_MEMORY_ARRAY_H

#include "HF/IntegralTypes.h"
#include "HF/Cpp/Traits/SemanticIndicators.h"
#include "HF/Memory/BaseBuffer.h"

namespace _HF {
	
	//
	// CArr
	//  <_ItemType> - Type of element in array.
	//  <_NumberOfItems> - Number of elements in array.
	// 
	// Wrapper for primitive array types that provides extra functionality
	//
	template<class _ItemType, USize _NumberOfItems>
	class CArr {
	public:
		
		//
		//
		//
		MAKE_BUFFERABLE(_ItemType, &m_Items[0], _NumberOfItems, constexpr);

		//
		// InternalItemType
		//
		using InternalItemType = cpp::RemoveConst<_ItemType>;

		//
		// CArr::CArr
		//
		consteval CArr() noexcept = default;

		//
		// CArr::CArr
		//
		template<SimpleBufferType _BufferType>
		constexpr CArr(const _BufferType& From) noexcept {
			for (USize i = 0; ; ++i) {
				ItemTypePtr Current = From.GetAt(i);
				if (!Current) {
					break;
				}
				m_Items[i] = *Current;
			}
		}

		//
		// CArr::CArr
		//
		template<class... _Items>
		constexpr CArr(_Items&&... Items) noexcept requires(sizeof...(_Items) == _NumberOfItems)
		{
			USize i = 0;
			((m_Items[i++] = (InternalItemType&&)Items), ...);
		}

		//
		// CArr::CArr
		//
		constexpr CArr(const ItemType(&Items)[_NumberOfItems]) {
			for (USize i = 0; i < _NumberOfItems; ++i) {
				m_Items[i] = Items[i];
			}
		}

		//
		InternalItemType m_Items[_NumberOfItems]{};
	};

	//
	// CArr
	//  Arguments passed to comply with ItemType and NumberOfItem parameters of CArr. 
	//
	template<class _FirstItem, class... _Rest>
	CArr(_FirstItem&&, _Rest&&...) -> CArr<_FirstItem, sizeof...(_Rest) + 1>;

} // namespace _HF

#endif