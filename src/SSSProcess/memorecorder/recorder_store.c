/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "recorder.h"

extern char s_0814acec[], s_0814c37c[], s_0814c3b8[], s_0814c3f8[], s_0814c43c[], s_0814c474[], s_0814c4ac[],
    s_0814c4e8[], s_0814c524[], s_0814c564[], s_0814c5a8[], s_0814c5ec[], s_0814c628[], s_0814c664[], s_0814c6a0[],
    s_0814c6e0[], s_0814c720[], s_0814c760[], s_0814c798[], s_0814c7d0[], s_0814c80c[], s_0814c83c[], s_0814c878[],
    s_0814c8b0[], s_0814c8e4[], s_0814c918[], s_0814c950[], s_0814c988[], s_0814c9c0[], s_0814c9f4[], s_0814ca2c[],
    s_0814ca60[], s_0814ca90[], s_0814cac4[], s_0814cb08[], s_0814cb58[], s_0814cbac[], s_0814cc00[], s_0814cc58[],
    s_0814cc98[], s_0814ccd8[], s_0814cd10[], s_0814cd48[], s_0814cd84[], s_0814cdc0[], s_0814ce00[], s_0814ce30[],
    s_0814ce6c[], s_0814ceac[], s_0814cee8[], s_0814cf24[], s_0814cf60[], s_0814cfa0[], s_0814cfdc[], s_0814d010[],
    s_0814d04c[], s_0814d088[], s_0814d0c8[], s_0814d104[];

int sRecorder_EncoderFreeSrc(struct sRecorder *rec, void **src)
{
    int ret = 0;
    void *buffer = 0;

    if (rec == 0) {
        CDC_ThrowMsg(0, s_0814c37c, s_0814acec, 5301, 1, 1);
        ret = 1;
    } else if (src == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814c3b8, s_0814acec, 5307, 1, 1);
        ret = 1;
    } else if (*src == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814c3f8, s_0814acec, 5313, 1, 1);
        ret = 1;
    } else {
        if (rec->directWrite == 1) {
            if (StarRec_IoSeek(*src, 0, 0) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_0814c43c, s_0814acec, 5327, 1, 1);
                ret = 7;
            } else if (StarRec_IoPtrGet(*src, &buffer) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_0814c474, s_0814acec, 5335, 1, 1);
                ret = 7;
            }
        }
        if (ret == 0) {
            if (StarRec_IoMemClose(src) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_0814c4ac, s_0814acec, 5348, 1, 1);
                ret = 7;
            } else if (rec->directWrite == 1) {
                if (rec->amx->releaseMsgBuffer(rec->amx, buffer) != 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_0814c4e8, s_0814acec, 5361, 1, 1);
                    ret = 7;
                }
            }
        }
    }
    return ret;
}

int sRecorder_StateSetAndTrigger(struct sRecorder *rec, unsigned int state)
{
    int ret = 0;
    void *buffer = 0;

    if (rec == 0) {
        CDC_ThrowMsg(0, s_0814c524, s_0814acec, 6189, 1, 1);
        ret = 1;
    } else if (state > 7) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814c564, s_0814acec, 6202, 1, 1);
        ret = 1;
    } else {
        rec->state = state;
        if (rec->amx->requestCtrlMsgBuffer(rec->amx, 0, &buffer, 0) != 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_0814c5a8, s_0814acec, 6221, 1, 1);
            ret = 7;
        } else {
            if (rec->amx->sendCtrlMsgOMQ(rec->amx, buffer, 100) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_0814c5ec, s_0814acec, 6234, 1, 1);
                ret = 7;
            }
            if (ret != 0)
                rec->amx->releaseMsgBuffer(rec->amx, buffer);
        }
    }
    return ret;
}

int sRecorder_MemoAccessCheck(struct sRecorder *rec, const char *name, int *inUse)
{
    int ret = 0;

    if (rec == 0) {
        CDC_ThrowMsg(rec, s_0814c628, s_0814acec, 5758, 1, 1);
        ret = 1;
    } else if (name == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814c664, s_0814acec, 5764, 1, 1);
        ret = 1;
    } else if (*name == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814c6a0, s_0814acec, 5770, 1, 1);
        ret = 1;
    } else if (inUse == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814c6e0, s_0814acec, 5776, 1, 1);
        ret = 1;
    } else if (*inUse != 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814c720, s_0814acec, 5782, 1, 1);
        ret = 1;
    } else {
        if (rec->memoInUse != 0 && StarRec_PAL_strcmp(rec->memoInUse, name) == 0)
            *inUse = 1;
    }
    return ret;
}

int sRecorder_FileCheck(struct sRecorder *rec, const char *dir, const char *name)
{
    int ret = 0;
    char **file = 0;

    if (rec == 0) {
        CDC_ThrowMsg(0, s_0814c760, s_0814acec, 6645, 1, 1);
        ret = 1;
    } else if (name == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814c798, s_0814acec, 6651, 1, 1);
        ret = 1;
    } else if (*name == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814c7d0, s_0814acec, 6657, 1, 1);
        ret = 1;
    } else {
        if (dynstring_init(&file) != 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_0814c80c, s_0814acec, 6666, 1, 1);
            ret = 7;
        } else {
            ret = sRecorder_FileNameCreate(rec, name, dir, file);
            if (ret != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_0814c83c, s_0814acec, 6679, 1, 1);
            } else {
                switch (Files_CheckFile(*file)) {
                case 0:
                    ret = 3;
                    break;
                case 1:
                    CDC_ThrowMsg(rec->cdispatcher, s_0814c878, s_0814acec, 6699, 1, 1);
                    ret = 6;
                    break;
                case 2:
                case 3:
                    break;
                default:
                    CDC_ThrowMsg(rec->cdispatcher, s_0814c8b0, s_0814acec, 6710, 1, 1);
                    ret = 7;
                    break;
                }
            }
            if (dynstring_deInit(&file) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_0814c8e4, s_0814acec, 6722, 1, 1);
                ret = 7;
            }
        }
    }
    return ret;
}

int sRecorder_FileCopy(struct sRecorder *rec, const char *dest, const char *src)
{
    int ret = 0;
    void *in = 0;
    void *out = 0;
    unsigned int numRead = 0;
    unsigned int numWritten = 0;
    char buffer[1024];
    int result;

    memset(buffer, 0, sizeof(buffer));
    if (rec == 0) {
        CDC_ThrowMsg(0, s_0814c918, s_0814acec, 6782, 1, 1);
        ret = 1;
    } else if (dest == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814c950, s_0814acec, 6788, 1, 1);
        ret = 1;
    } else if (*dest == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814c988, s_0814acec, 6794, 1, 1);
        ret = 1;
    } else if (src == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814c9c0, s_0814acec, 6800, 1, 1);
        ret = 1;
    } else if (*src == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814c9f4, s_0814acec, 6806, 1, 1);
        ret = 1;
    } else {
        if (StarRec_IoFileInit(&in, src, 0, 2) != 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_0814ca2c, s_0814acec, 6815, 1, 1);
            ret = 7;
        } else {
            if (StarRec_IoFileInit(&out, dest, 3, 2) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_0814ca2c, s_0814acec, 6826, 1, 1);
                ret = 7;
            } else {
                do {
                    result = StarRec_IoRead(in, buffer, sizeof(buffer), &numRead);
                    switch (result) {
                    case 0:
                        if (StarRec_IoWrite(out, buffer, numRead, &numWritten) != 0) {
                            CDC_ThrowMsg(rec->cdispatcher, s_0814ca60, s_0814acec, 6847, 1, 1);
                            ret = 7;
                        }
                        break;
                    case 5:
                        break;
                    default:
                        CDC_ThrowMsg(rec->cdispatcher, s_0814ca60, s_0814acec, 6856, 1, 1);
                        ret = 7;
                        break;
                    }
                } while (result == 0 && ret == 0);
                if (StarRec_IoFileClose(&out) != 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_0814ca90, s_0814acec, 6867, 1, 1);
                    ret = 7;
                }
                if (ret != 0)
                    StarRec_PAL_remove(dest);
            }
            if (StarRec_IoFileClose(&in) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_0814ca90, s_0814acec, 6885, 1, 1);
                ret = 7;
            }
        }
    }
    return ret;
}

int sRecorder_PersDataResFileStore(struct sRecorder *rec)
{
    int ret;

    if (rec == 0) {
        CDC_ThrowMsg(0, s_0814cac4, s_0814acec, 2092, 1, 1);
        ret = 1;
    } else if (rec->persDataFile == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814cb08, s_0814acec, 2098, 1, 1);
        ret = 1;
    } else if (*rec->persDataFile == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814cb58, s_0814acec, 2104, 1, 1);
        ret = 1;
    } else if (rec->resPersDataFile == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814cbac, s_0814acec, 2110, 1, 1);
        ret = 1;
    } else if (*rec->resPersDataFile == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814cc00, s_0814acec, 2116, 1, 1);
        ret = 1;
    } else {
        ret = sRecorder_FileCheck(rec, 0, rec->persDataFile);
        switch (ret) {
        case 0:
            ret = sRecorder_FileCopy(rec, rec->resPersDataFile, rec->persDataFile);
            if (ret != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_0814cc58, s_0814acec, 2136, 1, 1);
            }
            break;
        case 3:
            ret = 0;
            break;
        default:
            CDC_ThrowMsg(rec->cdispatcher, s_0814cc98, s_0814acec, 2145, 1, 1);
            break;
        }
    }
    return ret;
}

int sRecorder_CopyString(struct sRecorder *rec, const char *src, char **dest)
{
    int ret = 0;

    if (rec == 0) {
        CDC_ThrowMsg(0, s_0814ccd8, s_0814acec, 6942, 1, 1);
        ret = 1;
    } else if (src == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814cd10, s_0814acec, 6948, 1, 1);
        ret = 1;
    } else if (*src == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814cd48, s_0814acec, 6954, 1, 1);
        ret = 1;
    } else if (dest == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814cd84, s_0814acec, 6960, 1, 1);
        ret = 1;
    } else if (*dest != 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814cdc0, s_0814acec, 6966, 1, 1);
        ret = 1;
    } else {
        *dest = internStarRec_PAL_calloc(StarRec_PAL_strlen(src) + 1, 1);
        if (*dest == 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_0814ce00, s_0814acec, 6981, 1, 1);
            ret = 2;
        } else
            StarRec_PAL_strcpy(*dest, src);
    }
    return ret;
}

int sRecorder_GCFGetStrValue(struct sRecorder *rec, struct GCFStruct *gcf, const char *name, char **value)
{
    int ret = 0;
    const char *str = 0;

    if (rec == 0) {
        CDC_ThrowMsg(0, s_0814ce30, s_0814acec, 7051, 1, 1);
        ret = 1;
    } else if (gcf == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814ce6c, s_0814acec, 7057, 1, 1);
        ret = 1;
    } else if (name == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814ceac, s_0814acec, 7063, 1, 1);
        ret = 1;
    } else if (*name == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814cee8, s_0814acec, 7069, 1, 1);
        ret = 1;
    } else if (value == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814cf24, s_0814acec, 7075, 1, 1);
        ret = 1;
    } else if (*value != 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814cf60, s_0814acec, 7081, 1, 1);
        ret = 1;
    } else {
        if (GCFStruct_GetString(gcf, name, &str) != 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_0814cfa0, s_0814acec, 7090, 1, 1);
            ret = 7;
        } else {
            *value = internStarRec_PAL_calloc(StarRec_PAL_strlen(str) + 1, 1);
            if (*value == 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_0814cfdc, s_0814acec, 7105, 1, 1);
                ret = 2;
            } else
                StarRec_PAL_strcpy(*value, str);
        }
    }
    return ret;
}

int sRecorder_GCFSendEvent(struct sRecorder *rec, const char *name)
{
    int ret = 0;
    struct GCFStruct *evnt = 0;

    if (rec == 0) {
        CDC_ThrowMsg(0, s_0814d010, s_0814acec, 7896, 1, 1);
        ret = 1;
    } else if (name == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814d04c, s_0814acec, 7902, 1, 1);
        ret = 1;
    } else if (*name == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0814d088, s_0814acec, 7908, 1, 1);
        ret = 1;
    } else {
        if (GCFStruct_CreateEvnt(rec->eventAddr, name, &evnt) != 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_0814d0c8, s_0814acec, 7917, 1, 1);
            ret = 7;
        } else if (CDispatcher_SendGCFStruct2Router(rec->cdispatcher, evnt) != 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_0814d104, s_0814acec, 7928, 1, 1);
            ret = 7;
        } else
            evnt = 0;
    }
    if (evnt != 0)
        GCFStruct_FreeGCFStruct(evnt);
    return ret;
}
