#ifndef _HF_TYPE_TRAITS_GENERIC_H
#define _HF_TYPE_TRAITS_GENERIC_H

#include "HF/SemanticDefinitions.h"

namespace _HF {

	namespace cpp {

		//
		//
		//
		template<class _T, class _T2>
		constexpr inline bool IsSameSize = sizeof(_T) == sizeof(_T2);

		//
		// VoidType
		//  std::void_t
		//
		template <class...>
		using VoidType = void;

		//
		// CTypeIdentity
		//
		template<class _T>
		class CTypeIdentity {
		public:
			using T = _T;
		};

		//
		// IsSame
		//
		template <class, class>
		inline constexpr bool IsSameType = false;

		//
		// IsSame
		//
		template <class _T>
		inline constexpr bool IsSameType<_T, _T> = true;

		//
		// IsSameVal
		//
		template <auto, auto>
		inline constexpr bool IsSameVal = false;

		//
		// IsSameVal
		//
		template <auto _T>
		inline constexpr bool IsSameVal<_T, _T> = true;

		//
		// IsValAnyOf
		//
		template <auto _TypeToSearchFor, auto... _TypeListToSearch>
		inline constexpr bool IsValAnyOf = (IsSameVal<_TypeToSearchFor, _TypeListToSearch> || ...);

		//
		// IsTypeAnyOf
		//  Check if a type is contained in type template parameter pack
		// Todo:
		//  This only works after c++17
		//
		template <class _TypeToSearchFor, class... _TypeListToSearch>
		inline constexpr bool IsTypeAnyOf = (IsSameType<_TypeToSearchFor, _TypeListToSearch> || ...);

		//
		// CConditional<true>
		//
		template <bool _Condition, class _ResultOnTrue, class _ResultOnFalse>
		class CConditional {
		public:
			using T = _ResultOnTrue;
		};

		//
		// CConditional<false>
		//
		template <class _ResultOnTrue, class _ResultOnFalse>
		class CConditional<false, _ResultOnTrue, _ResultOnFalse> {
		public:
			using T = _ResultOnFalse;
		};

		//
		// Conditional
		//
		template <bool _Condition, class _ResultOnTrue, class _ResultOnFalse>
		using Conditional = typename CConditional<_Condition, _ResultOnTrue, _ResultOnFalse>::T;

		//
		// IsType
		//
		template<class _T, class _T2>
		concept IsType = IsSameType<_T, _T2>;

		//
		// AnyOf
		// 
		// Todo: 
		//  rename
		//
		template<class _T, class... _Types>
		concept IsAnyType = IsTypeAnyOf<_T, _Types...>;

#pragma region Reference Traits

		//
		// IsReference
		//
		template <class>
		inline constexpr bool IsTypeReference = false;

		//
		// IsReference
		//
		template <class _T>
		inline constexpr bool IsTypeReference<_T&> = true;

		//
		// IsReference
		//
		template <class _T>
		inline constexpr bool IsTypeReference<_T&&> = true;

		//
		// IsLValueReference
		//
		template <class _T>
		inline constexpr bool IsTypeLValueReference = false;

		//
		// IsLValueReference
		//
		template <class _T>
		inline constexpr bool IsTypeLValueReference<_T&> = true;

		//
		// IsRValueReference
		//
		template <class _T>
		inline constexpr bool IsTypeRValueReference = false;

		//
		// IsRValueReference
		//
		template <class _T>
		inline constexpr bool IsTypeRValueReference<_T&&> = true;

		//
		// CRemoveReference
		//
		template <class _T>
		class CRemoveReference {
		public:
			using T = _T;
		};

		//
		// CRemoveReference
		//
		template <class _T>
		class CRemoveReference<_T&> {
		public:
			using T = _T;
		};

		//
		// CRemoveReference
		//
		template <class _T>
		class CRemoveReference<_T&&> {
		public:
			using T = _T;
		};

		//
		// RemoveReference
		//
		template <class _T>
		using RemoveReference = CRemoveReference<_T>::T;
		


		//
		// CAddReference
		//
		template<class _T, class = void>
		class CAddReference {
		public:
			using LValueReferenceType = _T;
			using RValueReferenceType = _T;
		};

		//
		// CAddReference
		//
		template<class _T>
		class CAddReference<_T, VoidType<_T&>> {
		public:
			using LValueReferenceType = _T&;
			using RValueReferenceType = _T&&;
		};

		//
		// AddLValueReference
		//
		template<class _T>
		using AddLValueReference = typename CAddReference<_T>::LValueReferenceType;

		//
		// AddRValueReference
		//
		template<class _T>
		using AddRValueReference = typename CAddReference<_T>::RValueReferenceType;

		//
		// ReferenceType
		//
		template<class _T>
		concept ReferenceType = IsTypeReference<_T>;

		//
		// LValueReferenceType
		//
		template<class _T>
		concept LValueReferenceType = IsTypeLValueReference<_T>;

		//
		// RValueReferenceType
		//
		template<class _T>
		concept RValueReferenceType = IsTypeRValueReference<_T>;

#pragma endregion

#pragma region Const/Volatile Traits

		//
		// IsConst
		//
		template <class _T>
		inline constexpr bool IsTypeConst = false;

		//
		// IsConst
		//
		template <class _T>
		inline constexpr bool IsTypeConst<const _T> = true;

		//
		// CRemoveConst
		//
		template <class _T>
		class CRemoveConst {
		public:
			using T = _T;
		};

		//
		// CRemoveConst
		//
		template <class _T>
		class CRemoveConst<const _T> {
		public:
			using T = _T;
		};

		//
		// RemoveConst
		//
		template<class _T>
		using RemoveConst = CRemoveConst<_T>::T;

		//
		// CAddConst
		//
		template <class _T>
		class CAddConst {
		public:
			using T = const _T;
		};

		//
		// AddConst
		//
		template <class _T>
		using AddConst = CAddConst<_T>::T;

		//
		// ConstQualified
		//
		template<class _T>
		concept ConstQualifiedType = IsTypeConst<_T>;

		//
		// NotConstQualified
		//
		template<class _T>
		concept NonConstQualifiedType = !IsTypeConst<_T>;


		//
		// IsVolatile
		//
		template <class _T>
		constexpr bool IsTypeVolatile = false; // determine whether type argument is volatile qualified

		//
		// IsVolatile
		//
		template <class _T>
		constexpr bool IsTypeVolatile<volatile _T> = true;

		//
		// IsConstOrVolatile
		//
		template <class _T>
		constexpr bool IsTypeConstOrVolatile = IsTypeConst<_T> || IsTypeVolatile<_T>;

		//
		// IsConstAndVolatile
		//
		template <class _T>
		constexpr bool IsTypeConstAndVolatile = IsTypeConst<_T> && IsTypeVolatile<_T>;

		//
		// CRemoveVolatile
		//
		template <class _T>
		class CRemoveVolatile {
		public:
			using T = _T;
		};

		//
		// CRemoveVolatile
		//
		template <class _T>
		class CRemoveVolatile<volatile _T> {
		public:
			using T = _T;
		};

		//
		// RemoveVolatile
		//
		template <class _T>
		using RemoveVolatile = CRemoveVolatile<_T>::T;

		//
		// CAddVolatile
		//
		template <class _T>
		class CAddVolatile {
		public:
			using T = volatile _T;
		};

		//
		// AddVolatile
		//
		template <class _T>
		using AddVolatile = CAddVolatile<_T>::T;

		//
		// CRemoveConstVolatile
		//
		template <class _T>
		class CRemoveConstVolatile {
		public:
			using T = _T;
		};

		//
		// CRemoveConstVolatile
		//
		template <class _T>
		class CRemoveConstVolatile<const _T> {
		public:
			using T = _T;
		};

		//
		// CRemoveConstVolatile
		//
		template <class _T>
		class CRemoveConstVolatile<volatile _T> {
		public:
			using T = _T;
		};

		//
		// CRemoveConstVolatile
		//
		template <class _T>
		class CRemoveConstVolatile<const volatile _T> {
		public:
			using T = _T;
		};

		//
		// CRemoveConstVolatileRef
		//
		template <class _T>
		class CRemoveConstVolatileRef {
		public:
			using T = CRemoveConstVolatile<RemoveReference<_T>>::T;
		};

		//
		// RemoveConstVolatile
		//
		template <class _T>
		using RemoveConstVolatile = CRemoveConstVolatile<_T>::T;

		//
		// RemoveConstVolatileRef
		//
		template <class _T>
		using RemoveConstVolatileRef = CRemoveConstVolatileRef<_T>::T;

		//
		// CAddConstVolatile
		//
		template <class _T>
		class CAddConstVolatile {
		public:
			using T = const volatile _T;
		};

		//
		// AddConstVolatile
		//
		template <class _T>
		using AddConstVolatile = CAddConstVolatile<_T>::T;

		//
		//
		//
		template <class _T>
		concept VolatileQualifiedType = IsTypeVolatile<_T>;

		//
		//
		//
		template <class _T>
		concept ConstAndVolatileQualifiedType = IsTypeConstAndVolatile<_T>;

		//
		//
		//
		template <class _T>
		concept ConstOrVolatileQualifiedType = IsTypeConstOrVolatile<_T>;

#pragma endregion

#pragma region Pointer Traits

		//
		// IsPointer
		//
		template <class _T>
		inline constexpr bool IsTypePointer = false;

		//
		// IsPointer
		//
		template <class _T>
		inline constexpr bool IsTypePointer<_T*> = true;

		//
		// IsPointer
		//
		template <class _T>
		inline constexpr bool IsTypePointer<_T* const> = true;

		//
		// IsPointer
		//
		template <class _T>
		inline constexpr bool IsTypePointer<_T* volatile> = true;

		//
		// IsPointer
		//
		template <class _T>
		inline constexpr bool IsTypePointer<_T* const volatile> = true;

		//
		// CRemovePointer
		//
		template <class _T >
		class CRemovePointer {
		public:
			using T = _T;
		};

		//
		// CRemovePointer
		//
		template <class _T>
		class CRemovePointer<_T*> {
		public:
			using T = _T;
		};

		//
		// CRemovePointer
		//
		template <class _T>
		class CRemovePointer<_T* const> {
		public:
			using T = _T;
		};

		//
		// CRemovePointer
		//
		template <class _T>
		class CRemovePointer<_T* volatile> {
		public:
			using T = _T;
		};

		//
		// CRemovePointer
		//
		template <class _T>
		class CRemovePointer<_T* const volatile> {
		public:
			using T = _T;
		};

		//
		// RemovePointer
		//
		template <class _T>
		using RemovePointer = CRemovePointer<_T>::T;

		//
		// CAddPointer
		//
		template <class _T>
		class CAddPointer {
		private:
			template <class __T, class = void>
			class CBaseAddPointer {
			public:
				using T = __T;
			};

			template <class __T>
			class CBaseAddPointer<__T, VoidType<RemoveReference<__T>*>> {
			public:
				using T = RemoveReference<__T>*;
			};

		public:
			using T = CBaseAddPointer<_T>::T;
		};

		//
		// AddPointer
		//
		template <class _T>
		using AddPointer = CAddPointer<_T>::T;

		//
		// PointerType
		//
		template <class _T>
		concept PointerType = IsTypePointer<_T>;

		//
		// PointerType
		//
		template <class _T>
		concept NonPointerType = !IsTypePointer<_T>;

#pragma endregion

#pragma region Integral Traits

		//
		// IsIntegral
		//  Check if a type is a integral.
		// 
		//  bool, char, signed char, unsigned char, wchar_t, char8_t, char16_t, char32_t, short, unsigned short, int, unsigned int, long, unsigned long, long long, unsigned long long
		//
		template <class _T>
		inline constexpr bool IsTypeChar = IsTypeAnyOf<
			RemoveConstVolatile<_T>,
			char, signed char, unsigned char, wchar_t, char8_t, char16_t, char32_t
		>;

		//
		// IsIntegral
		//  Check if a type is a integral.
		// 
		//  bool, char, signed char, unsigned char, wchar_t, char8_t, char16_t, char32_t, short, unsigned short, int, unsigned int, long, unsigned long, long long, unsigned long long
		//
		template <class _T>
		inline constexpr bool IsTypeIntegral = IsTypeAnyOf<
			RemoveConstVolatile<_T>,
			bool, char, signed char, unsigned char, wchar_t, char8_t, char16_t, char32_t, short, unsigned short, int, unsigned int, long, unsigned long, long long, unsigned long long
		>;

		//
		// IsUnsignedIntegral
		//  Check if a type is a unsigned integral.
		// 
		//  unsigned char, unsigned short, unsigned int, unsigned long, unsigned long long
		//
		template<class _T>
		inline constexpr bool IsTypeUnsignedIntegral = IsTypeAnyOf<
			RemoveConstVolatile<_T>,
			unsigned char, unsigned short, unsigned int, unsigned long, unsigned long long
		>;

		//
		// IsUnsignedIntegral
		//  Check if a type is a signed integral.
		// 
		//  IsIntegral is true and IsUnsigned is false
		//
		template<class _T>
		inline constexpr bool IsTypeSignedIntegral = IsTypeIntegral<_T> && !IsTypeUnsignedIntegral<_T>;

		//
		// SignedIntegralPrimitive
		//
		template<class _T>
		concept SignedIntegralPrimitiveType = IsTypeSignedIntegral<_T>;

		//
		// UnsignedIntegralPrimitive
		//
		template<class _T>
		concept UnsignedIntegralPrimitiveType = IsTypeUnsignedIntegral<_T>;

		//
		// IntegralPrimitive
		//
		template<class _T>
		concept IntegralPrimitiveType = IsTypeIntegral<_T>;

		//
		// CharacterPrimitive
		// 
		template<class _T>
		concept CharacterPrimitiveType = IsTypeChar<_T>;

		//
		// CharacterPrimitive
		// 
		template<class _T>
		concept UnsignedCharacterPrimitiveType = IsTypeChar<_T> && IsTypeUnsignedIntegral<_T>;

#pragma endregion

#pragma region Array Traits

		//
		// IsArray
		//
		template <class _ElementType>
		inline constexpr bool IsArray = false;

		//
		// IsArray
		//
		template <class _ElementType, unsigned int _MaxCapacity>
		inline constexpr bool IsArray<_ElementType[_MaxCapacity]> = true;

		//
		// IsArray
		//
		template <class _ElementType>
		inline constexpr bool IsArray<_ElementType[]> = true;

		//
		// IsUnboundedArray
		//
		template <class _ElementType>
		inline constexpr bool IsUnboundedArray = false;

		//
		// IsUnboundedArray
		//
		template <class _ElementType>
		inline constexpr bool IsUnboundedArray<_ElementType[]> = true;

		//
		// CRemoveExtent
		//
		template <class _T>
		class CRemoveExtent { // remove array extent
		public:
			using T = _T;
		};

		//
		// CRemoveExtent
		//
		template <class _T, unsigned int _MaxCapacity>
		class CRemoveExtent<_T[_MaxCapacity]> {
		public:
			using T = _T;
		};

		//
		// CRemoveExtent
		//
		template <class _T>
		class CRemoveExtent<_T[]> {
		public:
			using T = _T;
		};

		//
		// CRemoveAllExtents
		//
		template <class _T>
		class CRemoveAllExtents {
		public:
			using T = _T;
		};

		//
		// CRemoveAllExtents
		//
		template <class _T, unsigned int _MaxCapacity>
		class CRemoveAllExtents<_T[_MaxCapacity]> {
		public:
			using T = CRemoveAllExtents<_T>::T;
		};

		//
		// CRemoveAllExtents
		//
		template <class _T>
		class CRemoveAllExtents<_T[]> {
		public:
			using T = CRemoveAllExtents<_T>::T;
		};

		//
		// GetExtent
		//
		template<class _T>
		inline constexpr unsigned int GetExtent = 1;

		//
		// GetExtent
		//
		template <class _T, unsigned int _MaxCapacity>
		inline constexpr unsigned int GetExtent<_T[_MaxCapacity]> = _MaxCapacity;

		//
		// ArrayPrimitiveType
		//
		template<class _T>
		concept ArrayPrimitiveType = cpp::IsArray<_T>;

		//
		// NonArrayPrimitiveType
		//
		template<class _T>
		concept NonArrayPrimitiveType = !cpp::IsArray<_T>;

#pragma endregion





		//
		// IsTypeIntegralPointer
		//
		template <class _T>
		inline constexpr bool IsTypeIntegralPointer = IsTypePointer<_T> && IsTypeIntegral<RemoveConstVolatile<RemovePointer<_T>>>;

		//
		// IsTypeCharPointer
		//
		template <class _T>
		inline constexpr bool IsTypeCharPointer = IsTypePointer<_T> && IsTypeChar<RemoveConstVolatile<RemovePointer<_T>>>;

		//
		// IntegralPrimitive
		//
		template<class _T>
		concept PrimitiveOrPointerType = IsTypeIntegral<_T> || IsTypePointer<_T>;

		//
		// IntegralPointerType
		//
		template<class _T>
		concept IntegralPointerType = IsTypeIntegralPointer<_T>;

		//
		// CharPointerType
		//
		template<class _T>
		concept CharPointerType = IsTypeCharPointer<_T>;

	} // namespace cpp

} // namespace _HF

#endif