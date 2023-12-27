#include "register_map.h"


int main() {
    using reg = power_register_set;

    /// Read from register field

    bool b = reg::MCUCR::BODS::read();

    /// Write to register field

    reg::MCUCR::IVSEL::write(1);

    /// When the value to be written is known at compile time, a templated form
    /// of the write function can be used to enable compile time checks

    reg::MCUCR::PUD::write<1>();    ///< Success
    // reg::MCUCR::PUD::write<2>(); ///< Error, bits written longer than field
}