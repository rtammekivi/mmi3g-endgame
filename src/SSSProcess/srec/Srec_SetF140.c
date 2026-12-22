/* asmtree-cflags: -gcc=3.4 -O0 */
#include "srec.h"

void Srec_SetF140(struct Srec *srec, struct SrecTriple value) __asm__("FUN_080c0eba");

void Srec_SetF140(struct Srec *srec, struct SrecTriple value)
{
    srec->f140 = value;
}
