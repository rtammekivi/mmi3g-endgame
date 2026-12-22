/* asmtree-cflags: -gcc=3.4 -O0 */
#include "srec.h"

int Srec_SetFrame(struct Srec *srec, short *frame, short size) __asm__("FUN_080b7414");

int Srec_SetFrame(struct Srec *srec, short *frame, short size)
{
    int error = 0;

    if (!srec || !frame)
        error = 1;
    else if (size != srec->frameSize)
        error = 2;
    else
        srec->frame = frame;
    return error;
}
