#ifndef MICROSTD_MCU_REG_H
#define MICROSTD_MCU_REG_H

#include "microstd/concepts.h"
#include "microstd/int_types.h"

namespace microstd::mcu {

/**
 * @brief Concept for types representing a single bit.
 */
template <typename T>
concept is_any_register_bit = requires {
    typename T::register_t;
    T::bit;
    T::writable;
    T::readable;
    T::address;

    { T::address } -> similar_as<uint32_t>;
    { T::bit } -> similar_as<uint8_t>;
    { T::writable } -> similar_as<bool>;
    { T::readable } -> similar_as<bool>;

    T::set();
    T::unset();
};

/**
 * @brief Concept for a register bit with a specific address.
 */
template <typename T, uint32_t Addr>
concept is_register_bit = is_any_register_bit<T> && T::address == Addr;

/**
 * @brief Compile-time representation of a hardware register.
 *
 * Provides read/write access and bit manipulation for registers
 * mapped at a specific address.
 *
 * @tparam Addr  Memory address of the register
 * @tparam Read  Whether the register is readable
 * @tparam Write Whether the register is writable
 * @tparam Data  Data type of the register
 */
template <uint32_t Addr, bool Read, bool Write, typename Data> struct RegisterBase {
    using data_t                      = Data; /**< Underlying data type */
    static constexpr uint32_t address = Addr; /**< Register memory address */

    /**
     * @brief Representation of a single bit in the register.
     *
     * @tparam BitNum Bit position
     * @tparam BitWrite Whether the bit is writable
     * @tparam BitRead  Whether the bit is readable
     */
    template <uint8_t BitNum, bool BitWrite, bool BitRead> struct BaseBit {
        using register_t = RegisterBase; /**< Parent register type */

        static constexpr uint32_t address = Addr; /**< Register address */
        static constexpr uint8_t bit      = 1 << BitNum; /**< Bit mask */
        static constexpr bool writable    = BitWrite; /**< Writable flag */
        static constexpr bool readable    = BitRead; /**< Readable flag */

        /** @brief Set this bit in the register */
        static void set() { register_t::set_bits<BaseBit>(); }

        /** @brief Clear this bit in the register */
        static void unset() { register_t::unset_bits<BaseBit>(); }
    };

    /** @brief Read-only bit alias */
    template <uint8_t BitNum> using RBit = BaseBit<BitNum, false, true>;

    /** @brief Write-only bit alias */
    template <uint8_t BitNum> using WBit = BaseBit<BitNum, true, false>;

    /** @brief Read/write bit alias */
    template <uint8_t BitNum> using Bit = BaseBit<BitNum, true, true>;

    /**
     * @brief Check if the register contains specified bit.
     *
     * @tparam T Bit
     * @return true if T is a bit of this register
     */
    template <typename T> static consteval bool contains() { return is_register_bit<T, address>; }

    /**
     * @brief Read the register value.
     * @return Current register value
     */
    static data_t read()
        requires(Read)
    {
        return *get_ptr();
    }

    /**
     * @brief Write a value to the register.
     * @param data Value to write
     */
    static void write(data_t data)
        requires(Write)
    {
        *get_ptr() = data;
    }

    /**
     * @brief Write a combination of bits to the register.
     */
    template <is_register_bit<address>... Bs>
    static void write()
        requires(Write && sizeof...(Bs) > 0 && (Bs::writable && ...))
    {
        *get_ptr() = (Bs::bit | ...);
    }

    /**
     * @brief Set specific bits in the register.
     */
    template <is_register_bit<address>... Bs>
    static void set_bits()
        requires(Write && sizeof...(Bs) > 0 && (Bs::writable && ...))
    {
        *get_ptr() |= (Bs::bit | ...);
    }

    /**
     * @brief Clear specific bits in the register.
     */
    template <is_register_bit<address>... Bs>
    static void unset_bits()
        requires(Write && sizeof...(Bs) > 0 && (Bs::writable && ...))
    {
        *get_ptr() &= ~(Bs::bit | ...);
    }

    /**
     * @brief Toggle specific bits in the register.
     */
    template <is_register_bit<address>... Bs>
    static void switch_bits()
        requires(Write && sizeof...(Bs) > 0 && (Bs::writable && ...))
    {
        *get_ptr() ^= (Bs::bit | ...);
    }

    /**
     * @brief Get a pointer to the register.
     * @return Pointer to the register
     */
    static volatile data_t* get_ptr() { return reinterpret_cast<volatile data_t*>(address); }
};

/**
 * @brief Alias for a write-only register.
 *
 * @tparam Addr  Register memory address
 * @tparam Data  Register data type
 */
template <uint32_t Addr, typename Data> using WriteRegister = RegisterBase<Addr, false, true, Data>;

/**
 * @brief Alias for a read-only register.
 *
 * @tparam Addr  Register memory address
 * @tparam Data  Register data type
 */
template <uint32_t Addr, typename Data> using ReadRegister = RegisterBase<Addr, true, false, Data>;

/**
 * @brief Alias for a read/write register.
 *
 * @tparam Addr  Register memory address
 * @tparam Data  Register data type
 */
template <uint32_t Addr, typename Data> using Register = RegisterBase<Addr, true, true, Data>;

/**
 * @brief Concept for a valid register type.
 */
template <typename T>
concept is_register = requires {
    T::address;
    typename T::data_t;

    { T::address } -> similar_as<uint32_t>;
    { T::get_ptr() } -> same_as<volatile typename T::data_t*>;
};

/**
 * @brief Concept for a writable register.
 */
template <typename T>
concept is_writable_register = requires(T::data_t data) {
    requires is_register<T>;

    { T::write(data) } -> same_as<void>;
};

/**
 * @brief Concept for a readable register.
 */
template <typename T>
concept is_readable_register = requires {
    requires is_register<T>;

    { T::read() } -> same_as<typename T::data_t>;
};

/**
 * @brief Concept for a normal register that is both readable and writable.
 */
template <typename T>
concept is_normal_register = is_readable_register<T> && is_writable_register<T>;

/**
 * @brief Concept for a normal register with a specific data type.
 *
 * @tparam T Register type
 * @tparam Data Expected data type
 */
template <typename T, typename Data>
concept is_data_register = requires {
    requires is_normal_register<T>;

    requires same_as<typename T::data_t, Data>;
};
}

#endif
