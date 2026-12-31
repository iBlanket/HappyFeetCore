#ifndef _HF_MEMORY_RAW_BUFFER_VIEW_H
#define _HF_MEMORY_RAW_BUFFER_VIEW_H

#include "HF/IntegralTypes.h"
#include "HF/Concepts/BufferConcept.h"

namespace _HF {

	//
	// CBuff
	//  <_ItemType> - Unit used to represent contained data.
	// 
	// A region of memory represented by a unit pointer and unit count.
	// 
	template<class _ItemType>
	class CBuff {
	public:

		//
		//
		//
		MAKE_BUFFERABLE(_ItemType, &m_Items[0], m_NumberOfItems, constexpr);

		//
		// CBuff::BufferType
		//
		using BufferType = CBuff<ItemType>;

		//
		// CBuff::CBuff
		//
		constexpr CBuff() noexcept = default;

		//
		// CBuff::CBuff
		//
		constexpr CBuff(ItemTypePtr Items, USize NumberOfItems) noexcept {
			if (!HF_IS_CONSTEVAL()) { // at run time, check for overflows
				// check ItemsBack(&Items[NumberOfItems]) overflow & ensure NumberOfItems is valid index relative to Items 
				if (&Items[NumberOfItems] <= &Items[0]) {
					return;
				}
			}
			else {
				if (!Items || !NumberOfItems) {
					return;
				}
			}

			this->m_Items = Items;
			this->m_NumberOfItems = NumberOfItems;
		}

		//
		// CBuff::CBuff
		//  Does not create copy of memory represented by buffer, literally copies pointer and length
		//
		constexpr CBuff(const BufferType& CopyFrom) noexcept : BufferType(CopyFrom.GetData(), CopyFrom.GetLength()) {
		}

		//
		// CBuff::CBuff
		//  Create buffer from simple buffer type with same item type
		// 
		//  Does not create copy of memory represented by buffer, literally copies pointer and length
		//
		template<hf::SimpleBufferType _OtherBufferType>
		constexpr CBuff(const _OtherBufferType& CopyFrom) requires(cpp::IsSameType<typename _OtherBufferType::ItemType, ItemType>) : BufferType(CopyFrom.GetData(), CopyFrom.GetLength()) {
		}

		//
		// CBuff::SubsectToEnd
		//
		constexpr const BufferType SubsectToEnd(USize SubsectionStart) const noexcept {
			// Note: CBuff::Subsect will fail if SubsectionStart is not in bounds. eg. this is safe
			return this->Subsect(
				SubsectionStart,
				this->m_NumberOfItems - SubsectionStart
			);
		}

		//
		// CBuff::SubsectToEnd
		//
		constexpr BufferType SubsectToEnd(USize SubsectionStart) noexcept {
			// Note: CBuff::Subsect will fail if SubsectionStart is not in bounds. eg. this is safe
			return this->Subsect(
				SubsectionStart,
				this->m_NumberOfItems - SubsectionStart
			);
		}

		//
		// CBuff::_SubsectAs
		//  <_SubsectionItemType> - 
		// 
		//  Introduces the ability to reinterpret data contained in this buffer as a buffer with a different item type.
		// 
		template<class _SubsectionItemType>
		inline const CBuff<_SubsectionItemType> _SubsectAs(USize SubsectionStart, USize SubsectionItemCount = 1) const noexcept {
			// get start of new subsection
			_SubsectionItemType* NewItems = (_SubsectionItemType*)this->GetAt(SubsectionStart);
			if (!NewItems) {
				return CBuff<_SubsectionItemType>(nullptr, 0);
			}

			// get size from the start of the new subsection & ensure its big enough for the number of desired items
			UPtr SizeAtSubsectStart = UPtr(this->GetDataEnd()) - UPtr(NewItems);
			UPtr NeededSize = SubsectionItemCount * sizeof(_SubsectionItemType); // if this overflows it will be caught in CBuff constructor
			if (NeededSize > SizeAtSubsectStart) {
				return CBuff<_SubsectionItemType>(nullptr, 0);
			}

			// 
			return CBuff<_SubsectionItemType>(
				NewItems,
				SubsectionItemCount
			);
		}

		//
		// CBuff::Subsect
		//  Create a raw buffer from data contained inside and existing raw buffer
		//
		constexpr BufferType Subsect(USize SubsectionStart, USize SubsectionItemCount = 1) noexcept {
			const ItemTypePtr NewItems = this->GetAt(SubsectionStart);
			if (!NewItems) {
				return BufferType(nullptr, 0);
			}

			if (SubsectionStart + SubsectionItemCount > this->m_NumberOfItems) {
				return BufferType(nullptr, 0);
			}

			return BufferType(
				NewItems,
				SubsectionItemCount
			);
		}

		//
		// CBuff::Subsect
		//  Create a raw buffer from data contained inside and existing raw buffer
		//
		constexpr const BufferType Subsect(USize SubsectionStart, USize SubsectionItemCount = 1) const noexcept {
			const ItemTypePtr NewItems = this->GetAt(SubsectionStart);
			if (!NewItems) {
				return BufferType(nullptr, 0);
			}

			if (SubsectionStart + SubsectionItemCount > this->m_NumberOfItems) {
				return BufferType(nullptr, 0);
			}

			return BufferType(
				NewItems,
				SubsectionItemCount
			);
		}

		//
		// CBuff::SizeInBytes
		//  Get number of items
		//
		constexpr USize GetSizeInBytes() const noexcept {
			if (!this->m_Items) {
				return 0;
			}

			USize Result = this->m_NumberOfItems * sizeof(ItemType);
			if (Result <= this->m_NumberOfItems) {
				return 0;
			}

			return Result;
		}

	protected:
		ItemTypePtr m_Items{ nullptr };
		USize m_NumberOfItems{ 0 };
	};

	//
	// ByteBuffer
	//
	using ByteBuff = CBuff<UByte>;

	//
	// ConstByteBuffer
	//
	using ByteBuffC = CBuff<const UByte>;

	//
	// StrBuffA
	//
	using StrBuffA = CBuff<RChar>;

	//
	// StrBuffCA
	//
	using StrBuffCA = CBuff<const RChar>;

	//
	// StrBuffW
	//
	using StrBuffW = CBuff<RWChar>;

	//
	// StrBuffCW
	//
	using StrBuffCW = CBuff<const RWChar>;


	//
	//
	//
	template<SimpleBufferType _BufferType>
	constexpr inline bool IsBufferValid(const _BufferType& Buffer, bool RequireOneLength = false) noexcept {
		if (!Buffer.GetData()) {
			return false;
		}

		if (RequireOneLength && !Buffer.GetLength()) {
			return false;
		}

		return true;
	}

} // namespace _HF

#endif
