/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "../audiomatrix.h"

int sAmx_DynHeaderCheckValueDef(int id, int type) __asm__("FUN_080f3404");

int sAmxOutputChannel_CbDynHdrGetValue(struct AmxOutChan *c, char *msg, int id, unsigned int type,
                                       union AmxValue *value) __asm__("FUN_080f4f04");

extern char s_08171f54[], s_08173e04[], s_08173e48[], s_08173e90[], s_08173edc[], s_08173f24[], s_08173f78[],
    s_08173fbc[], s_08173ff8[];

int sAmxOutputChannel_CbDynHdrGetValue(struct AmxOutChan *c, char *msg, int id, unsigned int type,
                                       union AmxValue *value)
{
    int ret = 0;
    unsigned int pos = 0;
    struct AmxMsg *m;
    unsigned char *p;
    unsigned char *data;

    if (c == 0) {
        CDC_ThrowMsg(0, s_08173e04, s_08171f54, 6618, 1, 1);
        ret = 1;
    } else if (msg == 0) {
        CDC_ThrowMsg(0, s_08173e48, s_08171f54, 6624, 1, 1);
        ret = 1;
    } else {
        ret = sAmx_DynHeaderCheckValueDef(id, type);
        if (ret != 0) {
            CDC_ThrowMsg(0, s_08173e90, s_08171f54, 6637, 1, 1);
        } else {
            m = (struct AmxMsg *)msg - 1;
            if (m->prefix == 0) {
                CDC_ThrowMsg(0, s_08173edc, s_08171f54, 6653, 0, 0);
                ret = 3;
            } else if (m->used == 0) {
                CDC_ThrowMsg(0, s_08173f24, s_08171f54, 6660, 0, 0);
                ret = 3;
            } else {
                p = (unsigned char *)m - m->prefix;
                if (p[2] + 3 > m->used) {
                    CDC_ThrowMsg(0, s_08173f78, s_08171f54, 6672, 1, 1);
                }
                ret = 3;
                while (pos < m->used && ret == 3) {
                    data = p + 3;
                    if (id == p[0]) {
                        if (type != p[1]) {
                            CDC_ThrowMsg(0, s_08173fbc, s_08171f54, 6693, 1, 1);
                            ret = 2;
                        } else {
                            ret = 0;
                            switch (type) {
                            case 1:
                                value->i = *(signed char *)data;
                                break;
                            case 2:
                                value->i = *(signed char *)data;
                                break;
                            case 3:
                                value->s = (char *)data;
                                break;
                            default:
                                CDC_ThrowMsg(0, s_08173ff8, s_08171f54, 6718, 1, 1);
                                ret = 1;
                                break;
                            }
                        }
                    } else {
                        pos += p[2] + 3;
                        p = data + p[2];
                    }
                }
            }
        }
    }
    return ret;
}
