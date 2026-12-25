/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsrservice.h"

struct ResultNode {
    struct ResultNode *next;
    u16 score;
    u16 f6;
    u16 f8;
    void *features;
};

int StarRec_PAL_SemaWait(void *sema);
int GCFStruct_InitListFV(void **fv, const char *name);
int GCFStruct_InitFV(void **fv, const char *name);
int GCFStruct_AppendListFV(void *list, void *fv);
int GCFStruct_AppendFV(void *msg, void *fv);
int GCFStruct_FreeFV(void *fv);
int DsrF_GetResult(int handle, u16 index, struct ResultNode **result) __asm__("FUN_080b09b4");
int DsrF_RequestResultAlternativeEx(unsigned int handle, unsigned int index, unsigned int *count, unsigned int **words,
    int *score, u16 *rejected) __asm__("FUN_080b1628");
const char *DsrF_GetErrorText(int handle) __asm__("FUN_080aee48");
const char *DsrResult_GetWordText(int handle, int word) __asm__("FUN_080aed48");
int SSDsr_AppendFeaturesToListFV(void *feature, void *list, struct SSDsr *dsr) __asm__("FUN_080f1698");
int SSDsr_GetParsingResultThread(struct SSDsr *dsr) __asm__("FUN_080f1aa4");

extern char s_081683fc[], s_081688b8[], s_081688c4[], s_081699cc[], s_0816a438[], s_0816fbb8[], s_0817174c[];
extern char s_08171798[], s_081717e8[], s_08171838[], s_08171878[], s_081718d0[], s_0817191c[], s_08171970[];
extern char s_081719c0[], s_081719e0[], s_081719e4[], s_081719e8[], s_08171a58[], s_08171ab8[], s_08171af4[];
extern char s_08171b00[], s_08171b20[], s_08171b5c[], s_08171b74[], s_08171b98[], s_08171bac[], s_08171be8[];
extern char s_08171c38[], s_08171c40[], s_08171c44[], s_08171c4c[], s_08171c50[], s_08171c94[], s_08171cf0[];
extern char s_08171d34[], s_08171d90[], s_08171da8[], s_08171de4[], s_08171e20[], s_08171e60[], s_08171eb0[];

static inline int SSDsr_SendRecognitionResultUtterance(struct SSDsr *dsr)
{
    struct DynString *text = 0;
    unsigned int i = 0;
    unsigned int count = 0;
    unsigned int *words = 0;
    u16 rejected = 0;
    int score = 0;
    unsigned int j;

    if (dsr == 0)
        return 3;
    if (dynstring_init(&text) != 0)
        return 3;
    if (dynstring_append(text, s_081719c0) != 0) {
        dynstring_deInit(&text);
        return 3;
    }
    for (; i < dsr->eventValue; i++) {
        if (i != 0) {
            if (dynstring_append(text, s_0816fbb8) != 0) {
                dynstring_deInit(&text);
                return 3;
            }
        }
        if (DsrF_RequestResultAlternativeEx(dsr->handle, i, &count, &words, &score, &rejected) != 0) {
            dynstring_deInit(&text);
            CDispatcher_SendInfo2Router(dsr->router, s_081719e8);
            return 3;
        }
        for (j = 0; j < count; j++) {
            if (j != 0) {
                if (dynstring_append(text, s_081719e0) != 0) {
                    dynstring_deInit(&text);
                    return 3;
                }
            }
            if (dynstring_append(text, s_0816a438, DsrResult_GetWordText(dsr->handle, words[j])) != 0) {
                dynstring_deInit(&text);
                return 3;
            }
        }
    }
    if (dynstring_append(text, s_081719e4) != 0) {
        dynstring_deInit(&text);
        return 3;
    }
    if (CDispatcher_SendInfo2Router(dsr->router, text->text) != 0) {
        dynstring_deInit(&text);
        return 3;
    }
    dynstring_deInit(&text);
    return 0;
}

static inline int SSDsr_CreateResultListFV(struct ResultNode *result, void **list, struct SSDsr *dsr)
{
    int ret = 0;
    void *item = 0;
    void *score = 0;
    void *begin = 0;
    void *end = 0;
    void *features = 0;
    struct ResultNode *node;

    if (result == 0) {
        ret = 3;
    } else if (list == 0) {
        ret = 3;
    } else if (dsr == 0) {
        ret = 3;
    } else if (GCFStruct_InitListFV(list, 0) != 0) {
        ret = 3;
    } else {
        node = result;
        do {
            item = 0;
            score = 0;
            begin = 0;
            end = 0;
            features = 0;
            if (GCFStruct_InitListFV(&item, 0) != 0) {
                ret = 3;
            } else if (GCFStruct_InitFV(&score, s_08171c38) != 0) {
                ret = 3;
            } else if (GCFStruct_SetFV_Value(score, 3, (const char *)(int)node->score) != 0) {
                if (score != 0) {
                    GCFStruct_FreeFV(score);
                    score = 0;
                }
                ret = 3;
            } else if (GCFStruct_AppendListFV(item, score) != 0) {
                if (score != 0) {
                    GCFStruct_FreeFV(score);
                    score = 0;
                }
                ret = 3;
            } else if (GCFStruct_InitFV(&begin, s_08171c40) != 0) {
                ret = 3;
            } else if (GCFStruct_SetFV_Value(begin, 3, (const char *)(int)node->f6) != 0) {
                if (begin != 0) {
                    GCFStruct_FreeFV(begin);
                    begin = 0;
                }
                ret = 3;
            } else if (GCFStruct_AppendListFV(item, begin) != 0) {
                if (begin != 0) {
                    GCFStruct_FreeFV(begin);
                    begin = 0;
                }
                ret = 3;
            } else if (GCFStruct_InitFV(&end, s_08171c44) != 0) {
                ret = 3;
            } else if (GCFStruct_SetFV_Value(end, 3, (const char *)(int)node->f8) != 0) {
                if (end != 0) {
                    GCFStruct_FreeFV(end);
                    end = 0;
                }
                ret = 3;
            } else if (GCFStruct_AppendListFV(item, end) != 0) {
                if (end != 0) {
                    GCFStruct_FreeFV(end);
                    end = 0;
                }
                ret = 3;
            } else if (GCFStruct_InitListFV(&features, s_08171c4c) != 0) {
                ret = 3;
            } else {
                if (result->features != 0) {
                    if (SSDsr_AppendFeaturesToListFV(result->features, features, dsr) != 0) {
                        if (features != 0) {
                            GCFStruct_FreeFV(features);
                            features = 0;
                        }
                        ret = 3;
                    }
                }
                if (ret == 0) {
                    if (GCFStruct_AppendListFV(item, features) != 0) {
                        if (features != 0) {
                            GCFStruct_FreeFV(features);
                            features = 0;
                        }
                        ret = 3;
                    } else if (GCFStruct_AppendListFV(*list, item) != 0) {
                        ret = 3;
                    } else {
                        node = node->next;
                    }
                }
            }
        } while (node != 0 && ret == 0);
    }
    if (ret != 0) {
        if (list != 0) {
            if (*list != 0) {
                GCFStruct_FreeFV(*list);
                *list = 0;
            }
        }
        if (item != 0) {
            GCFStruct_FreeFV(item);
            item = 0;
        }
        features = 0;
        end = 0;
        begin = 0;
        score = 0;
    }
    return ret;
}

int SSDsr_GetParsingResultThread(struct SSDsr *dsr)
{
    struct ResultNode *result = 0;
    void *list = 0;
    void *words = 0;
    int error;
    int err;
    int found;
    int empty;
    unsigned int i;

    if (dsr == 0)
        return 0;
    while (dsr->resultState != 4) {
        if (StarRec_PAL_SemaWait(dsr->sema) != 0) {
            if (dsr->response != 0) {
                GCFStruct_FreeGCFStruct(dsr->response);
                dsr->response = 0;
            }
            CDispatcher_SendError2Router(dsr->router, s_0817174c);
            return 0;
        }
        list = 0;
        words = 0;
        if (dsr->timerStarted > 0)
            SSDsr_SetTimer(dsr, 0, 0);
        result = 0;
        error = 0;
        empty = 0;
        found = 0;
        if (StarRec_PAL_MutexWait(dsr->resetLock) != 0)
            CDispatcher_SendError2Router(dsr->router, s_08171798);
        if (StarRec_PAL_MutexWait(dsr->audioLock) != 0)
            CDispatcher_SendError2Router(dsr->router, s_081717e8);
        if (StarRec_PAL_MutexWait(dsr->lock) != 0)
            CDispatcher_SendError2Router(dsr->router, s_08171838);
        if (dsr->resultState == 4) {
            if (dsr->response != 0) {
                GCFStruct_FreeGCFStruct(dsr->response);
                dsr->response = 0;
            }
            StarRec_PAL_MutexSignal(dsr->lock);
            StarRec_PAL_MutexSignal(dsr->audioLock);
            StarRec_PAL_MutexSignal(dsr->resetLock);
            if (dsr->resetSema != 0) {
                if (StarRec_PAL_SemaSignal(dsr->resetSema) != 0)
                    CDispatcher_SendError2Router(dsr->router, s_08171878);
            }
            return 0;
        }
        if (StarRec_PAL_MutexWait(dsr->respLock) != 0)
            CDispatcher_SendError2Router(dsr->router, s_081718d0);
        if (dsr->response == 0) {
            CDispatcher_SendError2Router(dsr->router, s_0817191c);
            StarRec_PAL_MutexSignal(dsr->lock);
            StarRec_PAL_MutexSignal(dsr->respLock);
            StarRec_PAL_MutexSignal(dsr->audioLock);
            StarRec_PAL_MutexSignal(dsr->resetLock);
            if (dsr->resetSema != 0) {
                if (StarRec_PAL_SemaSignal(dsr->resetSema) != 0)
                    CDispatcher_SendError2Router(dsr->router, s_08171878);
            }
            return 0;
        }
        if (StarRec_PAL_MutexSignal(dsr->respLock) != 0) {
            StarRec_PAL_MutexSignal(dsr->lock);
            StarRec_PAL_MutexSignal(dsr->audioLock);
            StarRec_PAL_MutexSignal(dsr->resetLock);
            CDispatcher_SendError2Router(dsr->router, s_08171970);
            if (dsr->resetSema != 0) {
                if (StarRec_PAL_SemaSignal(dsr->resetSema) != 0)
                    CDispatcher_SendError2Router(dsr->router, s_08171878);
            }
            return 0;
        }
        if (dsr->resultState != 2 && dsr->resultState != 3 && dsr->resultState != 4)
            dsr->resultState = 2;
        if (dsr->f16[3] != 0) {
            if ((unsigned int)dsr->f16[3] < (unsigned int)dsr->eventValue)
                dsr->eventValue = dsr->f16[3];
        }
        if (dsr->handle >= 0) {
            if (SSDsr_SendRecognitionResultUtterance(dsr) != 0)
                CDispatcher_SendInfo2Router(dsr->router, s_08171a58);
        }
        if (GCFStruct_InitListFV(&list, s_081699cc) != 0) {
            if (dsr->response != 0) {
                GCFStruct_FreeGCFStruct(dsr->response);
                dsr->response = 0;
            }
            StarRec_PAL_MutexSignal(dsr->lock);
            StarRec_PAL_MutexSignal(dsr->audioLock);
            StarRec_PAL_MutexSignal(dsr->resetLock);
            CDispatcher_SendError2Router(dsr->router, s_08171ab8);
            if (dsr->resetSema != 0) {
                if (StarRec_PAL_SemaSignal(dsr->resetSema) != 0)
                    CDispatcher_SendError2Router(dsr->router, s_08171878);
            }
            return 0;
        }
        if (dsr->resultState == 3) {
            if (SetErrorIdentInRespGCFStruct(dsr, s_08171af4) != 0) {
                GCFStruct_FreeFV(list);
                StarRec_PAL_MutexSignal(dsr->lock);
                StarRec_PAL_MutexSignal(dsr->audioLock);
                StarRec_PAL_MutexSignal(dsr->resetLock);
                if (dsr->resetSema != 0) {
                    if (StarRec_PAL_SemaSignal(dsr->resetSema) != 0)
                        CDispatcher_SendError2Router(dsr->router, s_08171878);
                }
                return 0;
            }
            if (SSDsr_SetErrorMsg(dsr, s_08171b00, 0) != 1)
                CDispatcher_SendError2Router(dsr->router, s_08171b20);
            dsr->eventValue = 0;
        } else if (dsr->f40 == 8) {
            if (SetErrorIdentInRespGCFStruct(dsr, s_08171b5c) != 0) {
                GCFStruct_FreeFV(list);
                StarRec_PAL_MutexSignal(dsr->lock);
                StarRec_PAL_MutexSignal(dsr->audioLock);
                StarRec_PAL_MutexSignal(dsr->resetLock);
                if (dsr->resetSema != 0) {
                    if (StarRec_PAL_SemaSignal(dsr->resetSema) != 0)
                        CDispatcher_SendError2Router(dsr->router, s_08171878);
                }
                return 0;
            }
            if (SSDsr_SetErrorMsg(dsr, s_08171b74, 0) != 1)
                CDispatcher_SendError2Router(dsr->router, s_08171b20);
        } else if (dsr->eventValue == 0) {
            if (SetErrorIdentInRespGCFStruct(dsr, s_08171b98) != 0) {
                GCFStruct_FreeFV(list);
                StarRec_PAL_MutexSignal(dsr->lock);
                StarRec_PAL_MutexSignal(dsr->audioLock);
                StarRec_PAL_MutexSignal(dsr->resetLock);
                if (dsr->resetSema != 0) {
                    if (StarRec_PAL_SemaSignal(dsr->resetSema) != 0)
                        CDispatcher_SendError2Router(dsr->router, s_08171878);
                }
                return 0;
            }
            if (SSDsr_SetErrorMsg(dsr, s_08171bac, 0) != 1)
                CDispatcher_SendError2Router(dsr->router, s_08171b20);
        } else {
            if (dsr->handle >= 0) {
                for (i = 0; i < dsr->eventValue; i++) {
                    words = 0;
                    if (DsrF_GetResult(dsr->handle, i, &result) != 0) {
                        if (SSDsr_SetErrorMsg(dsr, s_081683fc, DsrF_GetErrorText(dsr->handle)) != 1)
                            CDispatcher_SendError2Router(dsr->router, s_08171b20);
                        CDispatcher_SendError2Router(dsr->router, s_08171be8);
                        i = dsr->eventValue;
                        error = 1;
                    } else if (result != 0) {
                        if (i == 0)
                            empty = 0;
                        if (SSDsr_CreateResultListFV(result, &words, dsr) != 0) {
                            if (SSDsr_SetErrorMsg(dsr, s_08171c50, 0) != 1)
                                CDispatcher_SendError2Router(dsr->router, s_08171b20);
                            CDispatcher_SendError2Router(dsr->router, s_08171c94);
                            i = dsr->eventValue;
                            error = 1;
                        } else {
                            if (GCFStruct_AppendListFV(list, words) != 0) {
                                if (SSDsr_SetErrorMsg(dsr, s_08171cf0, 0) != 1)
                                    CDispatcher_SendError2Router(dsr->router, s_08171b20);
                                CDispatcher_SendError2Router(dsr->router, s_08171d34);
                                i = dsr->eventValue;
                                error = 1;
                            }
                            found = 1;
                        }
                    } else {
                        if (i == 0)
                            empty = 1;
                    }
                }
            } else {
                error = 1;
            }
            if (error == 1)
                err = SetErrorIdentInRespGCFStruct(dsr, s_081688b8);
            else if (empty == 1)
                err = SetErrorIdentInRespGCFStruct(dsr, s_08171b98);
            else if (found == 1)
                err = SetErrorIdentInRespGCFStruct(dsr, dsr->f40 == 9 ? s_08171d90 : s_081688c4);
            else
                err = SetErrorIdentInRespGCFStruct(dsr, s_08171b98);
            if (err != 0) {
                GCFStruct_FreeFV(list);
                StarRec_PAL_MutexSignal(dsr->lock);
                StarRec_PAL_MutexSignal(dsr->audioLock);
                StarRec_PAL_MutexSignal(dsr->resetLock);
                if (dsr->resetSema != 0) {
                    if (StarRec_PAL_SemaSignal(dsr->resetSema) != 0)
                        CDispatcher_SendError2Router(dsr->router, s_08171878);
                }
                return 0;
            }
        }
        if (GCFStruct_AppendFV(dsr->response, list) != 0) {
            if (dsr->response != 0) {
                GCFStruct_FreeGCFStruct(dsr->response);
                dsr->response = 0;
            }
            GCFStruct_FreeFV(list);
            StarRec_PAL_MutexSignal(dsr->lock);
            StarRec_PAL_MutexSignal(dsr->audioLock);
            StarRec_PAL_MutexSignal(dsr->resetLock);
            CDispatcher_SendError2Router(dsr->router, s_08171da8);
            if (dsr->resetSema != 0) {
                if (StarRec_PAL_SemaSignal(dsr->resetSema) != 0)
                    CDispatcher_SendError2Router(dsr->router, s_08171878);
            }
            return 0;
        }
        if (CDispatcher_SendGCFStruct2Router(dsr->router, dsr->response) != 0) {
            if (dsr->response != 0) {
                GCFStruct_FreeGCFStruct(dsr->response);
                dsr->response = 0;
            }
            StarRec_PAL_MutexSignal(dsr->lock);
            StarRec_PAL_MutexSignal(dsr->audioLock);
            StarRec_PAL_MutexSignal(dsr->resetLock);
            CDispatcher_SendError2Router(dsr->router, s_08171de4);
            if (dsr->resetSema != 0) {
                if (StarRec_PAL_SemaSignal(dsr->resetSema) != 0)
                    CDispatcher_SendError2Router(dsr->router, s_08171878);
            }
            return 0;
        }
        dsr->response = 0;
        if (dsr->resultState != 4)
            dsr->resultState = 0;
        if (dsr->resetSema != 0) {
            if (StarRec_PAL_SemaSignal(dsr->resetSema) != 0)
                CDispatcher_SendError2Router(dsr->router, s_08171878);
        }
        if (StarRec_PAL_MutexSignal(dsr->lock) != 0)
            CDispatcher_SendError2Router(dsr->router, s_08171e20);
        if (StarRec_PAL_MutexSignal(dsr->resetLock) != 0)
            CDispatcher_SendError2Router(dsr->router, s_08171e60);
        if (StarRec_PAL_MutexSignal(dsr->audioLock) != 0)
            CDispatcher_SendError2Router(dsr->router, s_08171eb0);
    }
    return 0;
}
