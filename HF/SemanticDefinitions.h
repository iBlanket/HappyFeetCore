#ifndef _HF_PREPROCESSOR_DEFINITIONS_H
#define _HF_PREPROCESSOR_DEFINITIONS_H

#pragma region compiler / architecture detection

#if defined(__clang__)
	#define _HF_COMPILER_CLANG 1
#endif

#if defined(__GNUC__) && !defined(_HF_COMPILER_CLANG)
	#define _HF_COMPILER_GCC 1
#endif

#if defined(_MSC_VER) && !defined(_HF_COMPILER_CLANG)
	#define _HF_COMPILER_MSVC 1
#endif

#if defined(_HF_COMPILER_CLANG) || defined(_HF_COMPILER_GCC)
	#define _HF_COMPILER_GNU_LIKE 1
#endif

#if defined(__x86_64__) || defined(_M_X64)
	#define _HF_ARCH_X86_64 1
#elif defined(__i386__) || defined(_M_IX86)
	#define _HF_ARCH_X86 1
#endif

#if defined(_HF_ARCH_X86_64) || defined(_HF_ARCH_X86)
	#define _HF_ARCH_ANY_X86 1
#endif

#pragma endregion

/*
* General Purpose, Semantic, & Freestanding Definitions
*
*/
#pragma region general macros

//
// _HF
//  Hf library namespace macro ( we really only have this because its common practice )
//
#define _HF hf

//
// _HF_PRAGMA
//  C pragma keyword ( Standardized since C99 *iirc* )
// 
// SUPPORT:
//  clang
//  gcc
//  msvc ( partial *iirc* )
//
#define _HF_PRAGMA _Pragma

//
// _HF_ATTRIBUTE
//
// SUPPORT:
//  clang
//  gcc
//  msvc: stubbed out ( expanded to nothing )
//
#if defined(_HF_COMPILER_GNU_LIKE)
	#define _HF_ATTRIBUTE __attribute__
#else
	#define _HF_ATTRIBUTE(...)
#endif

//
// _HF_PUBLIC_CLASS
//
#define _HF_PUBLIC_CLASS struct

#pragma endregion


/*
* Alignment / Padding Attribute Macros
*
*/
#pragma region alignment / padding

//
// HF_ALIGN
//  Specify unpacked & alignment size
//
#define HF_ALIGN(a) \
_HF_ATTRIBUTE(( aligned( a ) ))

//
// HF_PALIGN
//  Specify packed & alignment size
//
#define HF_PALIGN(a) \
_HF_ATTRIBUTE(( packed, aligned( a ) ))

//
// HF_UNALIGNED
//  Specify single byte alignment & compression, effectively removing padding
//
#define HF_UNALIGNED \
_HF_ATTRIBUTE(( packed, aligned( 1 ) ))

//
// HF_DEFAULT_ALIGN
//  Specify PROCESSOR WORD width ( ie. 4byte for 32bit and 8byte for 64bit ) alignment.
//  NOT compatible with msvc's __pragma(pack(...)) )
// ^ todo lol
//
#define HF_DEFAULT_ALIGN

#pragma endregion


/*
* Inline Assembly Macros
*
*  HF_ASM / HF_ASM_VOLATILE only exist on gcc-like compilers ( clang / gcc ).
*  MSVC does not accept AT&T syntax inline asm at all on x64, and uses a different
*  syntax via the __asm { } keyword on x86. Code requiring inline asm on MSVC
*  should branch on _HF_COMPILER_MSVC and either use intrinsics or __asm{} as
*  appropriate for the target architecture.
*/
#pragma region inline assembly

#if defined(_HF_COMPILER_GNU_LIKE)

//
// HF_ASM
//  Create inline assembly code
//
// NOTE:
//  '__asm__' are used in place of 'asm' for old compilers ( which we dont support lol )
//
#define HF_ASM __asm__

//
// HF_ASM_VOLATILE
//  Create volatile inline assembly code which will not be ignored or optimized away by the compiler
//
#define HF_ASM_VOLATILE HF_ASM __volatile__

#endif // _HF_COMPILER_GNU_LIKE

#pragma endregion


/*
* Cpp Feature Macros
*
*/
#pragma region cpp features

//
// HF_IS_CONSTEVAL
// 
// todo: use c++ for this its literally a feature
//
#define HF_IS_CONSTEVAL \
__builtin_is_constant_evaluated

#pragma endregion


#pragma region always-inline

#if defined(_HF_COMPILER_GNU_LIKE)
	#define HF_ALWAYS_INLINE inline __attribute__((always_inline))
#elif defined(_HF_COMPILER_MSVC)
	#define HF_ALWAYS_INLINE __forceinline
#else
	#define HF_ALWAYS_INLINE inline
#endif

#pragma endregion

#pragma region msvc intrinsics include

#if defined(_HF_COMPILER_MSVC) && defined(_HF_ARCH_ANY_X86)
	#include <intrin.h>
#endif

#pragma endregion

/*
* MSVC Specific Macros
* 
*  We might need/want MSVC specific features/functionality, *partially implemented by clang.
*  We also want ease of copying structures ( with specific non-default alignment/packing ) into other ( non-hf-related) projects
*  which use MSVC & require MSVC specific features/functionality.
* 
*  I have NO intention of supporting MSVC because its lack of support for x64 inline assembly & requiring MSVC specific '__asm' keyword
*  makes usage of architecture specific features/instructions difficult due to hf's code guidelines banning external headers like intrin.h
*  and limiting how C code is allowed to be used ( generally speaking it isnt )
* 
*/
#pragma region msvc

//
// _HF_CPP_PRAGMA
//  MSVC specific & CPP specific keyword '__pragma' ( similar to C's '_Pragma' keyword )
// 
// SUPPORT:
//  MSVC
//  clang ( partial )
//
#define _HF_MSVC_CPP_PRAGMA __pragma

//
// _HF_MSVC_DECLSPEC
//  MSVC specific keyword for specifying storage-class information ( similar to '__attribute__((...))'
// 
// SUPPORT:
//  MSVC ( full )
//  clang ( partial )
//
#define _HF_MSVC_DECLSPEC __declspec

//
// _HF_MSVC_PUSH_PACK
//  MSVC pragma decl to push alignment byte width & packing/compression
//  Results in alignment of new_a byte(s) and packing/compression of structures
// 
#define _HF_MSVC_PUSH_PACK(new_a) _HF_MSVC_CPP_PRAGMA( pack(push, new_a ) )

//
// _HF_MSVC_POP_PACK
//  MSVC pragma decl to pop packed alignment byte width.
//
#define _HF_MSVC_POP_PACK() _HF_MSVC_CPP_PRAGMA( pack(pop) )

//
// _HF_MSVC_PUSH_UNALIGNED
//  MSVC pragma decl to push 1byte alignment and packing/compression
//
#define _HF_MSVC_PUSH_UNALIGNED() _HF_MSVC_PUSH_PACK( 1 )

//
// _HF_MSVC_POP_UNALIGNED
//  MSVC pragma decl to pop 1byte ( or any size ) alignment and packing/compression
//  Results in restoration of previous alignment and packing/compression
//
#define _HF_MSVC_POP_UNALIGNED() _HF_MSVC_POP_PACK( )

//
// _HF_MSVC_PUSH_PACK_DEFAULT
//  **UNIMPLEMENTED**
//
#define _HF_MSVC_PUSH_PACK_DEFAULT() _HF_MSVC_PUSH_PACK( _HF_DEFAULT_ALIGNMENT_SIZE ) // static_assert(0, "**UNIMPLEMENTED** _HF_MSVC_PUSH_PACK_DEFAULT")

//
// _HF_MSVC_POP_PACK_DEFAULT
//  **UNIMPLEMENTED**
//
#define _HF_MSVC_POP_PACK_DEFAULT() _HF_MSVC_POP_PACK( _HF_DEFAULT_ALIGNMENT_SIZE ) // static_assert(0, "**UNIMPLEMENTED** _HF_MSVC_POP_PACK_DEFAULT")

//
// _HF_MSVC_ALIGN
//  MSVC specific attribute for alignment size
// 
// NOTE:
//  This should be identical to _HF_ATTRIBUTE((aligned(a))) used in HF_ALIGN.
//  Uses _HF_MSVC_DECLSPEC(align(a))
//
#define _HF_MSVC_ALIGN(a) _HF_MSVC_DECLSPEC( align( a ) )

//
// _HF_MSVC_DEPRECATED
//  MSVC specific attribute for [[deprecated]] functionality ( via. '__declspec(deprecated(...))' )
//
#define _HF_MSVC_DEPRECATED(...) _HF_MSVC_DECLSPEC( deprecated( __VA_ARGS__ ) )

#pragma endregion


namespace _HF {

} // namespace _HF


#endif