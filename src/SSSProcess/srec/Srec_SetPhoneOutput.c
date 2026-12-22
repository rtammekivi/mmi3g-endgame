/* asmtree-cflags: -gcc=3.4 -O0 */
#include "srec.h"

void Srec_SetPhoneOutput(struct SrecSession *session, struct SrecOutput output) __asm__("FUN_080c0eba");

void Srec_SetPhoneOutput(struct SrecSession *session, struct SrecOutput output)
{
    session->phones = output;
}
