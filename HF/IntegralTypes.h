#ifndef _HF_PRIMITIVE_TYPES_H
#define _HF_PRIMITIVE_TYPES_H

#include "HF/SemanticDefinitions.h"
#include "HF/Cpp/Traits/CoreTraits.h"

namespace _HF {

#pragma region Primitive Types

	using RChar			= char;
	using RWChar		= wchar_t;
	using RShort		= short;
	using RInt			= int;
	using RLong			= long;
	using RLongLong		= long long;

	using UChar			= unsigned char;
	using UShort		= unsigned short;
	using UInt			= unsigned int;
	using ULong			= unsigned long;
	using ULongLong		= unsigned long long;

	using SChar			= signed char;
	using SShort		= signed short;
	using SInt			= signed int;
	using SLong			= signed long;
	using SLongLong		= signed long long;

	using PChar			= RChar*;
	using PShort		= RShort*;
	using PInt			= RInt*;
	using PLong			= RLong*;
	using PLongLong		= RLongLong*;

	using PUChar		= UChar*;
	using PUShort		= UShort*;
	using PUInt			= UInt*;
	using PULong		= ULong*;
	using PULongLong	= ULongLong*;

	using PSChar		= SChar*;
	using PSShort		= SShort*;
	using PSInt			= SInt*;
	using PSLong		= SLong*;
	using PSLongLong	= SLongLong*;

	using PCUChar		= const UChar*;
	using PCUShort		= const UShort*;
	using PCUInt		= const UInt*;
	using PCULong		= const ULong*;
	using PCULongLong	= const ULongLong*;

	using PCSChar		= const SChar*;
	using PCSShort		= const SShort*;
	using PCSInt		= const SInt*;
	using PCSLong		= const SLong*;
	using PCSLongLong	= const SLongLong*;

	using RVoid = void;
	using PVoid = RVoid*;

	using UBoolean = UChar;

#pragma endregion

#pragma region Type Size Utilities

	//
	// CFirstTypeOfSize
	//
	template<UInt _Size, class _Current, class... _Types>
	class CFirstTypeOfSize {
	public:
		using T = typename cpp::Conditional<_Size == sizeof(_Current), typename cpp::CTypeIdentity<_Current>, typename CFirstTypeOfSize<_Size, _Types...>>::T;
	};

	//
	// CFirstTypeOfSize
	//
	template<UInt _Size, class _Last>
	class CFirstTypeOfSize<_Size, _Last> {
	public:
		using T = cpp::Conditional<_Size == sizeof(_Last), _Last, void>;
	};

	//
	// CFixedWidthIntegralPrimitive
	//  Extremely Lazy drop in solution for different data model primitive sizes, which finds the a primitive integral type of a given byte width
	// 
	// Implementation:
	// 
	//   if _Size is sizeof(long) and sizeof(long) == sizeof(int)
	//    ~ S will be signed int whereas, 
	//    ~ U will be unsigned long instead of unsigned int.
	//    This is because when int and long both have the width of a DWORD, we want the unsigned 32 bit integral to share the same type as
	//    windef's DWORD type.
	// 
	//	 if _Size is greater than the size of long long ( largest integral primitive ) issues occur, we could check this condition but its pointless
	//
	template<UInt _Size>
	class CFixedWidthIntegralPrimitive {
	public:
		constexpr static UInt Size = _Size;
		using S = typename CFirstTypeOfSize<_Size, SInt, SLong, SLongLong, SShort, SChar>::T;
		using U = typename CFirstTypeOfSize<_Size, ULong, ULongLong, UInt, UShort, UChar>::T;
		using CS =  cpp::AddConst<typename CFirstTypeOfSize<_Size, SInt, SLong, SLongLong, SShort, SChar>::T>;
		using CU = cpp::AddConst<typename CFirstTypeOfSize<_Size, ULong, ULongLong, UInt, UShort, UChar>::T>;
		using Next = CFixedWidthIntegralPrimitive<Size * 2>; // potentially invalid, use carefully im too lazy
		using Back = CFixedWidthIntegralPrimitive<Size / 2>; // potentially invalid + div by 0, use carefully im too lazy
	};

	using _BytePrimitives	= CFixedWidthIntegralPrimitive<sizeof(UChar)>;
	using _PtrPrimitives	= CFixedWidthIntegralPrimitive<sizeof(void*)>;
	using _WordPrimitives	= _BytePrimitives::Next;
	using _DwordPrimitives	= _WordPrimitives::Next;
	using _QwordPrimitives	= _DwordPrimitives::Next;

#pragma endregion

#pragma region Sized Type Aliases

	using UByte  = _BytePrimitives::U;
	using UWord  = _WordPrimitives::U;
	using UDword = _DwordPrimitives::U;
	using UQword = _QwordPrimitives::U;

	using SByte  = _BytePrimitives::S;
	using SWord  = _WordPrimitives::S;
	using SDword = _DwordPrimitives::S;
	using SQword = _QwordPrimitives::S;

	using PUByte  = _BytePrimitives::U*;
	using PUWord  = _WordPrimitives::U*;
	using PUDword = _DwordPrimitives::U*;
	using PUQword = _QwordPrimitives::U*;

	using PSByte  = _BytePrimitives::S*;
	using PSWord  = _WordPrimitives::S*;
	using PSDword = _DwordPrimitives::S*;
	using PSQword = _QwordPrimitives::S*;

	using PCUByte  = _BytePrimitives::CU*;
	using PCUWord  = _WordPrimitives::CU*;
	using PCUDword = _DwordPrimitives::CU*;
	using PCUQword = _QwordPrimitives::CU*;

	using PCSByte  = _BytePrimitives::CS*;
	using PCSWord  = _WordPrimitives::CS*;
	using PCSDword = _DwordPrimitives::CS*;
	using PCSQword = _QwordPrimitives::CS*;

	using UPtr		 = _PtrPrimitives::U;
	using UWordPtr	 = _WordPrimitives::U;
	using UDwordPtr	 = _DwordPrimitives::U;
	using UQwordPtr	 = _QwordPrimitives::U;
					 
	using USize		 = _PtrPrimitives::U;
	using UWordSize	 = _WordPrimitives::U;
	using UDwordSize = _DwordPrimitives::U;
	using UQwordSize = _QwordPrimitives::U;

#pragma endregion

} // namespace _HF

#endif