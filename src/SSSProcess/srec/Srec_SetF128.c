/* asmtree-cflags: -gcc=3.4 -O0 */
#include "srec.h"

void Srec_SetF128(struct Srec *srec, struct SrecTriple value) __asm__("FUN_080c0e80");

void Srec_SetF128(struct Srec *srec, struct SrecTriple value)
{
    srec->f128 = value;
}
