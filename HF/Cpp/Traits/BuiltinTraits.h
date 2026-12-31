#ifndef _HF_TYPE_TRAITS_BUILTIN_CLANG_H
#define _HF_TYPE_TRAITS_BUILTIN_CLANG_H

#include "HF/Cpp/Traits/CoreTraits.h"

namespace _HF {

	namespace cpp {

		//
		// IsTypeClass
		//
		template <class _T>
		inline constexpr bool IsTypeClass = __is_class(_T);

		//
		// IsTypeEnum
		//
		template <class _T>
		inline constexpr bool IsTypeEnum = __is_enum(_T);

		//
		// IsTypeUnion
		//
		template <class _T>
		inline constexpr bool IsTypeUnion = __is_union(_T);

		//
		// IsTypeFinal
		//
		template <class _T>
		inline constexpr bool IsTypeFinal = __is_final(_T);

		//
		// IsTypeAbstract
		// 
		// A type is abstract if it contains any pure virtual functions
		//
		template <class _T>
		inline constexpr bool IsTypeAbstract = __is_abstract(_T);

		//
		// IsTypePolymorphic
		// 
		// A type is polymorphic if it contains any virtual functions
		//
		template <class _T>
		inline constexpr bool IsTypePolymorphic = __is_polymorphic(_T);

		//
		// TypeHasVirtualDestructor
		//
		template <class _T>
		inline constexpr bool TypeHasVirtualDestructor = __has_virtual_destructor(_T);

		//
		// IsTypePod
		//
		template <class _T>
		inline constexpr bool IsTypePod = __is_pod(_T);

		//
		// IsTypeEmpty
		//
		template <class _T>
		inline constexpr bool IsTypeEmpty = __is_empty(_T);

		//
		// IsTypeAggregate
		//
		template<class _T>
		inline constexpr bool IsTypeAggregate = __is_aggregate(_T);

		//
		// IsTypeConstructible
		//
		template <class _T, class... _T2>
		inline constexpr bool IsTypeConstructible = __is_constructible(_T, _T2...);

		//
		// IsTypeAssignable
		//
		template <class _T, class _T2>
		inline constexpr bool IsTypeAssignable = __is_assignable(_T, _T2);

		//
		// IsTypeDestructible
		//
		template <class _T>
		inline constexpr bool IsTypeDestructible = __is_destructible(_T);

		//
		// IsTypeNoThrowConstructible
		//
		template <class _T, class... _T2>
		inline constexpr bool IsTypeNoThrowConstructible = __is_nothrow_constructible(_T, _T2...);

		//
		// IsTypeNoThrowAssignable
		//
		template <class _T, class _T2>
		inline constexpr bool IsTypeNoThrowAssignable = __is_nothrow_assignable(_T, _T2);

		//
		// IsTypeNoThrowDestructible
		//
		template <class _T>
		inline constexpr bool IsTypeNoThrowDestructible = __is_nothrow_destructible(_T);

		//
		// IsTypeTriviallyConstructible
		//
		template <class _T, class... _T2>
		inline constexpr bool IsTypeTriviallyConstructible = __is_trivially_constructible(_T, _T2...);

		//
		// IsTypeTriviallyConstructible
		//
		template <class _T>
		inline constexpr bool IsTypeTriviallyMoveConstructible = __is_trivially_constructible(_T, _T);

		//
		// IsTypeTriviallyAssignable
		//
		template <class _T, class _T2>
		inline constexpr bool IsTypeTriviallyAssignable = __is_trivially_assignable(_T, _T2);

		//
		// IsTypeTriviallyAssignable
		//
		template <class _T, class _T2>
		inline constexpr bool IsTypeTriviallyMoveAssignable = __is_trivially_assignable(_T, _T2);

		//
		// IsTypeTriviallyDestructible
		//
		template <class _T>
		inline constexpr bool IsTypeTriviallyDestructible = __is_trivially_destructible(_T);

		//
		// IsTypeBaseOf
		//
		template <class _Base, class _Derived>
		inline constexpr bool IsTypeBaseOf = __is_base_of(_Base, _Derived);

		//
		// IsTypeConvertableTo
		//
		template <class _From, class _To>
		inline constexpr bool IsTypeConvertableTo = __is_convertible_to(_From, _To);


		//
		// IsCopyAssignable
		//
		template<class _T>
		inline constexpr bool IsTypeCopyAssignable = IsTypeAssignable<_T, AddLValueReference<const _T>>;

		//
		// IsTypeCopyAssignableEx
		//
		template<class _T, class _T2>
		inline constexpr bool IsTypeCopyAssignableEx = IsTypeAssignable<_T, AddLValueReference<const _T2>>;

		//
		// IsCopyConstructible
		//
		template<class _T>
		inline constexpr bool IsTypeCopyConstructible = IsTypeConstructible<_T, AddLValueReference<const _T>>;

		//
		// IsTypeCopyConstructibleEx
		//
		template<class _T, class _T2>
		inline constexpr bool IsTypeCopyConstructibleEx = IsTypeConstructible<_T, AddLValueReference<const _T2>>;

		//
		// IsMoveConstructible
		//
		template<class _T>
		inline constexpr bool IsTypeMoveConstructible = IsTypeConstructible<_T, _T>;


		//
		// IsMoveAssignable
		//
		template<class _T>
		inline constexpr bool IsTypeMoveAssignable = IsTypeAssignable<AddLValueReference<_T>, _T>;

		//
		// CopyAssignableType
		//
		template<class _T>
		concept CopyAssignableType = IsTypeCopyAssignable<_T>;

		//
		// CopyConstructibleType
		//
		template<class _T>
		concept CopyConstructibleType = IsTypeCopyConstructible<_T>;

		//
		// MoveAssignableType
		//
		template<class _T>
		concept MoveAssignableType = IsTypeMoveAssignable<_T>;

		//
		// MoveConstructibleType
		//
		template<class _T>
		concept MoveConstructibleType = IsTypeMoveConstructible<_T>;

		//
		// DestructibleType
		//
		template<class _T>
		concept DestructibleType = IsTypeDestructible<_T>;

		//
		// ClassType
		//
		template<class _T>
		concept ClassType = IsTypeClass<_T>;

		//
		// EnumType
		//
		template<class _T>
		concept EnumType = IsTypeEnum<_T>;

		//
		// UnionType
		//
		template<class _T>
		concept UnionType = IsTypeUnion<_T>;

		//
		// AggregateType
		//
		template<class _T>
		concept AggregateType = IsTypeAggregate<_T>;

		//
		// PodType
		//
		template<class _T>
		concept PodType = IsTypePod<_T>;

		//
		// EmptyType
		//
		template<class _T>
		concept EmptyType = IsTypeEmpty<_T>;

		//
		// EnumUnderlyingType
		//
		template<EnumType _T>
		using EnumUnderlyingType = __underlying_type(_T);


		template <class _T>
		inline constexpr bool IsTypeTriviallyRelocatable = cpp::IsTypeTriviallyMoveConstructible<_T> && cpp::IsTypeTriviallyDestructible<_T>;

		template <class _T>
		concept TriviallyRelocatableType = IsTypeTriviallyRelocatable<_T>;


	} // namespace cpp

} // namespace _HF

#endif