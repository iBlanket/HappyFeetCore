#ifndef _HF_CRYPTO_NON_CRYPTOGRAPHIC_HASH_H
#define _HF_CRYPTO_NON_CRYPTOGRAPHIC_HASH_H

#include "HF/String/BaseAscii.h"
#include "HF/String/BaseLiteral.h"
#include "HF/Hash/GrapeHashProvider.h"
#include "HF/Hash/DjbHashProvider.h"
#include "HF/Hash/FnvHashProvider.h"
#include "HF/Hash/SdbmHashProvider.h"

namespace _HF {

	namespace crypto {

		//
		// DefaultHashProvider
		//
		using DefaultHashProvider = CGrapeHashProvider;

		//
		// HashValueType
		//
		using HashValueType = USize;

		//
		// CHash
		//
		template<class _T>
		class CHash {
		public:

			//
			// BufferType
			//
			using ItemType = _T;

			//
			// CHash::CHash
			//
			constexpr CHash() noexcept = default;

			//
			// CHash::CHash
			//
			constexpr CHash(const ItemType& Value) {
				Append(Value);
			}

			//
			// CHash::Append
			//
			constexpr HashValueType Append(const ItemType& Value) {
				return m_Value.Append(Value);
			}

			//
			// CHash::GetValue
			//
			constexpr HashValueType GetValue() const noexcept {
				return m_Value.GetValue();
			}

		private:
			DefaultHashProvider m_Value{ };
		};

		//
		// CHash<SimpleBufferType>
		//
		template<SimpleBufferType _BufferType>
		class CHash<_BufferType> {
		public:

			//
			// BufferType
			//
			using BufferType = _BufferType;

			//
			// ItemType
			//
			using ItemType = BufferType::ItemType;

			//
			// ItemHashType
			//
			using ItemHashType = CHash<ItemType>;

			//
			// CHash::CHash
			//
			constexpr CHash() noexcept = default;

			//
			// CHash::CHash
			//
			constexpr CHash(const BufferType& Value) {
				Append(Value);
			}

			//
			// CHash::Append
			//
			constexpr HashValueType Append(const BufferType& Value) {
				for(USize i = 0; ; ++i) {
					typename BufferType::ItemTypePtr Current = Value.GetAt(i);
					if(!Current) {
						break;
					}
					m_Value.Append(*Current);
				}
				return m_Value.GetValue();
			}

			//
			// CHash::GetValue
			//
			constexpr HashValueType GetValue() const noexcept {
				return m_Value.GetValue();
			}

		private:

			CHash<ItemType> m_Value{};
		};
		
	// } // namespace crypto

	//
	// GetHash
	//
	template<class _T>
	constexpr inline crypto::HashValueType GetHash(const _T& Data) noexcept {
		return crypto::CHash<_T>(Data).GetValue();
	}

	//
	// GetHash
	//
	template<class _T>
	constexpr inline crypto::HashValueType GetHash(const _T* Data) noexcept {
		if (!Data) {
			return 0;
		}
		return GetHash<cpp::RemovePointer<_T>>(*Data);
	}

} // namespace _HF

#endif