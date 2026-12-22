/* asmtree-cflags: -gcc=3.4 -O0 */
#include "srec.h"

void Srec_SetF1060(struct Srec *srec, int value) __asm__("FUN_080c01b8");

void Srec_SetF1060(struct Srec *srec, int value)
{
    struct Segmenter *search = srec->search;

    if (search)
        search->f108[0] = 600 / (value + 1);
}
