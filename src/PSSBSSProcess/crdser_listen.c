/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "crdser.h"

#define CRDSER_SDP_ATTRS ((void *)0x083b7408)
#define CRDSER_SDP_CH (*(unsigned char *)0x083b7405)

int crdser_listen(struct crdser *s) __asm__("FUN_082121f8");

int crdser_listen(struct crdser *s)
{
    int ret = 0;
    int ok;

    if (s == 0)
        return 3;
    if (s->fa0 != 0 || btport_listen(s->port, &crdser_flag) != 0) {
        ret = 5;
        goto out;
    }
    if (++crdser_refs == 1) {
        unsigned char ch = crdser_flag;
        ok = 1;
        crdser_secReg.cb = bt_chConnEvent;
        crdser_secReg.ch = ch;
        crdser_secReg.flags = 1;
        if (bt_secRegister(&crdser_secReg) != 0)
            ok = 0;
        else
            crdser_moduleSetCtx(&crdser_secReg, crdser_ctx);
        if (ok) {
            unsigned char ch2 = crdser_flag;
            crdser_sdpRec.nattr = 3;
            crdser_sdpRec.attrs = CRDSER_SDP_ATTRS;
            crdser_sdpRec.f10 = 0;
            CRDSER_SDP_CH = ch2;
            if (sppch_sdpAdd(&crdser_sdpRec) == 0)
                goto done;
        }
        ret = 5;
    }
done:
    s->fa0 = 1;
out:
    return ret;
}
