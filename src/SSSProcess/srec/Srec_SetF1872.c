/* asmtree-cflags: -gcc=3.4 -O0 */
#include "srec.h"

void TtsTab_1595(struct SrecSearch *search, int value) __asm__("FUN_080b26e8");
void Srec_SetF1872(struct Srec *srec, int value) __asm__("FUN_080c0200");

void Srec_SetF1872(struct Srec *srec, int value)
{
    srec->f668 = value / 10;
    if (srec->session.running && value)
        srec->f668 = srec->f668 + srec->search->f64;
    TtsTab_1595(srec->search, srec->f668);
}
