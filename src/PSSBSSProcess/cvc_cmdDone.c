/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
#include "cvc.h"
#include "byteorder.h"

void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

void cvc_cmdDone(struct cvc_req *r)
{
    if (r->req->f30 == 0xff && r->req->opcode == 0xfc00 && le16_get(r->req->buf + 1) == 2)
        internStarRec_PAL_free(r->req->buf);
}

void cvc_nop(void) __asm__("FUN_08200a94");

void cvc_nop(void)
{
}
