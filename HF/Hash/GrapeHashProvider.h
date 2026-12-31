#ifndef _HF_CRYPTO_NON_CRYPTOGRAPHIC_GRAPE_HASH_PROVIDER_H
#define _HF_CRYPTO_NON_CRYPTOGRAPHIC_GRAPE_HASH_PROVIDER_H

#include "HF/Cpp/Traits/CoreTraits.h"

#include "HF/String/BaseAscii.h"

namespace _HF {

	//namespace crypto {

		//
		// CGrapeHashProvider
		// 
		// Alg Version: 2.0 No Scramble
		//
		class CGrapeHashProvider {
		public:

			//
			// CGrapeHashProvider::CGrapeHashProvider
			//
			constexpr CGrapeHashProvider() noexcept = default;

			//
			// CGrapeHashProvider::Append
			//  <_T> - Type of character
			//
			template<cpp::IntegralPrimitiveType _T>
			inline constexpr USize Append(const _T& Item) noexcept {
				_T Val = Item >= _T('A') && Item <= _T('Z') ? Item + 32 : Item;
				m_Hash = (m_Hash * 0x172E7) ^ (USize(Val) * 0x12CA3);
				return m_Hash;
			}

			//
			// CGrapeHashProvider::Value
			//
			inline constexpr USize GetValue() const noexcept {
				if (m_Hash == 0xA1DEF1FF) {
					return 0;
				}
				return m_Hash;
			}

		protected:
			USize m_Hash{ 0xA1DEF1FF };
		};

	// } // namespace crypto

} // namespace _HF

#endif