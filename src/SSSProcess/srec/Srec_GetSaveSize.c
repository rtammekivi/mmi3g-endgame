/* asmtree-cflags: -gcc=3.4 -O0 */
#include "srec.h"

int DsrPhase_GetF4(struct SrecPhase *phase) __asm__("FUN_0810b4cc");
int DsrPhase_2524(struct SrecScores *scores) __asm__("FUN_0810b924");
unsigned int Srec_GetSaveSize(struct Srec *srec) __asm__("FUN_080b56a4");

unsigned int Srec_GetSaveSize(struct Srec *srec)
{
    int first = DsrPhase_GetF4(srec->phase);
    int second = DsrPhase_2524(srec->phase2);

    return (first + second) * 4 + 96;
}
