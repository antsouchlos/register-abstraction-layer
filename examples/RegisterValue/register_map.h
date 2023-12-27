#pragma once


#include <stdio.h>

#include "ral/RegisterValue.h"


struct power_register_set {
    /// Register definition
    struct SMCR {
        ///< A variable with the name 'address' is required
        constexpr static uint8_t address = 0x53;

        using SE = ral::RegisterValue<SMCR, 0, 1>;
        using S0 = ral::RegisterValue<SMCR, 1, 1>;
        using S1 = ral::RegisterValue<SMCR, 2, 1>;
        using S2 = ral::RegisterValue<SMCR, 3, 1>;
    };

    struct MCUCR {
        constexpr static uint8_t address = 0x55;

        using IVCE  = ral::RegisterValue<MCUCR, 0, 1>;
        using IVSEL = ral::RegisterValue<MCUCR, 1, 1>;
        using PUD   = ral::RegisterValue<MCUCR, 4, 1>;
        using BODSE = ral::RegisterValue<MCUCR, 5, 1>;
        using BODS  = ral::RegisterValue<MCUCR, 6, 1>;
    };

    struct PRR {
        constexpr static uint8_t address = 0x64;

        using PRADC   = ral::RegisterValue<PRR, 0, 1>;
        using PRUSART = ral::RegisterValue<PRR, 1, 1>;
        using PRSPI   = ral::RegisterValue<PRR, 2, 1>;
        using PRTIM1  = ral::RegisterValue<PRR, 3, 1>;
        using PRTIM0  = ral::RegisterValue<PRR, 5, 1>;
        using PRTIM2  = ral::RegisterValue<PRR, 6, 1>;
        using PRTWI   = ral::RegisterValue<PRR, 7, 1>;
    };
};
