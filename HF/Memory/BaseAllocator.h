#ifndef _HF_MEMORY_BASE_ALLOCATOR_H
#define _HF_MEMORY_BASE_ALLOCATOR_H

#include "HF/IntegralTypes.h"
#include "HF/Cpp/Traits/BuiltinTraits.h"
#include "HF/Cpp/Traits/SemanticIndicators.h"
#include "HF/Concepts/AllocatorConcept.h"

namespace _HF {

	//namespace alloc {

		//
		// CBaseCppAllocator
		//  <_ItemType> - Type to allocate.
		//  
		// Wrapper around cpp new/delete, allows other allocator types which arent constexpr to fall back to new/delete
		//  at compile time instead of forcing a potentially unnecessary allocation at runtime.
		// 
		template<class _ItemType>
		class CBaseCppAllocator {
		public:

			//
			// ItemType
			//
			using ItemType = _ItemType;

			//
			// ItemTypePtr
			//
			using ItemTypePtr = _ItemType*;

			//
			// CBaseCppAllocator::CBaseCppAllocator
			//
			constexpr CBaseCppAllocator() noexcept = default;

			//
			// CBaseCppAllocator::Allocate
			//  Allocate memory with capacity for NumberOfItems Item(s) of type ItemType
			//
			constexpr ItemTypePtr Allocate(USize NumberOfItems) {
				// check for invalid item number
				constexpr USize MaxNumberOfItems = (USize(-1) / sizeof(ItemType));
				if (NumberOfItems >= MaxNumberOfItems) {
					return nullptr;
				}

				// allocate memory
				ItemTypePtr NewAllocation = nullptr;
				NewAllocation = new ItemType[NumberOfItems]{};

				return NewAllocation;
			}

			//
			// CBaseCppAllocator::Free
			//  Free memory
			//
			constexpr bool Free(ItemType* Allocation) {
				if (!Allocation) {
					return false;
				}

				delete[] Allocation;

				return true;
			}

		};

		//
		// CSimpleAllocatorRealloAdapter
		//  <_AllocatorType> - Simple allocator type to provide basic reallocation functionality to
		// 
		// Implements reallocation functionality for allocators that dont have any built in reallocation functionality.
		//
		template<SimpleAllocatorType _AllocatorType>
		class CAllocMakeRealloc : public _AllocatorType {
		public:

			//
			// AllocatorType
			//
			using AllocatorType = _AllocatorType;

			//
			// ItemType
			//
			using ItemType = AllocatorType::ItemType;

			//
			// ItemTypePtr
			//
			using ItemTypePtr = AllocatorType::ItemTypePtr;

			//
			// CReallocationProvider
			//  Default constructor
			//
			constexpr CAllocMakeRealloc() noexcept = default;

			//
			// CBaseCppAllocator::Reallocate
			//  Reallocation using new/delete, this will be very slow & cause heap fragmentation. it should rarely be used outside of constexpr code.
			// 
			// NOTE:
			//  This emulates the behavior of things like std::vector where the reallocation assumes no realloc implementation is present.
			//
			constexpr ItemTypePtr Reallocate(ItemTypePtr Allocation, USize NewNumberOfItems, USize OldNumberOfItems) {
				ItemTypePtr NewAllocation = this->Allocate(NewNumberOfItems);
				if (!NewAllocation) {
					return nullptr;
				}

				if (Allocation) {
					if (HF_IS_CONSTEVAL()) {
						if (NewAllocation == Allocation) { // pointless
							return NewAllocation;
						}

						// priority is assignment operators as placement new isnt constexpr
						for (USize i = 0; i < NewNumberOfItems && i < OldNumberOfItems; ++i) {
							if (cpp::IsTypeMoveAssignable<ItemType>) { // if constexpr doesnt matter here
								NewAllocation[i] = (ItemType&&)(Allocation[i]);
							}
							else if (cpp::IsTypeCopyAssignable<ItemType>) {
								NewAllocation[i] = Allocation[i];
							}
							else if (cpp::IsTypeMoveConstructible<ItemType>) {
								new(&NewAllocation[i]) ItemType((ItemType&&)Allocation[i]);
							}
							else if (cpp::IsTypeCopyConstructible<ItemType>) {
								new(&NewAllocation[i]) ItemType(Allocation[i]);
							}
							// if no assignment or construction is possible, do nothing
						}
					}
					else {
						// some allocators will have optimized reallocation even if its not an explicit realloc function.
						if (UPtr(NewAllocation) >= UPtr(&Allocation[0]) && UPtr(NewAllocation) < UPtr(&Allocation[OldNumberOfItems])) {
							return NewAllocation;
						}

						// priority is move, copy if we cant move.
						for (USize i = 0; i < NewNumberOfItems && i < OldNumberOfItems; ++i) {
							if constexpr (cpp::IsTypeMoveConstructible<ItemType>) {
								new(&NewAllocation[i]) ItemType((ItemType&&)Allocation[i]);
							}
							else if constexpr (cpp::IsTypeMoveAssignable<ItemType>) {
								NewAllocation[i] = (ItemType&&)(Allocation[i]);
							}
							else if constexpr (cpp::IsTypeCopyConstructible<ItemType>) {
								new(&NewAllocation[i]) ItemType(Allocation[i]);
							}
							else if constexpr (cpp::IsTypeCopyAssignable<ItemType>) {
								NewAllocation[i] = Allocation[i];
							}
							// if no assignment or construction is possible, do nothing.
							// we could copy bytes here but then data would differ with constexpr allocator ( constexpr cant interpret instances of objects as bytes / memcpy )
						}
					}

					// free old allocation
					this->Free(Allocation);
				}

				return NewAllocation;
			}

		};

		//
		// CAllocatorConstexprAdapter
		//  <_AllocatorType> - A allocator that is not constexpr
		// 
		// Allows compiletime optimization even if default allocator is not constexpr, ex. windows segment heap, malloc, literally any allocator except cpp new/delete basically should always use this. 
		//
		template<ComplexAllocatorType _AllocatorType>
		class CAllocMakeConstexpr {
		public:

			//
			// AllocatorType
			//
			using AllocatorType = _AllocatorType;

			//
			// BaseCppAllocatorType
			//
			using BaseCppAllocatorType = CBaseCppAllocator<typename AllocatorType::ItemType>;

			//
			// ItemType
			//
			using ItemType = AllocatorType::ItemType;

			//
			// ItemTypePtr
			//
			using ItemTypePtr = AllocatorType::ItemTypePtr;

			//
			// CAllocatorConstexprAdapter
			//  Default constructor
			//
			constexpr CAllocMakeConstexpr() noexcept = default;

			//
			// CAllocatorConstexprAdapter::Allocate
			//  Allocate memory with capacity for NumberOfItems Item(s) of type ItemType
			//
			constexpr ItemTypePtr Allocate(USize NumberOfItems) {
				if (HF_IS_CONSTEVAL()) {
					return BaseCppAllocatorType().Allocate(NumberOfItems);
				}
				else {
					ItemTypePtr Result = AllocatorType().Allocate(NumberOfItems);
					
					return Result;
				}
			}

			//
			// CAllocatorConstexprAdapter::Reallocate
			//
			constexpr ItemTypePtr Reallocate(ItemTypePtr Allocation, USize NewNumberOfItems, USize OldNumberOfItems) {
				if (HF_IS_CONSTEVAL()) {
					return CAllocMakeRealloc<CBaseCppAllocator<ItemType>>().Reallocate(Allocation, NewNumberOfItems, OldNumberOfItems);
				}
				else {
					ItemTypePtr Result = AllocatorType().Reallocate(Allocation, NewNumberOfItems, OldNumberOfItems);
					return Result;
				}
			}

			//
			// CAllocatorConstexprAdapter::Free
			//  Free memory
			//
			constexpr bool Free(ItemTypePtr Allocation) {
				if (HF_IS_CONSTEVAL()) {
					return BaseCppAllocatorType().Free(Allocation);
				}
				else {
					return AllocatorType().Free(Allocation);
				}
			}
		};

		//
		// 
		//
		template<class _ItemType>
		using CppAllocator = CAllocMakeRealloc<CBaseCppAllocator<_ItemType>>;

	//}

} // namespace _HF

#endif