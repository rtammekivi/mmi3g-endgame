/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btser.h"

int btser_listen(struct btser *s) __asm__("FUN_0820c1ec");

int btser_listen(struct btser *s)
{
    int ret = 0;
    int ok;

    if (s == 0)
        return 3;
    if (s->fa0 != 0 || btport_listen(s->port, &btser_flag) != 0)
        ret = 5;
    else {
        if (++btser_refs == 1) {
            unsigned char ch = btser_flag;
            ok = 1;
            btser_secReg.cb = bt_chConnEvent;
            btser_secReg.ch = ch;
            btser_secReg.flags = 7;
            if (bt_secRegister(&btser_secReg) != 0)
                ok = 0;
            else
                btser_moduleSetCtx(&btser_secReg, btser_ctx);
            if (ok) {
                unsigned char ch2 = btser_flag;
                btser_sdpRec.nattr = 3;
                btser_sdpRec.attrs = btser_sdpAttrs;
                btser_sdpRec.f10 = 0;
                btser_sdpChannel = ch2;
                if (sppch_sdpAdd(&btser_sdpRec) != 0)
                    ret = 5;
            } else
                ret = 5;
        }
        s->fa0 = 1;
    }
    return ret;
}
