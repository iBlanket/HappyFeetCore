#ifndef _HF_MEMORY_BASE_CONCEPTS_ALLOCATOR_H
#define _HF_MEMORY_BASE_CONCEPTS_ALLOCATOR_H

#include "HF/IntegralTypes.h"
#include "HF/Cpp/Traits/BuiltinTraits.h"

namespace _HF {

	//
	// SimpleAllocatorType
	//  Concept of type which can allocate and free memory but does NOT have reallocation functionality
	//
	template<class _T>
	concept SimpleAllocatorType = requires(_T Allocator) {
		{ Allocator.Allocate(0) } -> cpp::IsType<typename _T::ItemTypePtr>;
		{ Allocator.Free(nullptr) };
	};

	//
	// ComplexAllocatorType
	//  Concept of type which can allocate and free memory but does have reallocation functionality
	//
	template<class _T>
	concept ComplexAllocatorType = requires(_T Allocator) {
		{ Allocator.Allocate(0) } -> cpp::IsType<typename _T::ItemTypePtr>;
		{ Allocator.Reallocate(nullptr, 0, 0) } -> cpp::IsType<typename _T::ItemTypePtr>;
		{ Allocator.Free(nullptr) };
	};

} // namespace _HF

#endif