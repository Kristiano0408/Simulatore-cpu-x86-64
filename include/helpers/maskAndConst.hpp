#ifndef MASK_AND_CONST_HPP
#define MASK_AND_CONST_HPP

#include <cstdint>
#include <cstddef>
#include <bit>
//defined constants
inline constexpr size_t CACHE_LINE_SIZE = 64; // Size of a cache line in bytes


namespace RexMask
{
    inline constexpr uint8_t REX_W = 0x08; // REX.W bit
    inline constexpr uint8_t REX_R = 0x04; // REX.R bit
    inline constexpr uint8_t REX_X = 0x02; // REX.X bit
    inline constexpr uint8_t REX_B = 0x01; // REX.B bit

    [[nodiscard]]  constexpr bool isREX_W(std::byte byte) 
    {
        return (static_cast<uint8_t>(byte) & REX_W) != 0;
    }

    [[nodiscard]]  constexpr bool isREX_R(std::byte byte) 
    {
        return (static_cast<uint8_t>(byte) & REX_R) != 0;
    }

    [[nodiscard]]  constexpr bool isREX_X(std::byte byte) 
    {
        return (static_cast<uint8_t>(byte) & REX_X) != 0;
    }

    [[nodiscard]]  constexpr bool isREX_B(std::byte byte) 
    {
        return (static_cast<uint8_t>(byte) & REX_B) != 0;
    }

}// namepsace RexMask

namespace ModRMMask
{
    inline constexpr uint8_t MOD_MASK = 0b11000000; // Mask for the MOD field (bits 6-7)
    inline constexpr uint8_t REG_MASK = 0b00111000; // Mask for the REG field (bits 3-5)
    inline constexpr uint8_t RM_MASK  = 0b00000111; // Mask for the R/M field (bits 0-2)

    inline constexpr uint8_t MOD_SHIFT = 6;
    inline constexpr uint8_t REG_SHIFT = 3;
    inline constexpr uint8_t RM_SHIFT  = 0;

    [[nodiscard]]  constexpr uint8_t extractMod(std::byte byte) 
    {
        return (static_cast<uint8_t>(byte) & MOD_MASK) >> MOD_SHIFT;
    }

    [[nodiscard]]  constexpr uint8_t extractReg(std::byte byte) 
    {
        return (static_cast<uint8_t>(byte) & REG_MASK) >> REG_SHIFT;
    }

    [[nodiscard]]  constexpr uint8_t extractRM(std::byte byte) 
    {
        return (static_cast<uint8_t>(byte) & RM_MASK) >> RM_SHIFT;
    }

} // namespace ModRMMask


namespace SIBMask
{
    inline constexpr uint8_t SCALE_MASK = 0b11000000; // Mask for the SCALE field (bits 6-7)
    inline constexpr uint8_t INDEX_MASK = 0b00111000; // Mask for the INDEX field (bits 3-5)
    inline constexpr uint8_t BASE_MASK  = 0b00000111; // Mask for the BASE field (bits 0-2)


    [[nodiscard]]  constexpr uint8_t extractScale(std::byte byte) 
    {
        return (static_cast<uint8_t>(byte) & SCALE_MASK) >> 6;
    }

    [[nodiscard]]  constexpr uint8_t extractIndex(std::byte byte) 
    {
        return (static_cast<uint8_t>(byte) & INDEX_MASK) >> 3;
    }

    [[nodiscard]]  constexpr uint8_t extractBase(std::byte byte) 
    {
        return (static_cast<uint8_t>(byte) & BASE_MASK);
    }

} // namespace SIBMask


namespace LegacyPrefixMask
{
    inline constexpr uint8_t OPERAND_SIZE_OVERRIDE = 0x66; // Operand-size override prefix
    inline constexpr uint8_t ADDRESS_SIZE_OVERRIDE = 0x67; // Address-size override prefix
    inline constexpr uint8_t LOCK_PREFIX           = 0xF0; // LOCK prefix

    [[nodiscard]]  constexpr bool isOperandSizeOverride(std::byte byte) 
    {
        return static_cast<uint8_t>(byte) == OPERAND_SIZE_OVERRIDE;
    }

    [[nodiscard]]  constexpr bool isAddressSizeOverride(std::byte byte) 
    {
        return static_cast<uint8_t>(byte) == ADDRESS_SIZE_OVERRIDE;
    }

    [[nodiscard]]  constexpr bool isLockPrefix(std::byte byte) 
    {
        return static_cast<uint8_t>(byte) == LOCK_PREFIX;
    }

} // namespace LegacyPrefixMask


namespace CacheMaskAndUtilities
{
    [[nodiscard]] constexpr uint8_t getOffsetBits()
    {
        return static_cast<uint8_t>(::std::countr_zero(CACHE_LINE_SIZE));
    }
    [[nodiscard]] constexpr uint8_t getSetIndexBits(uint32_t numset)
    {
        return static_cast<uint8_t>(::std::countr_zero(numset));
    }

    [[nodiscard]] constexpr uint64_t offsetMask(uint8_t offsetBits)
    {
        return ((1ULL << offsetBits) - 1);
    }
    [[nodiscard]]  constexpr uint64_t extractOffset(uint64_t address, uint8_t offsetBits) 
    {
        return address & offsetMask(offsetBits);
    }

    [[nodiscard]] constexpr uint64_t setIndexMask(uint8_t setIndexBits)
    {
        return ((1ULL << setIndexBits) - 1);
    }

    [[nodiscard]]  constexpr uint32_t extractSetIndex(uint64_t address, uint8_t offsetBits, uint8_t setIndexBits) 
    {
        return static_cast<uint32_t>((address >> offsetBits) & setIndexMask(setIndexBits));
    }

    [[nodiscard]]  constexpr uint64_t extractTag(uint64_t address, uint8_t offsetBits, uint8_t setIndexBits) 
    {
        return address >> (offsetBits + setIndexBits);
    }
    [[nodiscard]] constexpr uint64_t composeAddress(uint32_t numsets, uint32_t setIndex, uint64_t offset, uint64_t tag)
    {
        auto offsetBits = getOffsetBits();
        auto setIndexBits = getSetIndexBits(numsets);
        return ((tag << (offsetBits + setIndexBits)) | (setIndex << offsetBits) | offset);
    }
} // namespace CacheMaskAndUtilities

#endif // MASK_AND_CONST_HPP