/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obcli.h"

int sdp_parse(struct obcli_sdp *s) __asm__("FUN_081f7f48");
int obcli_sdpResult(struct obcli *c, struct obcli_sdp *s) __asm__("FUN_08225dac");

int obcli_sdpResult(struct obcli *c, struct obcli_sdp *s)
{
    int ret = 1;

    if (s->state == 4) {
        s->f2c = 3;
        ret = sdp_parse(s);
        if (ret == 0) {
            if (s->type != 1 || s->len != 1)
                ret = 1;
            else {
                c->chan = *s->val;
                c->found = 1;
            }
        }
    }
    if (ret == 24) {
        s->f2e = 2;
        return ret;
    }
    s->state = 4;
    s->f2e = 0;
    if (c->found != 0)
        return 0;
    return ret;
}
