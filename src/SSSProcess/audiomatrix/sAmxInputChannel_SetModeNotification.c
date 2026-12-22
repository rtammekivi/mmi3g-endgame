/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "../audiomatrix.h"

void internStarRec_PAL_free(void *p);
int sAmx_GetMatrixMode(struct AmxMatrix *m, const char *name, struct AmxMode **pp) __asm__("FUN_080f2ed0");

int sAmxInputChannel_SetModeNotification(struct AmxMatrix *m, struct AmxInChan *c, const unsigned char *name,
                                         unsigned int option) __asm__("FUN_080f3f7c");

extern char s_08171f54[], s_08172e00[], s_08172e4c[], s_08172e98[], s_08172ee0[], s_08172f2c[], s_08172f7c[],
    s_08172fc8[], s_08173018[], s_08173060[], s_081730bc[], s_08173110[];

int sAmxInputChannel_SetModeNotification(struct AmxMatrix *m, struct AmxInChan *c, const unsigned char *name,
                                         unsigned int option)
{
    int ret = 0;
    struct AmxMode *mode = 0;
    struct AmxMode *p;
    struct AmxModeNode *n;
    struct AmxLink *l;
    struct AmxLink *prev;
    struct AmxLink *item;

    if (m == 0) {
        CDC_ThrowMsg(0, s_08172e00, s_08171f54, 4301, 1, 1);
        ret = 1;
    } else if (c == 0) {
        CDC_ThrowMsg(0, s_08172e4c, s_08171f54, 4307, 1, 1);
        ret = 1;
    } else if (name == 0) {
        CDC_ThrowMsg(0, s_08172e98, s_08171f54, 4313, 1, 1);
        ret = 1;
    } else if (*name == 0) {
        CDC_ThrowMsg(0, s_08172ee0, s_08171f54, 4319, 1, 1);
        ret = 1;
    } else if (*name == '*' && option == 0) {
        CDC_ThrowMsg(0, s_08172f2c, s_08171f54, 4325, 1, 1);
        ret = 1;
    } else if (option > 1) {
        CDC_ThrowMsg(0, s_08172f7c, s_08171f54, 4331, 1, 1);
        ret = 1;
    } else {
        if (*name != '*') {
            ret = sAmx_GetMatrixMode(m, (const char *)name, &mode);
            if (ret != 0) {
                if (ret == 3) {
                    CDC_ThrowMsg(0, s_08172fc8, s_08171f54, 4348, 1, 1);
                } else {
                    CDC_ThrowMsg(0, s_08173018, s_08171f54, 4352, 1, 1);
                }
            }
        }
        if (ret == 0) {
            if (option == 0 && mode != 0) {
                n = mode->nodes;
                while (n != 0 && ret == 0) {
                    if (StarRec_PAL_strcmp(c->name, n->in) == 0) {
                        CDC_ThrowMsg(0, s_08173060, s_08171f54, 4373, 1, 1);
                        ret = 4;
                    } else
                        n = n->next;
                }
                if (ret == 0) {
                    l = mode->innotify;
                    while (l != 0) {
                        if (c == l->out) {
                            CDC_ThrowMsg(0, s_081730bc, s_08171f54, 4393, 1, 1);
                            ret = 4;
                        } else
                            l = l->next;
                    }
                    if (ret == 0) {
                        item = internStarRec_PAL_calloc(1, sizeof(struct AmxLink));
                        if (item == 0) {
                            CDC_ThrowMsg(0, s_08173110, s_08171f54, 4415, 1, 1);
                            ret = 6;
                        } else {
                            item->out = c;
                            if (mode->innotify == 0)
                                mode->innotify = item;
                            else {
                                item->next = mode->innotify;
                                mode->innotify = item;
                            }
                        }
                    }
                }
            } else {
                if (*name == '*')
                    p = m->modes;
                else
                    p = mode;
                while (p != 0) {
                    l = p->innotify;
                    prev = l;
                    while (l != 0) {
                        if (c == l->out) {
                            if (l == prev)
                                p->innotify = l->next;
                            else
                                prev->next = l->next;
                            internStarRec_PAL_free(l);
                            l = 0;
                        } else {
                            prev = l;
                            l = l->next;
                        }
                    }
                    if (*name == '*')
                        p = p->next;
                    else
                        p = 0;
                }
            }
        }
    }
    return ret;
}
