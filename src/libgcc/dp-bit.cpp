#include "common.h"

INCLUDE_ASM("libgcc/dp-bit", __pack_d);

INCLUDE_ASM("libgcc/dp-bit", __unpack_d);

INCLUDE_ASM("libgcc/dp-bit", _fpadd_parts);

INCLUDE_ASM("libgcc/dp-bit", dpadd);

INCLUDE_ASM("libgcc/dp-bit", dpsub);

INCLUDE_ASM("libgcc/dp-bit", dpmul);

INCLUDE_ASM("libgcc/dp-bit", dpdiv);

INCLUDE_ASM("libgcc/dp-bit", __fpcmp_parts_d);

INCLUDE_ASM("libgcc/dp-bit", dpcmp);

INCLUDE_ASM("libgcc/dp-bit", litodp);

INCLUDE_ASM("libgcc/dp-bit", dptoli);

INCLUDE_ASM("libgcc/dp-bit", dptoul);

INCLUDE_ASM("libgcc/dp-bit", __negdf2);

INCLUDE_ASM("libgcc/dp-bit", __make_dp);

INCLUDE_ASM("libgcc/dp-bit", dptofp);
