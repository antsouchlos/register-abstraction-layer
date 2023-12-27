#pragma once


#include <cstdint>

#include "ral/RegisterField.h"


struct power_register_set {
    /// Register definition
    struct SMCR {
        ///< A variable with the name 'address' is required
        constexpr static uint8_t address = 0x53;

        using SE = ral::RegisterField<SMCR, 0, 1>;
        using S0 = ral::RegisterField<SMCR, 1, 1>;
        using S1 = ral::RegisterField<SMCR, 2, 1>;
        using S2 = ral::RegisterField<SMCR, 3, 1>;
    };

    struct MCUCR {
        constexpr static uint8_t address = 0x55;

        using IVCE  = ral::RegisterField<MCUCR, 0, 1>;
        using IVSEL = ral::RegisterField<MCUCR, 1, 1>;
        using PUD   = ral::RegisterField<MCUCR, 4, 1>;
        using BODSE = ral::RegisterField<MCUCR, 5, 1>;
        using BODS  = ral::RegisterField<MCUCR, 6, 1>;
    };

    struct PRR {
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
