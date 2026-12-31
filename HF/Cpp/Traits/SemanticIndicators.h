#ifndef _HF_FREESTANDING_TRAITS_SEMANTIC_INDICATORS_H
#define _HF_FREESTANDING_TRAITS_SEMANTIC_INDICATORS_H

#include "HF/Cpp/Traits/CoreTraits.h"

namespace _HF {

	namespace cpp {

		//
		// IndicMove
		//  std::move
		//
		template <class _T>
		inline constexpr RemoveReference<_T>&& IndicMove(_T&& ToMove) noexcept {
			return (RemoveReference<_T>&&)(ToMove);
		}

		//
		// IndicFwrd
		//  std::forward
		//
		template <class _T>
		inline constexpr AddRValueReference<_T> IndicFwrd(AddLValueReference<RemoveReference<_T>> ToFwrd) noexcept {
			return (AddRValueReference<_T>)(ToFwrd);
		}

		//
		// IndicFwrd
		//  std::forward
		//
		template <class _T>
		inline constexpr AddRValueReference<_T> IndicFwrd(AddRValueReference<RemoveReference<_T>> ToFwrd) noexcept {
			return (AddRValueReference<_T>)(ToFwrd);
		}

	} // namespace cpp

} // namespace _HF

#endif