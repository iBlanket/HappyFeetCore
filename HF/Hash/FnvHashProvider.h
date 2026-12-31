#ifndef _HF_CRYPTO_NON_CRYPTOGRAPHIC_FNV_HASH_PROVIDER_H
#define _HF_CRYPTO_NON_CRYPTOGRAPHIC_FNV_HASH_PROVIDER_H

#include "HF/Cpp/Traits/CoreTraits.h"

#include "HF/String/BaseAscii.h"

namespace _HF {

	//namespace crypto {

		//
		// CFnvHashProvider
		//
		class CFnvHashProvider {
		public:

			//
			// CFnvHashProvider::CFnvHashProvider
			//
			constexpr CFnvHashProvider() noexcept = default;

			//
			// CFnvHashProvider::Append
			//  <_T> - Type of character
			//
			template<cpp::IntegralPrimitiveType _T>
			inline constexpr USize Append(const _T& Item) noexcept {
				m_Hash ^= USize(Item);
				m_Hash *= 0x1000193;
				return m_Hash;
			}

			//
			// CFnvHashProvider::Value
			//
			inline constexpr USize GetValue() const noexcept {
				if (m_Hash == 0x811C9DC5) {
					return 0;
				}
				return m_Hash;
			}

		protected:
			USize m_Hash{ 0x811C9DC5 };
		};

	// } // namespace crypto

} // namespace _HF

#endif