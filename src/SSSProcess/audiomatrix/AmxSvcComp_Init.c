/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "amxsvccomp.h"

struct AmxDefaultLink {
    const char *input;
    const char *output;
};

struct AmxDefaultMode {
    const char *name;
    const struct AmxDefaultLink *links;
};

void *internStarRec_PAL_calloc(unsigned int n, unsigned int size);
unsigned int StarRec_PAL_strlen(const char *s);
char *StarRec_PAL_strncpy(char *dst, const char *src, unsigned int n);
int StarRec_PAL_MutexInit(void **mutex);
int ConfigMgr_GetKeyElem(void *mgr, const char *prefix, int elem, const char **key, unsigned int *len);
int ConfigMgr_GetValueStringElem(void *mgr, const char *prefix, const char *key, int elem, const char **value,
                                 unsigned int *len);
int ConfigMgr_GetValueIntegerElemDef(void *mgr, const char *prefix, const char *key, int elem, int min, int max,
                                     int def, int *value);
int CDispatcher_AddCallMsgListener(void *cdispatcher, const char *svc, const char *name, const char *in,
                                   const char *out, int (*fn)(void *data, void *message), void *data);
int CDispatcher_AddCtrlMsgListener(void *cdispatcher, const char *svc, int type, int (*fn)(int a0, int a1), void *data);
int Prompt_778(int a0, int a1) __asm__("FUN_0806e8b0");
int AudioMatrix_Create(struct AmxSvcComp *comp, struct AmxModeData *modes, int poolSize, int incSize,
                       int depth) __asm__("FUN_080f627c");
int AudioMatrix_StartMatrix(void *matrix) __asm__("FUN_080f6c60");
int AmxSvcComp_Init(struct AmxSvcComp **pcomp, void *cdispatcher, void *configMgr,
                    struct AmxModule *params) __asm__("FUN_0806e908");

extern char s_0813f184[], s_08140858[], s_0814088c[], s_081408c4[], s_081408f4[], s_08140900[], s_08140940[],
    s_08140980[], s_081409c8[], s_08140a38[], s_08140a7c[], s_08140abc[], s_08140b00[], s_08140b38[], s_08140b7c[],
    s_08140bc0[], s_08140c08[], s_08140c18[], s_08140c50[], s_08140c94[], s_08140cd4[], s_08140d24[], s_08140d68[],
    s_08140dac[], s_08140df0[], s_08140e38[], s_08140e78[], s_08140ebc[], s_08140f00[], s_08140f48[], s_08140f94[],
    s_08140fd8[], s_0814101c[], s_08141060[], s_081410a8[], s_081410ec[], s_08141130[], s_08141178[], s_081411b0[],
    s_081411fc[], s_08141240[], s_0814128c[], s_081412d0[], s_08141314[], s_0814134c[], s_08141398[], s_081413d8[],
    s_081413e8[], s_08141428[], s_08141438[], s_0814144c[], s_0814147c[], s_081414b0[], s_081414ec[], s_08141508[],
    s_0814154c[], s_08141560[], s_0814156c[], s_081415c4[], s_081415c8[], s_081415e0[], s_081415fc[], s_0814163c[],
    s_081416b4[], s_081416cc[], s_08141718[], s_08141754[], s_0814179c[], s_081417d8[];

static inline int sAmxSvcComp_SetConfigModeList(struct AmxSvcComp *comp, void *configMgr)
{
    int ret = 0;
    char *prefix = 0;
    struct AmxModeData *data = 0;
    struct AmxLink *link = 0;
    char *str = 0;
    const char *key = 0;
    unsigned int len = 0;
    int err;
    int elem;
    unsigned int i;

    len = StarRec_PAL_strlen(comp->module->name);
    len += StarRec_PAL_strlen(s_081408f4);
    prefix = internStarRec_PAL_calloc(len + 1, 1);
    if (prefix == 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_08140900);
        ret = 6;
    } else {
        StarRec_PAL_strncpy(prefix, comp->module->name, StarRec_PAL_strlen(comp->module->name));
        StarRec_PAL_strncpy(prefix + StarRec_PAL_strlen(comp->module->name), s_081408f4,
                            StarRec_PAL_strlen(s_081408f4));
        elem = 0;
        do {
            key = 0;
            len = 0;
            err = ConfigMgr_GetKeyElem(configMgr, prefix, elem, &key, &len);
            if (err != 0) {
                if (err != 9) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_08140940);
                    ret = 2;
                }
            } else {
                data = internStarRec_PAL_calloc(1, sizeof(*data));
                if (data == 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_08140900);
                    ret = 6;
                } else {
                    data->f8[1] = 0;
                    data->name = internStarRec_PAL_calloc(len + 1, 1);
                    if (data->name == 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_08140900);
                        ret = 6;
                    } else {
                        StarRec_PAL_strncpy(data->name, key, len);
                        i = 0;
                        while (err != 9 && ret == 0) {
                            key = 0;
                            len = 0;
                            err = ConfigMgr_GetValueStringElem(configMgr, prefix, data->name, i, &key, &len);
                            if (err != 0) {
                                if (err != 9) {
                                    CDispatcher_SendError2Router(comp->cdispatcher, s_08140980);
                                    ret = 2;
                                }
                            } else {
                                if (i % 2 == 0)
                                    link = internStarRec_PAL_calloc(1, sizeof(*link));
                                if (link == 0) {
                                    CDispatcher_SendError2Router(comp->cdispatcher, s_08140900);
                                    ret = 2;
                                } else {
                                    str = internStarRec_PAL_calloc(len + 1, 1);
                                    if (str == 0) {
                                        CDispatcher_SendError2Router(comp->cdispatcher, s_08140900);
                                        ret = 6;
                                    } else {
                                        StarRec_PAL_strncpy(str, key, len);
                                        if (i % 2 == 0) {
                                            link->input = str;
                                        } else {
                                            link->output = str;
                                            link->next = data->links;
                                            data->links = link;
                                            link = 0;
                                        }
                                        str = 0;
                                    }
                                }
                            }
                            i++;
                        }
                        if (err == 9 && ret == 0) {
                            if (i % 2 == 0) {
                                CDispatcher_SendError2Router(comp->cdispatcher, s_081409c8);
                                ret = 2;
                            } else {
                                data->next = comp->modeData;
                                comp->modeData = data;
                                data = 0;
                            }
                        }
                        err = 0;
                    }
                }
            }
            elem++;
        } while (err != 9 && ret == 0);
    }
    if (prefix != 0)
        internStarRec_PAL_free(prefix);
    if (ret != 0) {
        if (str != 0)
            internStarRec_PAL_free(str);
        if (link != 0)
            sAmxSvcComp_FreeLinks(&link);
        if (data != 0)
            sAmxSvcComp_FreeModeData(&data);
        if (comp != 0 && comp->modeData != 0)
            sAmxSvcComp_FreeModeData(&comp->modeData);
    }
    return ret;
}

static inline int sAmxSvcComp_SetDefaultModeList(struct AmxSvcComp *comp)
{
    int ret = 0;
    const struct AmxDefaultMode *mode;
    const struct AmxDefaultLink *def;
    struct AmxModeData *data = 0;
    struct AmxModeData *entry;
    struct AmxLink *link = 0;
    int found;

    if (comp == 0) {
        ret = 1;
    } else {
        mode = comp->module->f4[1];
        while (mode != 0 && mode->name != 0 && ret == 0) {
            entry = comp->modeData;
            found = 0;
            while (entry != 0 && found != 1) {
                if (StarRec_PAL_strcmp(mode->name, entry->name) == 0)
                    found = 1;
                else
                    entry = entry->next;
            }
            if (found == 0) {
                data = internStarRec_PAL_calloc(1, sizeof(*data));
                if (data == 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_08140a7c);
                    ret = 6;
                } else {
                    data->f8[1] = 0;
                    data->name = internStarRec_PAL_calloc(StarRec_PAL_strlen(mode->name) + 1, 1);
                    if (data->name == 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_08140a7c);
                        ret = 6;
                    } else {
                        StarRec_PAL_strncpy(data->name, mode->name, StarRec_PAL_strlen(mode->name));
                        def = mode->links;
                        while (def != 0 && def->input != 0 && ret == 0) {
                            link = internStarRec_PAL_calloc(1, sizeof(*link));
                            if (link == 0) {
                                CDispatcher_SendError2Router(comp->cdispatcher, s_08140a7c);
                                ret = 6;
                            } else if ((link->input =
                                            internStarRec_PAL_calloc(StarRec_PAL_strlen(def->input) + 1, 1)) == 0) {
                                CDispatcher_SendError2Router(comp->cdispatcher, s_08140a7c);
                                ret = 6;
                            } else if ((link->output =
                                            internStarRec_PAL_calloc(StarRec_PAL_strlen(def->output) + 1, 1)) == 0) {
                                CDispatcher_SendError2Router(comp->cdispatcher, s_08140a7c);
                                ret = 6;
                            } else {
                                StarRec_PAL_strncpy(link->input, def->input, StarRec_PAL_strlen(def->input));
                                StarRec_PAL_strncpy(link->output, def->output, StarRec_PAL_strlen(def->output));
                                link->next = data->links;
                                data->links = link;
                                link = 0;
                                def++;
                            }
                        }
                        data->next = comp->modeData;
                        comp->modeData = data;
                        data = 0;
                    }
                }
                if (ret != 0) {
                    if (link != 0) {
                        if (link->input != 0)
                            internStarRec_PAL_free(link->input);
                        if (link->output != 0)
                            internStarRec_PAL_free(link->output);
                        internStarRec_PAL_free(link);
                    }
                    if (data != 0)
                        sAmxSvcComp_FreeModeData(&data);
                    if (comp->modeData != 0)
                        sAmxSvcComp_FreeModeData(&comp->modeData);
                }
            }
            mode++;
        }
    }
    return ret;
}

static inline int sAmxSvcComp_SetModeData(struct AmxSvcComp *comp, void *configMgr)
{
    int ret;

    if (comp == 0) {
        ret = 1;
    } else if ((ret = sAmxSvcComp_SetConfigModeList(comp, configMgr)) != 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_08140a38);
    } else {
        ret = sAmxSvcComp_SetDefaultModeList(comp);
        if (ret != 0)
            CDispatcher_SendError2Router(comp->cdispatcher, s_08140abc);
    }
    return ret;
}

static inline int sAmxSvcComp_ConfigGetStringElem(struct AmxSvcComp *comp, void *configMgr, const char *prefix,
                                                  const char *key, int elem, char **str)
{
    int ret = 0;
    const char *value = 0;
    unsigned int len = 0;
    int err;

    if (comp == 0) {
        CDC_ThrowMsg(0, s_08140f94, s_0813f184, 419, 1, 1);
        ret = 1;
    } else if (configMgr == 0) {
        CDC_ThrowMsg(comp->cdispatcher, s_08140fd8, s_0813f184, 425, 1, 1);
        ret = 1;
    } else if (prefix == 0) {
        CDC_ThrowMsg(comp->cdispatcher, s_0814101c, s_0813f184, 431, 1, 1);
        ret = 1;
    } else if (*prefix == 0) {
        CDC_ThrowMsg(comp->cdispatcher, s_08141060, s_0813f184, 437, 1, 1);
        ret = 1;
    } else if (key == 0) {
        CDC_ThrowMsg(comp->cdispatcher, s_081410a8, s_0813f184, 443, 1, 1);
        ret = 1;
    } else if (*key == 0) {
        CDC_ThrowMsg(comp->cdispatcher, s_081410ec, s_0813f184, 449, 1, 1);
        ret = 1;
    } else if (str == 0) {
        ret = 1;
    } else if (*str != 0) {
        CDC_ThrowMsg(comp->cdispatcher, s_08141130, s_0813f184, 461, 1, 1);
        ret = 1;
    } else {
        err = ConfigMgr_GetValueStringElem(configMgr, prefix, key, elem, &value, &len);
        switch (err) {
        case 0:
            *str = internStarRec_PAL_calloc(len + 1, 1);
            if (*str == 0) {
                CDC_ThrowMsg(comp->cdispatcher, s_08141178, s_0813f184, 491, 1, 1);
                ret = 6;
            } else {
                StarRec_PAL_strncpy(*str, value, len);
            }
            break;
        case 9:
            ret = 3;
            break;
        default:
            CDC_ThrowMsg(comp->cdispatcher, s_081411b0, s_0813f184, 511, 1, 1);
            ret = 2;
            break;
        }
    }
    return ret;
}

static inline int sAmxSvcComp_CreateModeNameList(struct AmxSvcComp *comp, void *configMgr, const char *prefix,
                                                 const char *key, struct AmxModeData *refModes,
                                                 struct AmxModeName **list)
{
    int ret = 0;
    struct AmxModeData *data = 0;
    char *str = 0;
    struct AmxModeName *entry = 0;
    int done = 0;
    int elem;

    if (comp == 0) {
        CDC_ThrowMsg(0, s_08140d24, s_0813f184, 591, 1, 1);
        ret = 1;
    } else if (configMgr == 0) {
        CDC_ThrowMsg(comp->cdispatcher, s_08140d68, s_0813f184, 597, 1, 1);
        ret = 1;
    } else if (prefix == 0) {
        CDC_ThrowMsg(comp->cdispatcher, s_08140dac, s_0813f184, 603, 1, 1);
        ret = 1;
    } else if (*prefix == 0) {
        CDC_ThrowMsg(comp->cdispatcher, s_08140df0, s_0813f184, 609, 1, 1);
        ret = 1;
    } else if (key == 0) {
        CDC_ThrowMsg(comp->cdispatcher, s_08140e38, s_0813f184, 615, 1, 1);
        ret = 1;
    } else if (*key == 0) {
        CDC_ThrowMsg(comp->cdispatcher, s_08140e78, s_0813f184, 621, 1, 1);
        ret = 1;
    } else if (refModes == 0) {
        CDC_ThrowMsg(comp->cdispatcher, s_08140ebc, s_0813f184, 627, 1, 1);
        ret = 1;
    } else if (list == 0) {
        CDC_ThrowMsg(comp->cdispatcher, s_08140f00, s_0813f184, 633, 1, 1);
        ret = 1;
    } else if (*list != 0) {
        CDC_ThrowMsg(comp->cdispatcher, s_08140f48, s_0813f184, 639, 1, 1);
        ret = 1;
    } else {
        elem = 0;
        do {
            ret = sAmxSvcComp_ConfigGetStringElem(comp, configMgr, prefix, key, elem, &str);
            if (ret != 0) {
                if (ret == 3) {
                    if (elem == 0) {
                        CDC_ThrowMsg(comp->cdispatcher, s_081411fc, s_0813f184, 665, 1, 1);
                    } else {
                        ret = 0;
                        done = 1;
                    }
                } else {
                    CDC_ThrowMsg(comp->cdispatcher, s_08141240, s_0813f184, 677, 1, 1);
                }
            }
            if (ret == 0 && done != 1) {
                ret = sAmxSvcComp_GetModeData(comp, str, &data);
                if (ret != 0) {
                    if (ret == 3)
                        CDC_ThrowMsg(comp->cdispatcher, s_0814128c, s_0813f184, 692, 1, 1);
                    else
                        CDC_ThrowMsg(comp->cdispatcher, s_081412d0, s_0813f184, 696, 1, 1);
                } else {
                    entry = internStarRec_PAL_calloc(1, sizeof(*entry));
                    if (entry == 0) {
                        CDC_ThrowMsg(comp->cdispatcher, s_08141314, s_0813f184, 712, 1, 1);
                        ret = 6;
                    } else {
                        entry->name = str;
                        entry->next = *list;
                        *list = entry;
                        entry = 0;
                        str = 0;
                        data = 0;
                    }
                }
            }
            elem++;
        } while (done != 1 && ret == 0);
        if (ret != 0) {
            if (str != 0) {
                internStarRec_PAL_free(str);
                str = 0;
            }
            if (entry != 0)
                internStarRec_PAL_free(entry);
            if (*list != 0)
                sAmxSvcComp_FreeModeNameList(comp, list);
        }
    }
    return ret;
}

static inline int sAmxSvcComp_CreateMultiModeList(struct AmxSvcComp *comp, void *configMgr, struct AmxModeData *modes)
{
    int ret = 0;
    int err;
    struct AmxModeData *data = 0;
    struct AmxMultiMode *mode = 0;
    char *prefix;
    int elem;
    struct AmxMultiMode *multi = 0;
    const char *key = 0;
    unsigned int len = 0;

    if (comp == 0) {
        CDC_ThrowMsg(0, s_08140b38, s_0813f184, 1417, 1, 1);
        ret = 1;
    } else if (configMgr == 0) {
        CDC_ThrowMsg(comp->cdispatcher, s_08140b7c, s_0813f184, 1423, 1, 1);
        ret = 1;
    } else if (modes == 0) {
        CDC_ThrowMsg(comp->cdispatcher, s_08140bc0, s_0813f184, 1429, 1, 1);
        ret = 1;
    } else {
        len = StarRec_PAL_strlen(comp->module->name);
        len += StarRec_PAL_strlen(s_08140c08);
        prefix = internStarRec_PAL_calloc(len + 1, 1);
        if (prefix == 0) {
            CDC_ThrowMsg(comp->cdispatcher, s_08140c18, s_0813f184, 1448, 1, 1);
            ret = 6;
        } else {
            StarRec_PAL_strncpy(prefix, comp->module->name, StarRec_PAL_strlen(comp->module->name));
            StarRec_PAL_strncpy(prefix + StarRec_PAL_strlen(comp->module->name), s_08140c08,
                                StarRec_PAL_strlen(s_08140c08));
            elem = 0;
            do {
                key = 0;
                len = 0;
                err = ConfigMgr_GetKeyElem(configMgr, prefix, elem, &key, &len);
                if (err != 0 && err != 9) {
                    CDC_ThrowMsg(comp->cdispatcher, s_08140c50, s_0813f184, 1478, 1, 1);
                    ret = 2;
                }
                if (err == 0) {
                    mode = internStarRec_PAL_calloc(1, sizeof(*mode));
                    if (mode == 0) {
                        CDC_ThrowMsg(comp->cdispatcher, s_08140c18, s_0813f184, 1494, 1, 1);
                        ret = 6;
                    } else {
                        mode->name = internStarRec_PAL_calloc(len + 1, 1);
                        if (mode->name == 0) {
                            CDC_ThrowMsg(comp->cdispatcher, s_08140c18, s_0813f184, 1510, 1, 1);
                            ret = 6;
                        } else {
                            StarRec_PAL_strncpy(mode->name, key, len);
                            if (sAmxSvcComp_GetMultiMode(comp, mode->name, &multi) != 3) {
                                CDC_ThrowMsg(comp->cdispatcher, s_08140c94, s_0813f184, 1530, 1, 1);
                                ret = 2;
                            } else if (sAmxSvcComp_GetModeData(comp, mode->name, &data) != 3) {
                                CDC_ThrowMsg(comp->cdispatcher, s_08140cd4, s_0813f184, 1538, 1, 1);
                                ret = 2;
                            } else {
                                ret = sAmxSvcComp_CreateModeNameList(comp, configMgr, prefix, mode->name, modes,
                                                                     &mode->modes);
                                if (ret != 0) {
                                    CDC_ThrowMsg(comp->cdispatcher, s_0814134c, s_0813f184, 1556, 1, 1);
                                } else {
                                    mode->next = comp->multiModes;
                                    comp->multiModes = mode;
                                    mode = 0;
                                }
                            }
                        }
                    }
                }
                elem++;
            } while (err != 9 && ret == 0);
        }
        if (prefix != 0)
            internStarRec_PAL_free(prefix);
        if (ret != 0) {
            if (mode != 0) {
                if (mode->name != 0) {
                    internStarRec_PAL_free(mode->name);
                    mode->name = 0;
                }
                if (mode->modes != 0)
                    sAmxSvcComp_FreeModeNameList(comp, &mode->modes);
            }
            if (comp->multiModes != 0)
                sAmxSvcComp_FreeMultiModeList(comp);
        }
    }
    return ret;
}

static inline int sAmxSvcComp_RegisterSvcCallCbs(struct AmxSvcComp *comp)
{
    int ret = 0;

    if (CDispatcher_AddCallMsgListener(comp->cdispatcher, comp->module->name, s_081414ec, s_08141508, s_081414b0,
                                       sAmxSvcComp_CbSetModeLayer, comp) != 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_081416cc);
        ret = 1;
    } else if (CDispatcher_AddCallMsgListener(comp->cdispatcher, comp->module->name, s_0814154c, s_08141560, s_081414b0,
                                              sAmxSvcComp_CbSetMode, comp) != 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_081416cc);
        ret = 1;
    } else if (CDispatcher_AddCallMsgListener(comp->cdispatcher, comp->module->name, s_081415c8, s_081415c4, s_0814156c,
                                              sAmxSvcComp_CbGetNodes, comp) != 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_081416cc);
        ret = 1;
    } else if (CDispatcher_AddCallMsgListener(comp->cdispatcher, comp->module->name, s_081415e0, s_081415fc, s_081414b0,
                                              sAmxSvcComp_CbSetMonitoring, comp) != 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_081416cc);
        ret = 1;
    } else if (CDispatcher_AddCallMsgListener(comp->cdispatcher, comp->module->name, s_081416b4, s_081415c4, s_0814163c,
                                              sAmxSvcComp_CbGetVersion, comp) != 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_081416cc);
        ret = 1;
    }
    return ret;
}

static inline int sAmxSvcComp_RegisterSvcCtrlCbs(struct AmxSvcComp *comp)
{
    int ret = 0;

    if (CDispatcher_AddCtrlMsgListener(comp->cdispatcher, comp->module->name, 12, Prompt_778, comp) != 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_08141754);
        ret = 1;
    }
    return ret;
}

int AmxSvcComp_Init(struct AmxSvcComp **pcomp, void *cdispatcher, void *configMgr, struct AmxModule *params)
{
    int ret = 0;
    struct AmxSvcComp *comp = 0;
    int poolSize = 0;
    int incSize = 0;
    int depth = 0;

    if (pcomp == 0) {
        ret = 1;
    } else if (cdispatcher == 0) {
        ret = 1;
    } else if (configMgr == 0) {
        CDispatcher_SendError2Router(cdispatcher, s_08140858);
        ret = 1;
    } else if (params == 0) {
        CDispatcher_SendError2Router(cdispatcher, s_0814088c);
        ret = 1;
    } else {
        comp = internStarRec_PAL_calloc(1, sizeof(*comp));
        if (comp == 0) {
            CDispatcher_SendError2Router(cdispatcher, s_081408c4);
            ret = 1;
        } else {
            comp->cdispatcher = cdispatcher;
            comp->module = params;
            if (sAmxSvcComp_SetModeData(comp, configMgr) != 0) {
                CDispatcher_SendError2Router(cdispatcher, s_08140b00);
                ret = 1;
            } else if (sAmxSvcComp_CreateMultiModeList(comp, configMgr, comp->modeData) != 0) {
                CDispatcher_SendError2Router(cdispatcher, s_08141398);
                ret = 1;
            } else if (ConfigMgr_GetValueIntegerElemDef(configMgr, comp->module->name, s_081413d8, 0, 512, 512000,
                                                        51200, &poolSize) != 0) {
                CDispatcher_SendError2Router(cdispatcher, s_081413e8);
                ret = 1;
            } else if (ConfigMgr_GetValueIntegerElemDef(configMgr, comp->module->name, s_08141428, 0, 512, 51200, 5120,
                                                        &incSize) != 0) {
                CDispatcher_SendError2Router(cdispatcher, s_081413e8);
                ret = 1;
            } else if (ConfigMgr_GetValueIntegerElemDef(configMgr, comp->module->name, s_08141438, 0, 10, 100000, 1000,
                                                        &depth) != 0) {
                CDispatcher_SendError2Router(cdispatcher, s_081413e8);
                ret = 1;
            } else if (AudioMatrix_Create(comp, comp->modeData, poolSize, incSize, depth) != 0) {
                CDispatcher_SendError2Router(cdispatcher, s_0814144c);
                ret = 1;
            } else if (AudioMatrix_StartMatrix(comp->matrix) != 0) {
                CDispatcher_SendError2Router(cdispatcher, s_0814147c);
                ret = 1;
            } else if (sAmxSvcComp_RegisterSvcCallCbs(comp) != 0) {
                CDispatcher_SendError2Router(cdispatcher, s_08141718);
                ret = 1;
            } else if (sAmxSvcComp_RegisterSvcCtrlCbs(comp) != 0) {
                CDispatcher_SendError2Router(cdispatcher, s_0814179c);
                ret = 1;
            } else if (StarRec_PAL_MutexInit(&comp->mutex) != 0) {
                CDispatcher_SendError2Router(cdispatcher, s_081417d8);
                ret = 1;
            } else {
                *pcomp = comp;
            }
        }
    }
    if (ret != 0 && comp != 0) {
        if (comp->matrix != 0)
            AudioMatrix_DeInit(&comp->matrix);
        if (comp->modeData != 0)
            sAmxSvcComp_FreeModeData(&comp->modeData);
        if (comp->mutex != 0)
            StarRec_PAL_MutexDeInit(&comp->mutex);
        if (comp->multiModes != 0)
            sAmxSvcComp_FreeMultiModeList(comp);
        internStarRec_PAL_free(comp);
    }
    return ret;
}
