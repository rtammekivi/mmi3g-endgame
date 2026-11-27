/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

int RcssMsgSend_SmsDelete(struct RcssSrv *s, int *index, int status) __asm__("FUN_08112484");
int RcssMsgSend_SmsDeleteByState(struct RcssSrv *s, int *status) __asm__("FUN_08112638");

int RcssMsgSend_SmsDeleteByState(struct RcssSrv *s, int *status)
{
    return RcssMsgSend_SmsDelete(s, 0, *status);
}
