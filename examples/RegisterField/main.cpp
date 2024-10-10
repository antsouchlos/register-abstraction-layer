// STL includes
#include <cstdint>

// RAL includes
#include "ral/RegisterField.h"


//
//
// Register map
//
//


struct power_register_set {
    struct SMCR : public ral::RegisterBase<SMCR, uint8_t> {
        constexpr static uint8_t address = 0x53;

        using SE = ral::RegisterField<SMCR, 0, 1>;
        using S0 = ral::RegisterField<SMCR, 1, 1>;
        using S1 = ral::RegisterField<SMCR, 2, 1>;
        using S2 = ral::RegisterField<SMCR, 3, 1>;
    };

    struct MCUCR : public ral::RegisterBase<MCUCR, uint8_t> {
        constexpr static uint8_t address = 0x55;

        using IVCE  = ral::RegisterField<MCUCR, 0, 1>;
        using IVSEL = ral::RegisterField<MCUCR, 1, 1>;
        using PUD   = ral::RegisterField<MCUCR, 4, 1>;
        using BODSE = ral::RegisterField<MCUCR, 5, 1>;
        using BODS  = ral::RegisterField<MCUCR, 6, 1>;
    };

    struct PRR : public ral::RegisterBase<PRR, uint8_t> {
        constexpr static uint8_t address = 0x64;

        using PRADC   = ral::RegisterField<PRR, 0, 1>;
        using PRUSART = ral::RegisterField<PRR, 1, 1>;
        using PRSPI   = ral::RegisterField<PRR, 2, 1>;
        using PRTIM1  = ral::RegisterField<PRR, 3, 1>;
        using PRTIM0  = ral::RegisterField<PRR, 5, 1>;
        using PRTIM2  = ral::RegisterField<PRR, 6, 1>;
        using PRTWI   = ral::RegisterField<PRR, 7, 1>;
    };
};


//
//
// User code
//
//


int main() {
    using reg = power_register_set;

    /// Read from or write to entire registers

    [[maybe_unused]] uint8_t mcucr = reg::MCUCR::read();

    reg::MCUCR::write(0xfa);

    /// Read from or write to register field

    [[maybe_unused]] bool b = reg::MCUCR::BODS::read();

    reg::MCUCR::IVSEL::write(1);

    reg::MCUCR::PUD::write<1>(); ///< When the value is konwn at compile time, a
                                 ///< template form of the write function can be
                                 ///< used to enable length checcking
}
