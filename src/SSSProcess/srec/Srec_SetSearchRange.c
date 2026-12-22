/* asmtree-cflags: -gcc=3.4 -O0 */
#include "srec.h"

void EncoderWbe11_1591(struct Segmenter *search, int from, int to) __asm__("FUN_080b26a0");
void Srec_SetSearchRange(struct Srec *srec, int from, int to) __asm__("FUN_080c02a0");

void Srec_SetSearchRange(struct Srec *srec, int from, int to)
{
    struct Segmenter *search = srec->search;

    EncoderWbe11_1591(search, from / 10, to / 10);
}
