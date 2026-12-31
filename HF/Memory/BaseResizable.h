#ifndef _HF_MEMORY_BASE_RESIZABLE_H
#define _HF_MEMORY_BASE_RESIZABLE_H

#include "HF/Memory/BaseAllocator.h"
#include "HF/Memory/BaseBuffer.h"
#include "HF/Cpp/Traits/CoreTraits.h"

namespace _HF {

	//
	// CBaseResizable
	//  <_Allocator> - Allocator used
	// 
	//  A RawBuffer wrapper, enabling: basic allocation, reallocation, and lifespan ( on scope exit, memory is freed ).
	//
	template<ComplexAllocatorType _AllocatorType>
	class CBaseResizable : public CBuff<typename _AllocatorType::ItemType> {
	public:

		//
		// AllocatorType
		//
		using AllocatorType = _AllocatorType;

		//
		// ItemType
		//
		using ItemType = _AllocatorType::ItemType;

		//
		// ItemTypePtr
		//
		using ItemTypePtr = _AllocatorType::ItemTypePtr;

		//
		// CBaseResizable::CBaseResizable
		//  Default constructor
		//
		constexpr CBaseResizable() noexcept = default;

		//
		// CBaseResizable::~CBaseResizable
		//  Default destructor
		//
		constexpr ~CBaseResizable() {
			AllocatorType Allocator = GetAllocator();

			// get copy of data & zero instance data
			CBuff<ItemType> OldBuffer = cpp::IndicMove(*this);

			// free allocation
			if (OldBuffer.GetData() && OldBuffer.GetLength()) {
				Allocator.Free(OldBuffer.GetData());
			}
		}

		//
		// CBaseResizable::CBaseResizable
		//  Move constructor
		//
		constexpr CBaseResizable(CBaseResizable<_AllocatorType>&& MoveFrom) noexcept {
			using MoveFromType = cpp::RemoveReference<decltype(MoveFrom)>; // iirc this needs to be aliased to prevent weird errors on msvc in assertion below
			// ensure same allocator type to prevent accidental incorrect allocator usage on existing data
			static_assert(cpp::IsSameType<AllocatorType, typename MoveFromType::AllocatorType>, "Allocator Type Missmatch");

			this->m_Items = MoveFrom.m_Items;
			this->m_NumberOfItems = MoveFrom.m_NumberOfItems;
			MoveFrom.m_Items = nullptr;
			MoveFrom.m_NumberOfItems = 0;
		}

		//
		// CBaseResizable::operator= 
		//  Move assignment operator 
		//
		constexpr CBaseResizable& operator=(CBaseResizable<_AllocatorType>&& MoveFrom) noexcept {
			using MoveFromType = cpp::RemoveReference<decltype(MoveFrom)>; // iirc this needs to be aliased to prevent weird errors on msvc in assertion below
			// ensure same allocator type to prevent accidental incorrect allocator usage on existing data
			static_assert(cpp::IsSameType<AllocatorType, typename MoveFromType::AllocatorType>, "Allocator Type Missmatch");

			this->m_Items = MoveFrom.m_Items;
			this->m_NumberOfItems = MoveFrom.m_NumberOfItems;
			MoveFrom.m_Items = nullptr;
			MoveFrom.m_NumberOfItems = 0;
			return *this;
		}

		//
		// CBaseResizable::Resize
		//  Reallocate underlying buffer to a specified 'NewSize'
		//
		constexpr bool Resize(USize NewSize) {
			if (!NewSize) {
				return false;
			}

			// create new buffer instance with new data address and new size
			CBuff<ItemType> NewBuffer = CBuff<ItemType>(
				GetAllocator().Reallocate(this->m_Items, NewSize, this->m_NumberOfItems),
				NewSize
			);

			// ensure reallocation was success
			if (!NewBuffer.GetData() || !NewBuffer.GetLength()) {
				return false;
			}

			this->m_Items = NewBuffer.GetData();
			this->m_NumberOfItems = NewBuffer.GetLength();

			return true;
		}

		//
		// CBaseResizable::GetAllocator
		// 
		constexpr const AllocatorType& GetAllocator() const noexcept {
			return m_Allocator;
		}

		//
		// CBaseResizable::GetAllocator
		// 
		constexpr AllocatorType& GetAllocator() noexcept {
			return m_Allocator;
		}

	protected:
		AllocatorType m_Allocator{};
	};

} // namespace _HF

#endif
