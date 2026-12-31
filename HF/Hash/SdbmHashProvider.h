#ifndef _HF_CRYPTO_NON_CRYPTOGRAPHIC_SDBM_HASH_PROVIDER_H
#define _HF_CRYPTO_NON_CRYPTOGRAPHIC_SDBM_HASH_PROVIDER_H

#include "HF/Cpp/Traits/CoreTraits.h"

#include "HF/String/BaseAscii.h"

namespace _HF {

	//namespace crypto {

		//
		// CSdbmHashProvider
		//
		class CSdbmHashProvider {
		public:

			//
			// CSdbmHashProvider::CSdbmHashProvider
			//
			constexpr CSdbmHashProvider() noexcept = default;

			//
			// CSdbmHashProvider::Append
			//  <_T> - Type of character
			//
			template<cpp::IntegralPrimitiveType _T>
			inline constexpr UDword Append(const _T& Item) noexcept {
				m_Hash = UDword(Item) + (m_Hash << 0x06) + (m_Hash << 0x0F) - m_Hash;
				return m_Hash;
			}

			//
			// CSdbmHashProvider::Value
			//
			inline constexpr UDword GetValue() const noexcept {
				return m_Hash;
			}

		protected:
			UDword m_Hash{ 0x00 };
		};

	// } // namespace crypto

} // namespace _HF

#endif