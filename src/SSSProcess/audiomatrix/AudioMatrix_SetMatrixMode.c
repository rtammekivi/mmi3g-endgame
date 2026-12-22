/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "../audiomatrix.h"

int StarRec_PAL_SemaWait(void *s);
int StarRec_PAL_SemaSignal(void *s);
void *MemMgr_Calloc(void *mm, unsigned int size, int flags);
void MemMgr_Free__(void *mm, void *pp);
int sAmx_CallModeSwitchCbs(struct AmxMatrix *m, const char *name, unsigned int type) __asm__("FUN_080f29d4");
int sAmx_MarkModeChannels(struct AmxMatrix *m, struct AmxMode *mode, unsigned int option) __asm__("FUN_080f2c98");
int sAmx_GetMatrixMode(struct AmxMatrix *m, const char *name, struct AmxMode **pp) __asm__("FUN_080f2ed0");
int sAmx_CheckMatrixModeOverlap(struct AmxMatrix *m, const char *name) __asm__("FUN_080f2fcc");
int sAmx_SetMatrixMode(struct AmxMatrix *m, struct AmxMode *mode, unsigned int option) __asm__("FUN_080f3e84");

int AudioMatrix_SetMatrixMode(struct AmxMatrix *m, const char *name, unsigned int option) __asm__("FUN_080f6fbc");

extern char s_08171f54[], s_08175604[], s_081758b4[], s_081758f4[], s_08175930[], s_08175970[], s_081759b0[],
    s_081759e8[], s_08175a24[], s_08175a80[], s_08175ac4[], s_08175b04[], s_08175b40[], s_08175b78[], s_08175bb8[],
    s_08175bf8[], s_08175c00[], s_08175c3c[], s_08175c7c[], s_08175cb4[], s_08175cf0[], s_08175d2c[], s_08175d64[],
    s_08175da0[], s_08175ddc[], s_08175e18[], s_08175e54[], s_08175e8c[], s_08175ec4[], s_08175ef8[], s_08175f30[],
    s_08175f6c[];

static inline int sAmx_SetMatrixModes(struct AmxMatrix *m, struct AmxMode *mode, unsigned int option)
{
    unsigned int ret = 0;
    struct AmxMode *p;

    if (m == 0) {
        CDC_ThrowMsg(0, "sAmx_SetMatrixModes(): invalid parameter \"pAudioMatrix\".", s_08171f54, 1274, 1, 1);
        ret = 1;
    } else if (option > 1) {
        CDC_ThrowMsg(0, s_08175e18, s_08171f54, 1280, 1, 1);
        ret = 1;
    } else if (option == 0 && mode == 0) {
        CDC_ThrowMsg(0, s_08175e54, s_08171f54, 1286, 1, 1);
        ret = 1;
    } else {
        p = m->modes;
        while (p != 0 && ret == 0) {
            if (p->f12 == 1) {
                ret = sAmx_SetMatrixMode(m, p, 1);
                if (ret != 0) {
                    CDC_ThrowMsg(0, s_08175e8c, s_08171f54, 1310, 1, 1);
                }
            }
            p = p->next;
        }
        if (ret == 0 && option == 0) {
            ret = sAmx_SetMatrixMode(m, mode, 0);
            if (ret != 0) {
                CDC_ThrowMsg(0, s_08175ec4, s_08171f54, 1330, 1, 1);
            }
        }
    }
    return ret;
}

static inline int sAmx_MarkModesChannels(struct AmxMatrix *m, struct AmxMode *mode, unsigned int option)
{
    int ret = 0;
    struct AmxMode *p;

    if (m == 0) {
        CDC_ThrowMsg(0, "sAmx_MarkModesChannels(): invalid parameter \"pAudioMatrix\".", s_08171f54, 1605, 1, 1);
        ret = 1;
    } else if (option > 1) {
        CDC_ThrowMsg(0, s_08175ac4, s_08171f54, 1611, 1, 1);
        ret = 1;
    } else if (option == 1) {
        if (mode != 0) {
            ret = sAmx_MarkModeChannels(m, mode, 0);
            if (ret != 0) {
                CDC_ThrowMsg(0, s_08175b04, s_08171f54, 1630, 1, 1);
            } else
                mode->f12 = 1;
        } else {
            p = m->modes;
            while (p != 0 && ret == 0) {
                if (p->count != 0) {
                    ret = sAmx_MarkModeChannels(m, p, 0);
                    if (ret != 0) {
                        CDC_ThrowMsg(0, s_08175b04, s_08171f54, 1655, 1, 1);
                    } else
                        p->f12 = 1;
                }
                p = p->next;
            }
        }
    } else {
        if (mode == 0) {
            CDC_ThrowMsg(0, s_08175b40, s_08171f54, 1679, 1, 1);
            ret = 1;
        } else {
            ret = sAmx_MarkModeChannels(m, mode, 0);
            if (ret != 0) {
                CDC_ThrowMsg(0, s_08175b04, s_08171f54, 1692, 1, 1);
            }
        }
    }
    return ret;
}

static inline int sAmx_SendCtrlModeSwitchIMQ(struct AmxMatrix *m)
{
    int ret = 0;
    struct AmxMsg *h = 0;

    if (m == 0) {
        CDC_ThrowMsg(0, "sAmx_SendCtrlModeSwitchIMQ(): invalid parameter \"pAudioMatrix\".", s_08171f54, 2991, 1, 1);
        ret = 1;
    } else {
        h = MemMgr_Calloc(m->memmgr, sizeof(struct AmxMsg), 0);
        if (h == 0) {
            CDC_ThrowMsg(0, s_08175d2c, s_08171f54, 3000, 1, 1);
            ret = 6;
        } else {
            h->owner = 0;
            h->release = 0;
            h->type = 2;
            h->arg = 0;
            h->state = 1;
            h->len = 0;
            if (MsgQueue_SendMsg(m->queue, h + 1, 100) != 0) {
                CDC_ThrowMsg(0, s_08175d64, s_08171f54, 3021, 1, 1);
                ret = 2;
            }
            if (ret != 0)
                MemMgr_Free__(m->memmgr, &h);
        }
    }
    return ret;
}

static inline int sAmx_PerformModeSwitch(struct AmxMatrix *m, struct AmxMode *mode, unsigned int option)
{
    int ret = 0;
    const char *name = s_08175bf8;

    if (m == 0) {
        CDC_ThrowMsg(0, s_08175c00, s_08171f54, 1975, 1, 1);
        ret = 1;
    } else if (option > 1) {
        CDC_ThrowMsg(0, s_08175c3c, s_08171f54, 1981, 1, 1);
        ret = 1;
    } else {
        if (option == 0) {
            if (mode == 0) {
                CDC_ThrowMsg(0, s_08175c7c, s_08171f54, 2001, 1, 1);
                ret = 1;
            } else
                name = mode->name;
        }
        if (ret == 0) {
            ret = sAmx_CallModeSwitchCbs(m, name, 0);
            if (ret != 0) {
                CDC_ThrowMsg(0, s_08175cb4, s_08171f54, 2020, 1, 1);
            } else if (StarRec_PAL_MutexWait(m->mutex) != 0) {
                CDC_ThrowMsg(0, s_08175cf0, s_08171f54, 2028, 1, 1);
                ret = 2;
            } else {
                if (option == 0 && m->f12 == 1) {
                    ret = sAmx_MarkModeChannels(m, mode, 0);
                    if (ret != 0) {
                        CDC_ThrowMsg(0, s_08175cb4, s_08171f54, 2048, 1, 1);
                    } else
                        m->f12 = 0;
                }
                if (ret == 0) {
                    ret = sAmx_SendCtrlModeSwitchIMQ(m);
                    if (ret != 0) {
                        CDC_ThrowMsg(0, s_08175cb4, s_08171f54, 2067, 1, 1);
                    }
                }
                if (StarRec_PAL_MutexSignal(m->mutex) != 0) {
                    CDC_ThrowMsg(0, s_08175da0, s_08171f54, 2076, 1, 1);
                    ret = 2;
                }
                if (ret == 0) {
                    if (StarRec_PAL_SemaWait(m->sema44) != 0) {
                        CDC_ThrowMsg(0, s_08175ddc, s_08171f54, 2093, 1, 1);
                        ret = 2;
                    } else if (StarRec_PAL_MutexWait(m->mutex) != 0) {
                        CDC_ThrowMsg(0, s_08175cf0, s_08171f54, 2102, 1, 1);
                        ret = 2;
                    } else {
                        ret = sAmx_SetMatrixModes(m, mode, option);
                        if (ret != 0) {
                            CDC_ThrowMsg(0, s_08175ef8, s_08171f54, 2115, 1, 1);
                        }
                        if (StarRec_PAL_MutexSignal(m->mutex) != 0) {
                            CDC_ThrowMsg(0, s_08175da0, s_08171f54, 2123, 1, 1);
                            ret = 2;
                        }
                        if (ret == 0) {
                            if (StarRec_PAL_SemaSignal(m->sema48) != 0) {
                                CDC_ThrowMsg(0, s_08175f30, s_08171f54, 2140, 1, 1);
                                ret = 2;
                            } else if (StarRec_PAL_SemaWait(m->sema) != 0) {
                                CDC_ThrowMsg(0, s_08175ddc, s_08171f54, 2154, 1, 1);
                                ret = 2;
                            } else if (StarRec_PAL_MutexWait(m->mutex) != 0) {
                                CDC_ThrowMsg(0, s_08175cf0, s_08171f54, 2163, 1, 1);
                                ret = 2;
                            } else {
                                ret = sAmx_CallModeSwitchCbs(m, name, 1);
                                if (ret != 0) {
                                    CDC_ThrowMsg(0, s_08175cb4, s_08171f54, 2176, 1, 1);
                                }
                                if (StarRec_PAL_MutexSignal(m->mutex) != 0) {
                                    CDC_ThrowMsg(0, s_08175da0, s_08171f54, 2215, 1, 1);
                                    ret = 2;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return ret;
}

int AudioMatrix_SetMatrixMode(struct AmxMatrix *m, const char *name, unsigned int option)
{
    int ret = 0;
    int perform = 1;
    struct AmxMode *mode = 0;

    if (m == 0) {
        CDC_ThrowMsg(0, s_081758b4, s_08171f54, 11679, 1, 1);
        ret = 1;
    } else if (name == 0) {
        CDC_ThrowMsg(0, s_081758f4, s_08171f54, 11685, 1, 1);
        ret = 1;
    } else if (*name == 0) {
        CDC_ThrowMsg(0, s_08175930, s_08171f54, 11691, 1, 1);
        ret = 1;
    } else if (option > 1) {
        CDC_ThrowMsg(0, s_08175970, s_08171f54, 11697, 1, 1);
        ret = 1;
    } else if (StarRec_PAL_MutexWait(m->mutex) != 0) {
        CDC_ThrowMsg(0, s_08175604, s_08171f54, 11706, 1, 1);
        ret = 2;
    } else {
        if (option == 0 || (option == 1 && *name != '*')) {
            ret = sAmx_GetMatrixMode(m, name, &mode);
            if (ret != 0) {
                if (ret == 3) {
                    CDC_ThrowMsg(0, s_081759b0, s_08171f54, 11726, 1, 1);
                } else {
                    CDC_ThrowMsg(0, s_081759e8, s_08171f54, 11730, 1, 1);
                }
            } else if (option == 0) {
                ret = sAmx_CheckMatrixModeOverlap(m, name);
                if (ret != 0) {
                    if (ret == 8) {
                        CDC_ThrowMsg(0, s_08175a24, s_08171f54, 11745, 1, 1);
                    } else {
                        CDC_ThrowMsg(0, s_08175a80, s_08171f54, 11749, 1, 1);
                    }
                } else if (mode->count != 0) {
                    mode->count++;
                    perform = 0;
                }
            } else {
                if (mode->count == 0)
                    perform = 0;
                else if (mode->count > 1) {
                    mode->count--;
                    perform = 0;
                }
            }
        }
        if (ret == 0 && perform == 1) {
            ret = sAmx_MarkModesChannels(m, mode, option);
            if (ret != 0) {
                CDC_ThrowMsg(0, s_08175b78, s_08171f54, 11834, 1, 1);
            }
        }
        if (StarRec_PAL_MutexSignal(m->mutex) != 0) {
            CDC_ThrowMsg(0, s_08175bb8, s_08171f54, 11843, 1, 1);
            ret = 2;
        }
        if (ret == 0 && perform == 1) {
            ret = sAmx_PerformModeSwitch(m, mode, option);
            if (ret != 0) {
                CDC_ThrowMsg(0, s_08175f6c, s_08171f54, 11856, 1, 1);
            }
        }
    }
    return ret;
}
