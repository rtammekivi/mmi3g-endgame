/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "audiopp.h"

extern const char fmt_hex[] __asm__("s_083859d4");

static inline unsigned audiopp_getValue(struct cvc_event *ev, struct audiopp_param *p)
{
    unsigned value = 0;
    unsigned i;
    unsigned n;

    n = p->bytes;
    for (i = 0; i < n; i++)
        value |= ev->data[p->offsets[i]] << ((p->bytes - i - 1) * 8);
    return value;
}

void audiopp_cvc_callback(void *handle, struct cvc_event *ev)
{
    char buf[12];
    struct audiopp_param *p;
    unsigned value;
    unsigned i;
    unsigned n;
    unsigned v;
    unsigned char b;

    switch (ev->type) {
    case 2:
        audiopp_logic.f20 = 0;
        audiopp_logic.state = 5;
        break;
    case 13:
        if (audiopp_logic.state == 0)
            audiopp_logic.state = 1;
        break;
    case 12:
        if (audiopp_logic.state == 5)
            audiopp_logic.state = 0;
        break;
    case 14:
        if (audiopp_logic.state == 1)
            audiopp_logic.state = 2;
        break;
    case 15:
        if (audiopp_logic.state == 2 && cvc_command(handle, 15) == 2)
            audiopp_logic.state = 3;
        break;
    case 4:
    case 5:
        if (audiopp_logic.state == 3) {
            audiopp_logic.f20 = 1;
            audiopp_logic.state = 4;
        }
        break;
    case 6:
    case 7:
        audiopp_logic_notify(ev->type, handle, audiopp_logic.ctx, 0);
        break;
    case 10:
        if (audiopp_logic.busy == 2) {
            p = audiopp_logic.param;
            n = p->bytes;
            for (i = 0, value = 0; i < n; i++)
                value |= ev->data[p->offsets[i]] << ((p->bytes - i - 1) * 8);
            if (audiopp_logic.value != value) {
                for (i = 0; i < audiopp_logic.param->bytes; i++) {
                    b = audiopp_logic.value >> ((audiopp_logic.param->bytes - i - 1) << 3);
                    ev->data[audiopp_logic.param->offsets[i]] = b;
                }
                if (audiopp_logic.param->write(handle, ev->data, (unsigned char)ev->len) != 2)
                    audiopp_logic_notify(9, handle, audiopp_logic.ctx, 0);
            } else {
                audiopp_logic_notify(8, handle, audiopp_logic.ctx, 0);
            }
        } else if (audiopp_logic.busy == 3) {
            v = audiopp_getValue(ev, audiopp_logic.param);
            if (StarRec_PAL_sprintf(buf, fmt_hex, v) <= 0)
                audiopp_logic_notify(11, handle, audiopp_logic.ctx, 0);
            else
                audiopp_logic_notify(10, handle, audiopp_logic.ctx, buf);
        }
        break;
    case 8:
        if (audiopp_logic.busy == 2)
            audiopp_logic_notify(8, handle, audiopp_logic.ctx, 0);
        break;
    case 11:
        if (audiopp_logic.busy == 2)
            audiopp_logic_notify(9, handle, audiopp_logic.ctx, 0);
        else if (audiopp_logic.busy == 3)
            audiopp_logic_notify(11, handle, audiopp_logic.ctx, 0);
        break;
    case 9:
        if (audiopp_logic.busy == 2)
            audiopp_logic_notify(9, handle, audiopp_logic.ctx, 0);
        break;
    }
}
