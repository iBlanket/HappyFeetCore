#ifndef _HF_MEMORY_BASE_VECTOR_H
#define _HF_MEMORY_BASE_VECTOR_H

#include "HF/Memory/BaseResizable.h"

namespace _HF {

	//
	// CBaseVector
	//   <_AllocatorType> - Allocator type used.
	// 
	//  Implements a resizable list of items that grows exponentially when a reallocation / growth occurs.
	//
	template<ComplexAllocatorType _AllocatorType>
	class CBaseVector {
	public:

		//
		// MAKE_BUFFERABLE
		//
		MAKE_BUFFERABLE(typename _AllocatorType::ItemType, m_Buffer.GetData(), m_Occupied, constexpr);

		//
		// AllocatorType
		//
		using AllocatorType = _AllocatorType;


		//
		// BufferType
		//
		using BufferType = CBuff<ItemType>;

		//
		// BaseVectorType
		//
		using BaseVectorType = CBaseVector<AllocatorType>;

		//
		//
		//
		constexpr static inline USize GrowthFactor = 2;
		
		//
		// CBaseVector::CBaseVector
		//
		constexpr CBaseVector() noexcept = default;

		//
		// CBaseVector::CBaseVector
		//
		constexpr CBaseVector(const BaseVectorType& CopyFrom) : CBaseVector(BufferType(CopyFrom)) {
		}

		//
		// CBaseVector::CBaseVector
		//
		constexpr CBaseVector(BaseVectorType&& MoveFrom) noexcept : m_Buffer(cpp::IndicMove(MoveFrom.m_Buffer)), m_Occupied(MoveFrom.m_Occupied) {
			MoveFrom.m_Occupied = 0;
		}

		//
		// CBaseVector::CBaseVector
		//
		template<SimpleBufferType _OtherType>
		constexpr CBaseVector(const _OtherType& CopyFromBuffer) requires(
			cpp::IsTypeCopyAssignableEx<ItemType, typename _OtherType::ItemType> ||
			cpp::IsTypeCopyConstructibleEx<ItemType, typename _OtherType::ItemType>
			)
		{
			USize Len = CopyFromBuffer.GetLength();
			Reserve(Len);

			for (USize i = 0; i < Len; ++i) {
				if (HF_IS_CONSTEVAL() || !cpp::IsTypeCopyConstructibleEx<ItemType, typename _OtherType::ItemType>) {
					m_Buffer.GetData()[i] = CopyFromBuffer.GetData()[i];
				}
				else {
					new(&m_Buffer.GetData()[i]) ItemType(CopyFromBuffer.GetData()[i]);
				}
			}
			m_Occupied = Len;
		}

		//
		// CBaseVector::~CBaseVector
		//
		constexpr ~CBaseVector() {
			while (PopBack()) {
			}
		}

		//
		// CBaseVector::AppendItem
		//  Copy new item to back of vector
		//
		constexpr ItemTypePtr PushBack(const ItemType& Item) requires(cpp::IsTypeCopyAssignable<ItemType> || cpp::IsTypeCopyConstructible<ItemType>) {
			ItemTypePtr NewItem;
			if (m_Occupied < m_Buffer.GetLength()) {
				NewItem = &m_Buffer.GetData()[m_Occupied++];
			}
			else {
				NewItem = Occupy();
				if (!NewItem) {
					return nullptr;
				}
			}

			if (HF_IS_CONSTEVAL() || !cpp::IsTypeCopyConstructible<ItemType>) {
				*NewItem = Item;
			}
			else {
				new(NewItem) ItemType(Item);
			}

			return NewItem;
		}

		//
		// CBaseVector::AppendItem
		//  Move new item to back of vector
		//
		constexpr ItemTypePtr PushBack(ItemType&& Item) requires(cpp::IsTypeMoveAssignable<ItemType> || cpp::IsTypeMoveConstructible<ItemType>) {
			ItemTypePtr NewItem;
			if (m_Occupied < m_Buffer.GetLength()) {
				NewItem = &m_Buffer.GetData()[m_Occupied++];
			}
			else {
				NewItem = Occupy();
				if (!NewItem) {
					return nullptr;
				}
			}

			if (HF_IS_CONSTEVAL() || !cpp::IsTypeMoveConstructible<ItemType>) {
				*NewItem = cpp::IndicMove(Item);
			}
			else {
				new(NewItem) ItemType((ItemType&&)Item);
			}

			return NewItem;
		}

		//
		// CBaseVector::PushBufferCopy
		//  Add space for and copy items from simple buffer instance to back of vector
		// 
		// NOTE:
		//  Do NOT use two overlapping buffers.
		// 
		// IMPORTANT:
		//  if 'Buffer' data copied from is inside of current vector's buffer then reallocation can cause pointer corruption here
		// 
		template<SimpleBufferType _OtherType>
		constexpr BufferType PushBack(const _OtherType& CopyFromBuffer) requires(cpp::IsTypeAssignable<ItemType, const cpp::AddLValueReference<typename _OtherType::ItemType>> || cpp::IsTypeConstructible<ItemType, const cpp::AddLValueReference<typename _OtherType::ItemType>>) {
			// ensure no overlap ( if this happens at compile time, any related errors/issues will be errors )
			if (!HF_IS_CONSTEVAL()) {
				if ((m_Occupied + CopyFromBuffer.GetLength()) > m_Buffer.GetLength()) { // will we need to reallocate
					// is buffer being copied from contained in current buffer
					if ((UPtr(CopyFromBuffer.GetData()) >= UPtr(m_Buffer.GetData()) && UPtr(CopyFromBuffer.GetData()) < UPtr(m_Buffer.GetDataEnd())) ||
						(UPtr(CopyFromBuffer.GetDataEnd()) >= UPtr(m_Buffer.GetData()) && UPtr(CopyFromBuffer.GetDataEnd()) < UPtr(m_Buffer.GetDataEnd()))) {
						return CBuff<ItemType>(nullptr, 0);
					}
				}
			}


			USize OldOccupied = m_Occupied;

			// occupy space
			ItemTypePtr NewOccupied = Occupy(CopyFromBuffer.GetLength());
			if (!NewOccupied) {
				return CBuff<ItemType>(nullptr, 0);
			}

			USize Len = CopyFromBuffer.GetLength();
			for (USize i = 0; i < Len; i++) {
				if (HF_IS_CONSTEVAL() || !cpp::IsTypeCopyConstructibleEx<ItemType, typename _OtherType::ItemType>) {
					NewOccupied[i] = CopyFromBuffer.GetData()[i];
				}
				else {
					new(&NewOccupied[i]) ItemType(CopyFromBuffer.GetData()[i]);
				}
			}

			return m_Buffer.Subsect(OldOccupied, m_Occupied - OldOccupied);
		}

		//
		// CBaseVector::_EmplaceBack 
		//  Add item to back of vector using placement new & forwarding arguments to constructor for new item
		// 
		// NOTE:
		//  This should only be used at runtime as placement new cant be used at compile time
		// 
		// TODO:
		//  In cpp26 they decided to finally, after only 100 years, make placement new constexpr!
		//
		template<class... _Args>
		constexpr ItemTypePtr EmplaceBack(_Args&&... Args) requires(cpp::IsTypeConstructible<ItemType, _Args...>) {
			ItemTypePtr NewItem;
			if (m_Occupied < m_Buffer.GetLength()) {
				NewItem = &m_Buffer.GetData()[m_Occupied++];
			}
			else {
				NewItem = Occupy();
				if (!NewItem) {
					return nullptr;
				}
			}

			if (HF_IS_CONSTEVAL() && (cpp::IsTypeCopyAssignable<ItemType> || cpp::IsTypeMoveAssignable<ItemType>)) {
				*NewItem = ItemType(cpp::IndicFwrd<_Args>(Args)...);
			}
			else {
				new(NewItem) ItemType(cpp::IndicFwrd<_Args>(Args)...);
			}

			return NewItem;
		}

		//
		// CBaseVector::Occupy
		//  Handle exponential capacity growth on reallocation, increment occupied count, return pointer to newly occupied item
		//
		constexpr ItemTypePtr Occupy(USize Items = 1) {
			USize NewOccupied = (m_Occupied + Items);
			//if (NewOccupied <= m_Occupied) {
			//	return nullptr;
			//}

			// handle reallocation if necessary
			if (NewOccupied > m_Buffer.GetLength()) {
				if (!Reserve(NewOccupied * GrowthFactor)) {
					return nullptr;
				}
			}

			ItemTypePtr NewItem = &m_Buffer.GetData()[m_Occupied];
			m_Occupied = NewOccupied;
			return NewItem;
		}

		//
		// CBaseVector::Reserve
		//  Increase maximum capacity to facilitate an expected influx of items
		//
		constexpr bool Reserve(USize Items = 1) {
			if (Items <= m_Buffer.GetLength()) {
				return true;
			}

			if (!m_Buffer.Resize(Items)) {
				return false;
			}

			return true;
		}

		//
		// CBaseVector::PopBack
		//  Decrement occupied space and call destructor on the now unoccupied instance
		//
		constexpr bool PopBack() noexcept {
			if (m_Occupied == 0) {
				return false;
			}

			ItemType* Current = &m_Buffer.GetData()[--m_Occupied];

			if (!HF_IS_CONSTEVAL()) { // delete[] will call destructors. TODO: Ensure new/delete allocator is being used.
				if (cpp::IsTypeDestructible<ItemType>) {
					Current->~ItemType();
				}
			}

			return true;
		}

		//
		// CBaseVector::Capacity
		//  Entire capacity including unoccupied reserve
		//
		constexpr USize TotalCapacity() const noexcept {
			return m_Buffer.GetLength();
		}

		//
		// CBaseVector::operator=
		//  Move operator from CBaseVector instance
		//
		constexpr BaseVectorType& operator=(BaseVectorType&& MoveFrom) noexcept {
			this->m_Buffer = cpp::IndicMove(MoveFrom.m_Buffer);
			this->m_Occupied = MoveFrom.m_Occupied;
			MoveFrom.m_Occupied = 0;
			return *this;
		}

		//
		// CBaseVector::operator=
		//  Copy operator from CBaseVector instance
		//
		constexpr BaseVectorType& operator=(const BaseVectorType& CopyFrom) {
			while (PopBack()) {
			}

			USize Len = CopyFrom.GetLength();
			Reserve(Len);

			for (USize i = 0; i < Len; i++) {
				if (HF_IS_CONSTEVAL() || !cpp::IsTypeCopyConstructible<ItemType>) {
					m_Buffer.GetData()[i] = CopyFrom.GetData()[i];
				}
				else {
					new(&m_Buffer.GetData()[i]) ItemType(CopyFrom.GetData()[i]);
				}
			}
			m_Occupied = Len;
			return *this;
		}

	protected:
		CBaseResizable<AllocatorType> m_Buffer{};
		USize m_Occupied{};
	};

} // namespace _HF

#endif