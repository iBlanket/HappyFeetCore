#ifndef _HF_MEMORY_BASE_CONCEPTS_BUFFER_H
#define _HF_MEMORY_BASE_CONCEPTS_BUFFER_H

#include "HF/IntegralTypes.h"
#include "HF/Cpp/Traits/BuiltinTraits.h"

namespace _HF {

	//
	// SimpleBufferType
	//
	template<class _T>
	concept SimpleBufferType = requires(_T Buffer) {
		typename _T::ItemType;
		typename _T::ItemTypePtr;
		{ Buffer.GetAt(0) } -> cpp::IsType<typename _T::ItemTypePtr>;
		{ Buffer.GetData() } -> cpp::IsType<typename _T::ItemTypePtr>;
		{ Buffer.GetLength() } -> cpp::IsType<USize>;
	};

	//
	// SimpleCharBufferType
	//
	template<class _T>
	concept SimpleCharBufferType = SimpleBufferType<_T> && cpp::IsTypeChar<typename _T::ItemType>;

	//
	// SimpleBufferOfType
	//
	template<class _T, class _Of>
	concept SimpleBufferOfType = SimpleBufferType<_T> && cpp::IsSameType<typename _T::ItemType, _Of>;


	template<class T>
	concept NonBufferableType = !SimpleBufferType<cpp::RemoveConstVolatileRef<T>>;

} // namespace _HF

#pragma region

//
// MAKE_BUFFERABLE
//	
// 
//           type - ItemType         : Item type (data_type)
// 
//           type - ItemTypePtr      : Item pointer type (data_type)
// 
//           function - GetData()    : Get base address (data)
// 
//           function - GetLength()  : Get length of data (len)
// 
//           function - GetAt()      : Get address of index in data
//
#define MAKE_BUFFERABLE(data_type, data_get, len_get, ...) \
				using ItemType = data_type ; \
				using ItemTypePtr = data_type * ; \
				__VA_ARGS__ ItemTypePtr GetData() noexcept { \
					return ItemTypePtr( data_get ); \
				} \
				__VA_ARGS__ const ItemTypePtr GetData() const noexcept { \
					return ItemTypePtr( data_get ); \
				} \
				__VA_ARGS__ USize GetLength() const noexcept { \
					return USize( len_get ); \
				} \
				__VA_ARGS__ ItemTypePtr GetAt(USize Idx) noexcept { \
					if(!GetData() || Idx >= GetLength()) return nullptr; \
					return &( GetData() [ Idx ] ); \
				} \
				__VA_ARGS__ const ItemTypePtr GetAt(USize Idx) const noexcept { \
					if(!GetData() || Idx >= GetLength()) return nullptr; \
					return &( GetData() [ Idx ] ); \
				}\
				__VA_ARGS__ ItemTypePtr GetDataEnd() noexcept { \
					return &( GetData() [ GetLength() ] );\
				} \
				__VA_ARGS__ const ItemTypePtr GetDataEnd() const noexcept { \
					return &( GetData() [ GetLength() ] );\
				}

#pragma endregion

#endif