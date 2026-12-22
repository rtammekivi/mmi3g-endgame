/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "recorder.h"

extern char s_0814acec[], s_0814d77c[], s_0814e16c[], s_0814f304[], s_0814f7f8[], s_0814ffe8[], s_08150270[],
    s_081502c4[], s_08151d04[], s_08151d40[], s_08151d80[], s_08151dbc[], s_08151dfc[], s_08151e38[], s_08151e78[],
    s_08151eb8[], s_08151ef0[], s_08151f28[], s_08151f64[], s_08151f9c[], s_08151fd8[], s_0815200c[], s_08152050[],
    s_08152088[], s_081520bc[], s_081520fc[], s_08152138[], s_08152170[], s_081521b4[], s_081521ec[], s_08152220[],
    s_0815225c[], s_08152298[], s_081522d8[], s_08152310[], s_0815234c[], s_08152384[], s_081523c4[], s_081523fc[],
    s_08152434[], s_08152440[], s_08152478[], s_08152484[], s_081524b8[], s_081524ec[], s_08152530[], s_08152574[],
    s_081525bc[], s_08152604[], s_08152610[], s_08152654[], s_081526a0[], s_081526ec[], s_08152730[], s_08152774[],
    s_081527b8[], s_081527f4[], s_08152834[], s_0815287c[], s_081528c4[], s_08152908[], s_08152950[], s_08152994[],
    s_081529dc[], s_08152a1c[], s_08152a60[], s_08152aac[], s_08152aec[], s_08152b28[], s_08152b68[], s_08152ba4[],
    s_08152be4[], s_08152bf8[], s_08152c34[], s_08152c3c[], s_08152c80[], s_08152c88[], s_08152cc4[], s_08152cfc[],
    s_08152d10[], s_08152d24[], s_08152d2c[], s_08152d68[];

static inline int sRecorder_MemoDelete(struct sRecorder *rec, const char *name, const char *group)
{
    int ret = 0;
    int result = 0;
    const char *key = 0;
    const char *prefix = 0;
    char **str = 0;
    unsigned int len = 0;
    int end;
    int i, k;

    if (rec == 0) {
        CDC_ThrowMsg(0, s_08151eb8, s_0814acec, 5859, 1, 1);
        ret = 1;
    } else if (name == 0) {
        CDC_ThrowMsg(0, s_08151ef0, s_0814acec, 5865, 1, 1);
        ret = 1;
    } else if (*name == 0) {
        CDC_ThrowMsg(0, s_08151f28, s_0814acec, 5871, 1, 1);
        ret = 1;
    } else if (group == 0) {
        CDC_ThrowMsg(0, s_08151f64, s_0814acec, 5877, 1, 1);
        ret = 1;
    } else if (*group == 0) {
        CDC_ThrowMsg(0, s_08151f9c, s_0814acec, 5883, 1, 1);
        ret = 1;
    } else {
        if (dynstring_init(&str) != 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_08151fd8, s_0814acec, 5892, 1, 1);
            ret = 7;
        } else {
            if (*name == '*' && *group == '*') {
                i = 0;
                do {
                    prefix = 0;
                    end = 0;
                    result = ConfigMgr_GetPrefixElem(rec->persDataConfigMgr, i, &prefix, &len);
                    switch (result) {
                    case 0:
                        k = 0;
                        while (end != 1 && ret == 0) {
                            key = 0;
                            result = ConfigMgr_GetKeyElem(rec->persDataConfigMgr, prefix, k, &key, &len);
                            switch (result) {
                            case 0:
                                ret = sRecorder_PersDataMemoGetFileName(rec, prefix, key, str);
                                if (ret != 0) {
                                    CDC_ThrowMsg(rec->cdispatcher, s_0815200c, s_0814acec, 5931, 1, 1);
                                } else if (StarRec_PAL_remove(*str) != 0) {
                                    CDC_ThrowMsg(rec->cdispatcher, s_08152050, s_0814acec, 5936, 1, 1);
                                    ret = 7;
                                } else if (dynstring_reset(str) != 0) {
                                    CDC_ThrowMsg(rec->cdispatcher, s_08152088, s_0814acec, 5944, 1, 1);
                                    ret = 7;
                                }
                                break;
                            case 9:
                                end = 1;
                                result = 0;
                                break;
                            default:
                                CDC_ThrowMsg(rec->cdispatcher, s_081520bc, s_0814acec, 5958, 1, 1);
                                ret = 7;
                                break;
                            }
                            k++;
                        }
                        break;
                    case 9:
                        break;
                    default:
                        CDC_ThrowMsg(rec->cdispatcher, s_081520fc, s_0814acec, 5970, 1, 1);
                        ret = 7;
                        break;
                    }
                    i++;
                } while (result != 9 && ret == 0);
            } else if (*name == '*' && *group != '*') {
                name = 0;
                i = 0;
                while (result != 9 && ret == 0) {
                    key = 0;
                    result = ConfigMgr_GetKeyElem(rec->persDataConfigMgr, group, i, &key, &len);
                    switch (result) {
                    case 0:
                        ret = sRecorder_PersDataMemoGetFileName(rec, group, key, str);
                        if (ret != 0) {
                            CDC_ThrowMsg(rec->cdispatcher, s_0815200c, s_0814acec, 6003, 1, 1);
                        } else if (StarRec_PAL_remove(*str) != 0) {
                            CDC_ThrowMsg(rec->cdispatcher, s_08152050, s_0814acec, 6008, 1, 1);
                            ret = 7;
                        } else if (dynstring_reset(str) != 0) {
                            CDC_ThrowMsg(rec->cdispatcher, s_08152088, s_0814acec, 6016, 1, 1);
                            ret = 7;
                        }
                        break;
                    case 9:
                        break;
                    default:
                        CDC_ThrowMsg(rec->cdispatcher, s_081520bc, s_0814acec, 6026, 1, 1);
                        ret = 7;
                        break;
                    }
                    i++;
                }
            } else {
                ret = sRecorder_PersDataMemoGetFileName(rec, group, name, str);
                if (ret != 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_0815200c, s_0814acec, 6044, 1, 1);
                } else if (StarRec_PAL_remove(*str) != 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_08152050, s_0814acec, 6051, 1, 1);
                    ret = 7;
                }
            }
        }
    }
    if (ret == 0 && rec != 0) {
        if (ConfigMgr_DeleteKey(rec->persDataConfigMgr, group, name) != 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_08152138, s_0814acec, 6064, 1, 1);
            ret = 7;
        } else {
            result = ConfigMgr_GetPrefixElem(rec->persDataConfigMgr, 0, &prefix, &len);
            switch (result) {
            case 0:
                ret = sRecorder_PersDataResFileStore(rec);
                if (ret != 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_08152170, s_0814acec, 6084, 1, 1);
                } else if (ConfigMgr_StoreFile(rec->persDataConfigMgr, rec->persDataFile, s_0814f304, 0) != 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_081521b4, s_0814acec, 6094, 1, 1);
                    ret = 7;
                }
                break;
            case 9:
                if (StarRec_PAL_remove(rec->persDataFile) != 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_08152050, s_0814acec, 6104, 1, 1);
                    ret = 7;
                } else if (Files_CheckFile(rec->resPersDataFile) != 0 && StarRec_PAL_remove(rec->resPersDataFile) != 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_08152050, s_0814acec, 6114, 1, 1);
                    ret = 7;
                }
                break;
            default:
                CDC_ThrowMsg(rec->cdispatcher, s_081520fc, s_0814acec, 6122, 1, 1);
                ret = 7;
                break;
            }
        }
    }
    if (rec != 0 && str != 0) {
        if (dynstring_deInit(&str) != 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_081521ec, s_0814acec, 6137, 1, 1);
            ret = 7;
        }
    }
    return ret;
}

int sRecorder_CBDeleteMemo(void *param, struct GCFStruct *call)
{
    struct sRecorder *rec = param;
    int ret = 0;
    struct GCFStruct *resp = 0;
    const char *error = s_0814e16c;
    char *group = 0;
    char *name = 0;
    int inUse = 0;

    if (rec == 0) {
        CDC_ThrowMsg(0, s_08151d04, s_0814acec, 11915, 1, 1);
        ret = 1;
    } else if (call == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08151d40, s_0814acec, 11921, 1, 1);
        ret = 1;
    } else if (call->type != 1) {
        CDC_ThrowMsg(rec->cdispatcher, s_08151d80, s_0814acec, 11927, 1, 1);
        ret = 1;
    } else if (GCFStruct_CreateRespHeader(call, &resp) != 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08151dbc, s_0814acec, 11936, 1, 1);
        ret = 1;
    } else {
        if (StarRec_PAL_MutexWait(rec->mutex) != 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_08151dfc, s_0814acec, 11947, 1, 1);
            error = s_0814ffe8;
        } else {
            if (rec->state != 0)
                error = s_0814f7f8;
            else if (sRecorder_GCFGetStrValue(rec, call, s_08150270, &group) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_08151e38, s_0814acec, 11966, 1, 1);
                error = s_0814ffe8;
            } else if (sRecorder_GCFGetStrValue(rec, call, s_081502c4, &name) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_08151e38, s_0814acec, 11975, 1, 1);
                error = s_0814ffe8;
            } else if (sRecorder_MemoAccessCheck(rec, name, &inUse) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_08151e78, s_0814acec, 11986, 1, 1);
                error = s_0814ffe8;
            } else if (inUse == 1)
                error = s_0814f7f8;
            else if (sRecorder_MemoDelete(rec, name, group) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_08152220, s_0814acec, 12002, 1, 1);
                error = s_0814ffe8;
            }
            if (StarRec_PAL_MutexSignal(rec->mutex) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_0815225c, s_0814acec, 12013, 1, 1);
                error = s_0814ffe8;
            }
        }
        if (sRecorder_GCFSendResponse(rec, &resp, error) != 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_08152298, s_0814acec, 12023, 1, 1);
            ret = 1;
        }
        if (group != 0) {
            internStarRec_PAL_free(group);
            group = 0;
        }
        if (name != 0) {
            internStarRec_PAL_free(name);
            name = 0;
        }
        if (ret != 0 && resp != 0)
            GCFStruct_FreeGCFStruct(resp);
    }
    return ret;
}

static inline int sRecorder_GCFCreateMemoLListFV(struct sRecorder *rec, const char *group, int index, int count,
                                                 void **list)
{
    int ret = 0;
    int result = 0;
    const char *key = 0;
    const char *value = 0;
    void *item = 0;
    unsigned int len = 0;
    int i;

    if (rec == 0) {
        CDC_ThrowMsg(0, s_081524ec, s_0814acec, 7709, 1, 1);
        ret = 1;
    } else if (group == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08152530, s_0814acec, 7715, 1, 1);
        ret = 1;
    } else if (*group == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08152574, s_0814acec, 7721, 1, 1);
        ret = 1;
    } else if (index < 0) {
        CDC_ThrowMsg(rec->cdispatcher, "sRecorder_GCFCreateMemoLListFV(): invalid parameter \"iMemoIndex\".",
                     s_0814acec, 7727, 1, 1);
        ret = 1;
    } else if (list == 0) {
        CDC_ThrowMsg(rec->cdispatcher, "sRecorder_GCFCreateMemoLListFV(): invalid parameter \"ppMemoLListFV\".",
                     s_0814acec, 7733, 1, 1);
        ret = 1;
    } else if (*list != 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_081525bc, s_0814acec, 7739, 1, 1);
        ret = 1;
    } else {
        i = 0;
        while (result != 9 && ret == 0) {
            key = 0;
            value = 0;
            result = ConfigMgr_GetKeyElem(rec->persDataConfigMgr, group, i + index, &key, &len);
            switch (result) {
            case 0:
                if (i == 0) {
                    if (GCFStruct_InitListFV(list, s_08152604) != 0) {
                        CDC_ThrowMsg(rec->cdispatcher, s_08152610, s_0814acec, 7766, 1, 1);
                        ret = 7;
                    }
                }
                if (ret == 0) {
                    if (ConfigMgr_GetValueStringElem(rec->persDataConfigMgr, group, key, 1, &value, &len) != 0) {
                        CDC_ThrowMsg(rec->cdispatcher, s_08152654, s_0814acec, 7780, 1, 1);
                        ret = 7;
                    } else if (GCFStruct_InitListFV(&item, 0) != 0) {
                        CDC_ThrowMsg(rec->cdispatcher, s_08152610, s_0814acec, 7786, 1, 1);
                        ret = 7;
                    } else if (GCFStruct_AppendStringListFV(item, key) != 0) {
                        CDC_ThrowMsg(rec->cdispatcher, s_081526a0, s_0814acec, 7792, 1, 1);
                        ret = 7;
                    } else if (GCFStruct_AppendStringListFV(item, value) != 0) {
                        CDC_ThrowMsg(rec->cdispatcher, s_081526a0, s_0814acec, 7798, 1, 1);
                        ret = 7;
                    } else if (GCFStruct_AppendListFV(*list, item) != 0) {
                        CDC_ThrowMsg(rec->cdispatcher, s_081526ec, s_0814acec, 7804, 1, 1);
                        ret = 7;
                    } else {
                        item = 0;
                        if (i + 1 == count)
                            result = 9;
                    }
                }
                break;
            case 9:
                break;
            default:
                CDC_ThrowMsg(rec->cdispatcher, s_08152730, s_0814acec, 7826, 1, 1);
                ret = 7;
                break;
            }
            i++;
        }
        if (ret != 0) {
            if (item != 0)
                GCFStruct_FreeFV(item);
            if (*list != 0) {
                GCFStruct_FreeFV(*list);
                *list = 0;
            }
        }
    }
    return ret;
}

static inline int sRecorder_GCFSendLListFVResp(struct sRecorder *rec, struct GCFStruct **resp, const char *name,
                                               void **list, const char *errorName, const char *error)
{
    int ret = 0;
    void *append = 0;
    void *item = 0;
    void *empty = 0;

    if (rec == 0) {
        CDC_ThrowMsg(0, s_081527f4, s_0814acec, 8114, 1, 1);
        ret = 1;
    } else if (*resp == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08152834, s_0814acec, 8126, 1, 1);
        ret = 1;
    } else if (*name == 0 && *list == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_0815287c, s_0814acec, 8140, 1, 1);
        ret = 1;
    } else if (errorName == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_081528c4, s_0814acec, 8146, 1, 1);
        ret = 1;
    } else if (*errorName == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08152908, s_0814acec, 8152, 1, 1);
        ret = 1;
    } else if (error == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08152950, s_0814acec, 8158, 1, 1);
        ret = 1;
    } else if (*error == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08152994, s_0814acec, 8164, 1, 1);
        ret = 1;
    } else {
        if (list == 0 || *list == 0) {
            if (GCFStruct_InitListFV(&empty, name) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_08152610, s_0814acec, 8178, 1, 1);
                ret = 7;
            } else if (GCFStruct_InitListFV(&item, 0) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_08152610, s_0814acec, 8184, 1, 1);
                ret = 7;
            } else if (GCFStruct_AppendListFV(empty, item) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_081526ec, s_0814acec, 8190, 1, 1);
                ret = 7;
            } else {
                append = empty;
                item = 0;
            }
        } else
            append = *list;
        if (ret == 0) {
            if (GCFStruct_AppendFV(*resp, append) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_081529dc, s_0814acec, 8217, 1, 1);
                ret = 7;
            } else {
                if (list != 0)
                    *list = 0;
                empty = 0;
                if (GCFStruct_AppendIdentFV(*resp, errorName, error) != 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_08152a1c, s_0814acec, 8236, 1, 1);
                    ret = 7;
                } else if (CDispatcher_SendGCFStruct2Router(rec->cdispatcher, *resp) != 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_08152a60, s_0814acec, 8245, 1, 1);
                    ret = 7;
                } else
                    *resp = 0;
            }
        }
        if (ret != 0) {
            if (item != 0)
                GCFStruct_FreeFV(item);
            if (empty != 0)
                GCFStruct_FreeFV(empty);
        }
    }
    return ret;
}

int sRecorder_CBGetMemos(void *param, struct GCFStruct *call)
{
    struct sRecorder *rec = param;
    int ret = 0;
    struct GCFStruct *resp = 0;
    const char *error = s_0814e16c;
    const char *group = 0;
    int *index = 0;
    int *count = 0;
    void *list = 0;

    if (rec == 0) {
        CDC_ThrowMsg(0, s_081522d8, s_0814acec, 12102, 1, 1);
        ret = 1;
    } else if (call == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08152310, s_0814acec, 12108, 1, 1);
        ret = 1;
    } else if (call->type != 1) {
        CDC_ThrowMsg(rec->cdispatcher, s_0815234c, s_0814acec, 12114, 1, 1);
        ret = 1;
    } else if (GCFStruct_CreateRespHeader(call, &resp) != 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08152384, s_0814acec, 12123, 1, 1);
        ret = 1;
    } else {
        if (StarRec_PAL_MutexWait(rec->mutex) != 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_081523c4, s_0814acec, 12134, 1, 1);
            error = s_0814ffe8;
        } else {
            if (rec->state != 0)
                error = s_0814f7f8;
            else if (GCFStruct_GetString(call, s_08150270, &group) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_081523fc, s_0814acec, 12154, 1, 1);
                error = s_0814ffe8;
            } else if (GCFStruct_GetInteger(call, s_08152434, &index) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_08152440, s_0814acec, 12161, 1, 1);
                error = s_0814ffe8;
            } else if (GCFStruct_GetInteger(call, s_08152478, &count) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_08152440, s_0814acec, 12168, 1, 1);
                error = s_0814ffe8;
            } else if (*index < 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_08152484, s_0814acec, 12178, 1, 1);
                error = s_0814ffe8;
            } else if (*count <= 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_081524b8, s_0814acec, 12185, 1, 1);
                error = s_0814ffe8;
            } else if (rec->maxListMemos < *count) {
                CDC_ThrowMsg(rec->cdispatcher, s_081524b8, s_0814acec, 12191, 1, 1);
                error = s_0814ffe8;
            } else if (sRecorder_GCFCreateMemoLListFV(rec, group, *index, *count, &list) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_08152774, s_0814acec, 12206, 1, 1);
                error = s_0814ffe8;
            }
            if (StarRec_PAL_MutexSignal(rec->mutex) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_081527b8, s_0814acec, 12216, 1, 1);
                error = s_0814ffe8;
            }
        }
        if (sRecorder_GCFSendLListFVResp(rec, &resp, s_08152604, &list, s_0814d77c, error) != 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_08152aac, s_0814acec, 12231, 1, 1);
            ret = 1;
        }
        if (ret != 0) {
            if (resp != 0)
                GCFStruct_FreeGCFStruct(resp);
            if (list != 0)
                GCFStruct_FreeFV(list);
        }
    }
    return ret;
}

int sRecorder_CBGetVersion(void *param, struct GCFStruct *call)
{
    struct sRecorder *rec = param;
    int ret = 0;
    struct GCFStruct *resp = 0;
    void *list = 0;
    void *item = 0;

    if (rec == 0) {
        CDC_ThrowMsg(0, s_08152aec, s_0814acec, 12301, 1, 1);
        ret = 1;
    } else if (call == 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08152b28, s_0814acec, 12307, 1, 1);
        ret = 1;
    } else if (call->type != 1) {
        CDC_ThrowMsg(rec->cdispatcher, s_08152b68, s_0814acec, 12313, 1, 1);
        ret = 1;
    } else if (GCFStruct_CreateRespHeader(call, &resp) != 0) {
        CDC_ThrowMsg(rec->cdispatcher, s_08152ba4, s_0814acec, 12322, 1, 1);
        ret = 1;
    } else {
        if (GCFStruct_InitListFV(&list, s_08152be4) != 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_08152bf8, s_0814acec, 12332, 1, 1);
            ret = 1;
        } else if (GCFStruct_InitListFV(&item, 0) != 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_08152bf8, s_0814acec, 12339, 1, 1);
            ret = 1;
        } else if (GCFStruct_AppendStringListFV(item, s_08152c34) != 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_08152c3c, s_0814acec, 12346, 1, 1);
            ret = 1;
        } else if (GCFStruct_AppendStringListFV(item, s_08152c80) != 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_08152c3c, s_0814acec, 12353, 1, 1);
            ret = 1;
        } else if (GCFStruct_AppendListFV(list, item) != 0) {
            CDC_ThrowMsg(rec->cdispatcher, s_08152c88, s_0814acec, 12360, 1, 1);
            ret = 1;
        } else {
            item = 0;
            if (GCFStruct_AppendFV(resp, list) != 0) {
                CDC_ThrowMsg(rec->cdispatcher, s_08152cc4, s_0814acec, 12372, 1, 1);
                ret = 1;
            } else {
                list = 0;
                if (GCFStruct_InitListFV(&list, s_08152cfc) != 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_08152bf8, s_0814acec, 12387, 1, 1);
                    ret = 1;
                } else if (GCFStruct_InitListFV(&item, 0) != 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_08152bf8, s_0814acec, 12394, 1, 1);
                    ret = 1;
                } else if (GCFStruct_AppendListFV(list, item) != 0) {
                    CDC_ThrowMsg(rec->cdispatcher, s_08152c88, s_0814acec, 12401, 1, 1);
                    ret = 1;
                } else {
                    item = 0;
                    if (GCFStruct_AppendFV(resp, list) != 0) {
                        CDC_ThrowMsg(rec->cdispatcher, s_08152cc4, s_0814acec, 12413, 1, 1);
                        ret = 1;
                    } else {
                        list = 0;
                        if (GCFStruct_AppendIdentFV(resp, s_08152d10, s_08152d24) != 0) {
                            CDC_ThrowMsg(rec->cdispatcher, s_08152d2c, s_0814acec, 12427, 1, 1);
                            ret = 1;
                        } else if (CDispatcher_SendGCFStruct2Router(rec->cdispatcher, resp) != 0) {
                            CDC_ThrowMsg(rec->cdispatcher, s_08152d68, s_0814acec, 12436, 1, 1);
                            ret = 1;
                        } else
                            resp = 0;
                    }
                }
            }
        }
    }
    if (ret != 0) {
        if (item != 0)
            GCFStruct_FreeFV(item);
        if (list != 0)
            GCFStruct_FreeFV(list);
        if (resp != 0)
            GCFStruct_FreeGCFStruct(resp);
    }
    return ret;
}
