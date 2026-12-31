#ifndef _HF_CRYPTO_NON_CRYPTOGRAPHIC_DJB_HASH_PROVIDER_H
#define _HF_CRYPTO_NON_CRYPTOGRAPHIC_DJB_HASH_PROVIDER_H

#include "HF/Cpp/Traits/CoreTraits.h"

#include "HF/String/BaseAscii.h"

namespace _HF {

	//namespace crypto {

		//
		// CDjbHashProvider
		//
		class CDjbHashProvider {
		public:

			//
			// CDjbHashProvider::CDjbHashProvider
			//
			constexpr CDjbHashProvider() noexcept = default;

			//
			// CDjbHashProvider::Append
			//  <_T> - Type of character
			//
			template<cpp::IntegralPrimitiveType _T>
			inline constexpr UDword Append(const _T& Item) noexcept {
				m_Hash = ((m_Hash << 0x05) + m_Hash) + UDword(Item);
				return m_Hash;
			}

			//
			// CDjbHashProvider::Value
			//
			inline constexpr UDword GetValue() const noexcept {
				if (m_Hash == 0x1505) {
					return 0;
				}
				return m_Hash;
			}

		protected:
			UDword m_Hash{ 0x1505 };
		};

	// } // namespace crypto

} // namespace _HF

#endif