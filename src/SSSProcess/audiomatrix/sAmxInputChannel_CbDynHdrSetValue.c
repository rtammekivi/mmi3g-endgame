/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "../audiomatrix.h"

int StarRec_PAL_strlen(const char *s);
char *StarRec_PAL_strcpy(char *d, const char *s);
void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n);
int sAmx_DynHeaderCheckValueDef(int id, int type) __asm__("FUN_080f3404");
int sAmx_MsgFree(struct AmxMatrix *m, char *body) __asm__("FUN_080f320c");
int sAmxInputChannel_MsgAlloc(struct AmxInChan *c, int type, AmxReleaseFn release, void *arg, char **body,
                              unsigned int len) __asm__("FUN_080f42d8");

int sAmxInputChannel_CbDynHdrSetValue(void *channel, char **msg, int id, unsigned int type,
                                      union AmxValue value) __asm__("FUN_080f4650");

extern char s_08171f54[], s_081732e8[], s_0817332c[], s_08173374[], s_081733c0[], s_0817340c[], s_08173458[],
    s_081734a0[], s_081734dc[], s_0817351c[], s_0817356c[];

int sAmxInputChannel_CbDynHdrSetValue(void *channel, char **msg, int id, unsigned int type, union AmxValue value)
{
    int ret = 0;
    char *body = 0;
    struct AmxInChan *c;
    char *hdr;
    unsigned int size = 0;
    unsigned int avail = 0;
    unsigned int need = 0;
    struct AmxMsg *m;
    struct AmxMsg *n;
    char *next;
    char *entry;
    char *p;

    c = channel;
    if (c == 0) {
        CDC_ThrowMsg(0, s_081732e8, s_08171f54, 5629, 1, 1);
        ret = 1;
    } else if (msg == 0) {
        CDC_ThrowMsg(0, s_0817332c, s_08171f54, 5635, 1, 1);
        ret = 1;
    } else if (*msg == 0) {
        CDC_ThrowMsg(0, s_08173374, s_08171f54, 5641, 1, 1);
        ret = 1;
    } else {
        ret = sAmx_DynHeaderCheckValueDef(id, type);
        if (ret != 0) {
            CDC_ThrowMsg(0, s_081733c0, s_08171f54, 5654, 1, 1);
        } else {
            switch (type) {
            case 1:
                size = 4;
                break;
            case 2:
                size = 4;
                break;
            case 3:
                if (value.s == 0) {
                    CDC_ThrowMsg(0, s_0817340c, s_08171f54, 5675, 1, 1);
                    ret = 1;
                } else
                    size = StarRec_PAL_strlen(value.s) + 1;
                break;
            default:
                CDC_ThrowMsg(0, s_08173458, s_08171f54, 5685, 1, 1);
                ret = 1;
                break;
            }
            if (ret == 0) {
                if (size == 0) {
                    CDC_ThrowMsg(0, s_081734a0, s_08171f54, 5697, 1, 1);
                    ret = 2;
                } else if (size > 255) {
                    CDC_ThrowMsg(0, s_081734a0, s_08171f54, 5703, 1, 1);
                    ret = 2;
                } else {
                    if (StarRec_PAL_MutexWait(c->matrix->mutex) != 0)
                        ret = 2;
                    else {
                        m = (struct AmxMsg *)*msg - 1;
                        hdr = (char *)m - m->prefix;
                        if (m->state != 1) {
                            CDC_ThrowMsg(0, s_081734dc, s_08171f54, 5733, 1, 1);
                            ret = 2;
                        } else {
                            need = size + 3;
                            avail = m->prefix - m->used;
                            if (need > avail) {
                                c->prefix += need - avail;
                                ret = sAmxInputChannel_MsgAlloc(c, m->type, m->release, m->arg, &body, m->len);
                                if (ret != 0) {
                                    CDC_ThrowMsg(0, s_0817351c, s_08171f54, 5764, 1, 1);
                                } else {
                                    next = body;
                                    n = (struct AmxMsg *)next - 1;
                                    StarRec_PAL_memcpy(n, m, m->len + sizeof(struct AmxMsg));
                                    n->prefix = c->prefix;
                                    if (m->used != 0)
                                        StarRec_PAL_memcpy((char *)n - n->prefix, hdr, m->used);
                                    m->release = 0;
                                    ret = sAmx_MsgFree(c->matrix, *msg);
                                    if (ret != 0) {
                                        CDC_ThrowMsg(0, s_0817356c, s_08171f54, 5797, 1, 1);
                                    } else {
                                        m = n;
                                        avail = m->prefix - m->used;
                                        *msg = next;
                                    }
                                }
                            }
                        }
                        if (StarRec_PAL_MutexSignal(c->matrix->mutex) != 0)
                            ret = 2;
                        if (ret == 0) {
                            entry = (char *)m - avail;
                            *entry = id;
                            entry++;
                            *entry = type;
                            entry++;
                            *entry = size;
                            p = entry + 1;
                            switch (type) {
                            case 1:
                                StarRec_PAL_memcpy(p, &value, size);
                                break;
                            case 2:
                                StarRec_PAL_memcpy(p, &value, size);
                                break;
                            case 3:
                                StarRec_PAL_strcpy(p, value.s);
                                break;
                            default:
                                CDC_ThrowMsg(0, s_08173458, s_08171f54, 5863, 1, 1);
                                ret = 1;
                                break;
                            }
                            m->used += need;
                        }
                    }
                }
            }
        }
    }
    return ret;
}
