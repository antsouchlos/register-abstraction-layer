#pragma once


#include <cstdint>
#include <type_traits>

#include "ral/detail/const_util.h"


namespace ral {


//
//
// class RegisterBase
//
//


template <typename reg_t, typename raw_access_t>
class RegisterBase {
public:
    static void write(raw_access_t value) {
        *reinterpret_cast<volatile raw_access_t*>(reg_t::address) = value;
    }

    static raw_access_t read() {
        return *reinterpret_cast<volatile raw_access_t*>(reg_t::address);
    }
};


//
//
// class RegisterField
//
//


template <typename t_register, uint8_t t_start_bit, uint8_t t_length>
class RegisterField {

    template <typename enum_t, class, typename... register_vals_t>
    friend class RegisterFieldEnumConcat_impl;

protected:
    constexpr static uint8_t start_bit = t_start_bit;
    constexpr static uint8_t length    = t_length;

    using uint_t =
        typename ral_detail::required_int_t<t_length + t_start_bit>::type;

    static volatile uint_t* get_addr_ptr() {
        return reinterpret_cast<volatile uint_t*>(t_register::address);
    }

public:
    template <uint_t t_value>
    static void write() {
        static_assert(ral_detail::has_no_more_bits<t_value, t_length>::value,
                      "More bits written to register value then it is long");

        write(static_cast<uint_t>(t_value));
    }

    static void write(uint_t value) {
        constexpr static auto mask = static_cast<uint_t>(
            ~(ral_detail::get_bitmask_ones<uint_t, t_length>::value
              << t_start_bit));

        uint_t data = *get_addr_ptr();
        data        = data & mask;
        data        = data | (value << t_start_bit);

        *get_addr_ptr() = data;
    }

    static uint_t read() {
        constexpr auto mask = static_cast<uint_t>(
            ral_detail::get_bitmask_ones<uint_t, t_length>::value
            << t_start_bit);

        uint_t data = *get_addr_ptr();
        data        = (data & mask) >> t_start_bit;

        return data;
    }
};


//
//
// class RegisterFieldEnum
//
//


template <typename t_register, uint8_t t_start_bit, uint8_t t_length,
          typename enum_t>
class RegisterFieldEnum : RegisterField<t_register, t_start_bit, t_length> {

    using base = RegisterField<t_register, t_start_bit, t_length>;

public:
    static void write(enum_t value) {
        base::write(static_cast<typename base::uint_t>(value));
    }

    static enum_t read() {
        return static_cast<enum_t>(base::read());
    }
};


//
//
// class RegisterFieldEnumConcat
//
//


template <typename T>
struct is_reg_val : std::false_type {};

template <typename t_register, uint8_t t_start_bit, uint8_t t_length>
struct is_reg_val<RegisterField<t_register, t_start_bit, t_length>>
    : std::true_type {};


template <typename enum_t, class, typename... register_vals_t>
class RegisterFieldEnumConcat_impl {
    constexpr static uintmax_t get_val_length() {
        return (register_vals_t::length + ...);
    }

    using uint_t = typename ral_detail::required_int_t<get_val_length()>::type;

public:
    template <enum_t t_value>
    static void write() {
        static_assert(ral_detail::has_no_more_bits<static_cast<uint_t>(t_value),
                                                   get_val_length()>::value,
                      "More bits written to register value then it is long");

        write(t_value);
    }

    static void write(enum_t value) {
        auto int_value = static_cast<uint_t>(value);

        (write_val<register_vals_t>(int_value), ...);
    }

    static enum_t read() {
        uint_t int_result  = 0;
        uint_t total_shift = 0;

        (read_val<register_vals_t>(int_result, total_shift), ...);

        return static_cast<enum_t>(int_result);
    }

private:
    template <typename register_val_t>
    static void write_val(uint_t& int_value) {
        uint_t temp = int_value;
        int_value   = int_value >> register_val_t::length;

        constexpr uint_t mask =
            ral_detail::get_bitmask_ones<uint_t, register_val_t::length>::value;

        register_val_t::write(temp & mask);
    }

    template <typename register_val_t>
    static void read_val(uint_t& int_value, uint_t& total_shift) {
        uint_t temp = register_val_t::read();
        int_value   = int_value + (temp << total_shift);

        total_shift += register_val_t::length;
    }
};


template <typename enum_t, typename... register_vals_t>
using RegisterFieldEnumConcat = RegisterFieldEnumConcat_impl<
    enum_t,
    typename std::enable_if<((is_reg_val<register_vals_t>::value) &&
                             ...)>::type,
    register_vals_t...>;


} // namespace ral
