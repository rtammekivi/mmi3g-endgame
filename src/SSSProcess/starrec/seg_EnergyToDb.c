/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "segment.h"

extern const int seg_db_table[17] __asm__("d_0817f970");

int seg_EnergyToDb(int energy)
{
    int n = 0;

    if (energy <= 0)
        return -10;
    while (energy > 15) {
        energy = (energy + 8) / 16;
        n++;
    }
    return n * seg_db_table[16] + seg_db_table[energy];
}
