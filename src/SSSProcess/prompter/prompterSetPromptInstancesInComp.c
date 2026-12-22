/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "prompter.h"

struct AmxInpChannel {
    void *f0[10];
    int (*setMuxType)(struct AmxInpChannel *channel, int type);
    int (*setSampleRate)(struct AmxInpChannel *channel, unsigned int rate);
    int (*setNumChannels)(struct AmxInpChannel *channel, int channels);
    int (*setFrameSize)(struct AmxInpChannel *channel, unsigned int size);
};

int ConfigMgr_GetValueStringElem(void *mgr, const char *section, const char *key, int elem, const char **value,
        int *len);
int AmxSvcComp_AddInputChannel(void *amx, const char *name, struct PromptChannel **channel) __asm__("FUN_0806f9a0");
int StarRec_DynArray_Inc(void *a, int n);
int StarRec_DynArray_Set(void *a, unsigned int i, void *item);
int StarRec_LL_addLast(void *l, void *item);
void cbprompter_PreAMXModeSwitch(void *arg, const char *newMode) __asm__("FUN_08060de0");
int prompterInitPromptInst(struct PromptComp *comp, struct PromptInst **out, int index) __asm__("FUN_08054c9c");
int prompterDeInitPromptInst(struct PromptInst **pinst) __asm__("FUN_08056500");
int prompterInitConceptPrompting(struct PromptComp *comp, struct PromptInst *inst,
        void *configMgr) __asm__("FUN_080584cc");
struct PromptDomain *prompterCreatePreProcDataDomainArrayElem(struct PromptInst *inst, void *config,
        const char *domain, const char *mode) __asm__("FUN_08055c9c");
int prompterRegisterPrompterInstance(struct PromptComp *comp, struct PromptInst *inst,
        const char *name) __asm__("FUN_08055ef8");
int prompterSetPromptInstancesInComp(struct PromptComp *comp, void *configMgr) __asm__("FUN_080587d8");

extern char s_0811e534[], s_08123a28[], s_08123a84[], s_08123ae8[], s_08123b48[], s_08123b8c[], s_08123be8[],
        s_08123c3c[], s_08123c94[], s_08123ce8[], s_08123d3c[], s_08123d90[], s_08123dd4[], s_08123de0[], s_08123e24[],
        s_08123e78[], s_08123ecc[], s_08123f0c[], s_08123f24[], s_08123f64[], s_08123fb4[], s_08123ff8[], s_08124048[],
        s_08124098[], s_081240e0[], s_0812411c[], s_08124160[], s_081241ac[], s_08124204[], s_08124244[], s_08124288[],
        s_081242d0[], s_08124314[], s_08124360[], s_081243a0[], s_081243fc[], s_08124450[], s_081244a4[], s_081244fc[],
        s_08124544[], s_0812458c[], s_081245d0[], s_0812461c[], s_08124658[], s_081246a8[], s_081246e8[], s_08124738[],
        s_08124778[], s_081247c8[], s_08124808[], s_08124844[], s_0812488c[], s_081248d4[], s_08124928[], s_08124964[],
        s_081249a0[], s_081249ec[], s_08124a50[], s_08124abc[], s_08124b24[], s_08124b70[], s_08124bc4[], s_08124c18[],
        s_08124c78[], s_08124cc0[], s_08124cc8[], s_08124d10[], s_08124d60[], s_08124db8[], s_08124e10[], s_08124e60[],
        s_08124ea8[], s_08124ef4[], s_08124f48[], s_08124fa8[], s_08124ff0[], s_0812503c[], s_0812508c[], s_081250d8[],
        s_0812512c[], s_08125174[], s_081251e4[], s_08125238[], s_08125294[], s_081252dc[], s_08125338[], s_08125384[],
        s_081253e4[], s_08125430[], s_0812548c[], s_081254d8[], s_08125520[], s_08125578[], s_081255cc[], s_0812562c[],
        s_08125678[], s_081256c0[], s_08125708[], s_08125768[], s_081257c0[], s_08125800[], s_08125864[], s_081258c8[],
        s_08125920[];

static inline int prompterGetConfigPrompterInstanceName(struct PromptComp *comp, dynstring_t *name, int index)
{
    int ret = 1;

    if (comp->cdispatcher == 0) {
        ret = 6;
    } else if (name == 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_08123d3c);
        ret = 6;
    } else if (dynstring_reset(name) != 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_08123d90);
        ret = 9;
    } else if (dynstring_append(name, s_08123dd4, index) != 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_08123de0);
        ret = 9;
    }
    return ret;
}

static inline int prompterGetConfigAMXInpChannelName(struct PromptComp *comp, dynstring_t *name, int index)
{
    int ret = 1;

    if (comp->cdispatcher == 0) {
        ret = 6;
    } else if (name == 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_08123e78);
        ret = 6;
    } else if (dynstring_reset(name) != 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_08123ecc);
        ret = 9;
    } else if (dynstring_append(name, s_08123f0c, index) != 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_08123f24);
        ret = 9;
    }
    return ret;
}

static inline int prompterCreatePromptInstance(struct PromptComp *comp, struct PromptInst *inst, const char *instName,
        const char *channelName)
{
    int ret = 1;
    int err;
    unsigned int len;

    if (comp->cdispatcher == 0) {
        ret = 6;
    } else if (comp->instances == 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_081243a0);
        ret = 6;
    } else if (inst->f72 == 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_081243fc);
        ret = 6;
    } else if (inst->channel != 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_08124450);
        ret = 6;
    } else if (inst->name != 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_081244a4);
        ret = 6;
    } else if (instName == 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_081244fc);
        ret = 6;
    } else if (channelName == 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_08124544);
        ret = 6;
    } else if (AmxSvcComp_AddInputChannel(inst->f72, channelName, &inst->channel) != 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_0812458c);
        ret = 9;
    } else if (((struct AmxInpChannel *)inst->channel)->setMuxType == 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_081245d0);
        ret = 9;
    } else if (((struct AmxInpChannel *)inst->channel)->setMuxType(((struct AmxInpChannel *)inst->channel), 2) != 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_0812461c);
        ret = 9;
    } else if (((struct AmxInpChannel *)inst->channel)->setSampleRate == 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_08124658);
        ret = 9;
    } else if (((struct AmxInpChannel *)inst->channel)->setSampleRate(((struct AmxInpChannel *)inst->channel),
            (unsigned short)inst->f188) != 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_081246a8);
        ret = 9;
    } else if (((struct AmxInpChannel *)inst->channel)->setNumChannels == 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_081246e8);
        ret = 9;
    } else if (((struct AmxInpChannel *)inst->channel)->setNumChannels(((struct AmxInpChannel *)inst->channel), 1)
            != 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_08124738);
        ret = 9;
    } else if (((struct AmxInpChannel *)inst->channel)->setFrameSize == 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_08124778);
        ret = 9;
    } else if ((err = ((struct AmxInpChannel *)inst->channel)->setFrameSize(((struct AmxInpChannel *)inst->channel),
            inst->f184)) != 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_081247c8);
        ret = 9;
    } else {
        if ((inst->modeSwitchCbSet = comp->f44) == 1) {
            if (inst->channel->setModeSwitchCb(inst->channel, (int)cbprompter_PreAMXModeSwitch, (int)inst, 0, 0) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_08124808);
            }
        }
        if (prompterRegisterPrompterInstance(comp, inst, instName) != 1) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_08124844);
            ret = 9;
        } else if ((len = StarRec_PAL_strlen(instName)) == 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812488c);
            ret = 9;
        } else if ((inst->name = internStarRec_PAL_calloc(len + 1, 1)) == 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_081248d4);
            ret = 9;
        } else if (StarRec_PAL_strcpy((char *)inst->name, instName) == 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_08124928);
            ret = 9;
        } else if (StarRec_LL_addLast(comp->instances, inst) != 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_08124964);
            ret = 9;
        }
    }
    return ret;
}

static inline int prompterCreatePromptInstanceFromSubConfig(struct PromptComp *comp, void *configMgr,
        const char *instName, const char *channelName, int index, int *created)
{
    struct PromptInst *inst = 0;
    dynstring_t *subName = 0;
    struct PromptDomain *elem = 0;
    const char *value = 0;
    char *domain = 0;
    char *mode = 0;
    int valueLen = 0;
    unsigned int size = 0;
    int elemIndex;
    int subIndex = 0;
    int done = 0;
    int getErr;
    int ret = 1;
    int err;
    unsigned int len;

    if (comp->cdispatcher == 0) {
        ret = 6;
    } else if (comp->params == 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_081249ec);
        ret = 6;
    } else if (comp->params->svcName == 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_08124a50);
        ret = 6;
    } else if (comp->instances == 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_08124abc);
        ret = 6;
    } else if (configMgr == 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_08124b24);
        ret = 6;
    } else if (instName == 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_08124b70);
        ret = 6;
    } else if (channelName == 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_08124bc4);
        ret = 6;
    } else {
        *created = ret == 0;
        if (dynstring_init(&subName) != 0) {
            ret = 9;
            CDispatcher_SendError2Router(comp->cdispatcher, s_08124c18);
        } else {
            do {
                subIndex++;
                if (dynstring_reset(subName) != 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_08124c78);
                    ret = 9;
                } else if (dynstring_append(subName, s_08124cc0, instName, subIndex) != 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_08124cc8);
                    ret = 9;
                } else {
                    elemIndex = 0;
                    getErr = 0;
                    while (getErr == 0 && done != 1) {
                        valueLen = 0;
                        getErr = ConfigMgr_GetValueStringElem(configMgr, comp->params->svcName, subName->str,
                                elemIndex, &value, &valueLen);
                        switch (getErr) {
                        case 0:
                            if (value != 0) {
                                if (inst == 0) {
                                    if (prompterInitPromptInst(comp, &inst, index) != 1) {
                                        CDispatcher_SendError2Router(comp->cdispatcher, s_08124d10);
                                        ret = 9;
                                        done = 1;
                                    }
                                }
                                if (ret == 1) {
                                    if (inst != 0) {
                                        if (mode == 0) {
                                            mode = internStarRec_PAL_calloc(valueLen + 1, 1);
                                            if (mode == 0) {
                                                CDispatcher_SendError2Router(comp->cdispatcher, s_08124d60);
                                                ret = 7;
                                                done = 1;
                                            } else if (StarRec_PAL_strncpy(mode, value, valueLen) == 0) {
                                                CDispatcher_SendError2Router(comp->cdispatcher, s_08124db8);
                                                ret = 9;
                                                done = 1;
                                            }
                                        } else if (domain != 0) {
                                            CDispatcher_SendError2Router(comp->cdispatcher, s_08124e10);
                                            ret = 9;
                                            done = 1;
                                        } else {
                                            domain = internStarRec_PAL_calloc(valueLen + 1, 1);
                                            if (domain == 0) {
                                                CDispatcher_SendError2Router(comp->cdispatcher, s_08124e60);
                                                ret = 7;
                                                done = 1;
                                            } else if (StarRec_PAL_strncpy(domain, value, valueLen) == 0) {
                                                CDispatcher_SendError2Router(comp->cdispatcher, s_08124ea8);
                                                ret = 9;
                                                done = 1;
                                            } else if (elem != 0) {
                                                CDispatcher_SendError2Router(comp->cdispatcher, s_08124ef4);
                                                ret = 7;
                                                done = 1;
                                            } else {
                                                elem = prompterCreatePreProcDataDomainArrayElem(inst, configMgr,
                                                        domain, mode);
                                                if (elem == 0) {
                                                    CDispatcher_SendError2Router(comp->cdispatcher, s_08124f48);
                                                    ret = 9;
                                                    done = 1;
                                                } else if (inst->domains == 0) {
                                                    CDispatcher_SendError2Router(comp->cdispatcher, s_08124fa8);
                                                    ret = 9;
                                                    done = 1;
                                                } else if (StarRec_DynArray_Inc(inst->domains, 1) != 0) {
                                                    CDispatcher_SendError2Router(comp->cdispatcher, s_08124ff0);
                                                    ret = 9;
                                                    done = 1;
                                                } else if (StarRec_DynArray_GetSize(inst->domains, &size) != 0) {
                                                    CDispatcher_SendError2Router(comp->cdispatcher, s_0812503c);
                                                    ret = 9;
                                                    done = 1;
                                                } else if (StarRec_DynArray_Set(inst->domains, size - 1, elem) != 0) {
                                                    CDispatcher_SendError2Router(comp->cdispatcher, s_0812508c);
                                                    ret = 9;
                                                    done = 1;
                                                } else {
                                                    elem = 0;
                                                    if (StarRec_PAL_strcmp(domain, s_0811e534) == 0) {
                                                        if (prompterInitConceptPrompting(comp, inst, configMgr) != 1) {
                                                            CDispatcher_SendError2Router(comp->cdispatcher, s_081250d8);
                                                            ret = 9;
                                                            done = 1;
                                                        }
                                                    }
                                                    if (domain != 0) {
                                                        internStarRec_PAL_free(domain);
                                                        domain = 0;
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        CDispatcher_SendError2Router(comp->cdispatcher, s_0812512c);
                                        ret = 9;
                                        done = 1;
                                    }
                                }
                            }
                            elemIndex++;
                            break;
                        case 9:
                            if (mode != 0) {
                                internStarRec_PAL_free(mode);
                                mode = 0;
                            }
                            if (inst != 0) {
                                if (elemIndex == 0) {
                                    done = 1;
                                }
                            } else {
                                done = 1;
                            }
                            break;
                        default:
                            ret = 9;
                            CDispatcher_SendError2Router(comp->cdispatcher, s_08125174);
                            done = 1;
                            break;
                        }
                    }
                }
            } while (done == 0);
        }
        if (ret == 1) {
            if (inst != 0) {
                if (AmxSvcComp_AddInputChannel(inst->f72, channelName, &inst->channel) != 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_081251e4);
                    ret = 9;
                } else if (((struct AmxInpChannel *)inst->channel)->setMuxType == 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_08125238);
                    ret = 9;
                } else if (((struct AmxInpChannel *)inst->channel)->setMuxType(((struct AmxInpChannel *)inst->channel),
                        2) != 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_08125294);
                    ret = 9;
                } else if (((struct AmxInpChannel *)inst->channel)->setSampleRate == 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_081252dc);
                    ret = 9;
                } else if (((struct AmxInpChannel *)inst->channel)->setSampleRate(
                        ((struct AmxInpChannel *)inst->channel), (unsigned short)inst->f188) != 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_08125338);
                    ret = 9;
                } else if (((struct AmxInpChannel *)inst->channel)->setNumChannels == 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_08125384);
                    ret = 9;
                } else if (((struct AmxInpChannel *)inst->channel)->setNumChannels(
                        ((struct AmxInpChannel *)inst->channel), 1) != 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_081253e4);
                    ret = 9;
                } else if (((struct AmxInpChannel *)inst->channel)->setFrameSize == 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_08125430);
                    ret = 9;
                } else if ((err = ((struct AmxInpChannel *)inst->channel)->setFrameSize(
                        ((struct AmxInpChannel *)inst->channel), inst->f184)) != 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_0812548c);
                    ret = 9;
                } else {
                    if ((inst->modeSwitchCbSet = comp->f44) == 1) {
                        if (inst->channel->setModeSwitchCb(inst->channel, (int)cbprompter_PreAMXModeSwitch, (int)inst,
                                0, 0) != 0) {
                            CDispatcher_SendError2Router(comp->cdispatcher, s_081254d8);
                        }
                    }
                    if (prompterRegisterPrompterInstance(comp, inst, instName) != 1) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_08125520);
                        ret = 9;
                    } else if ((len = StarRec_PAL_strlen(instName)) == 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_08125578);
                        ret = 9;
                    } else if ((inst->name = internStarRec_PAL_calloc(len + 1, 1), inst->name == 0)) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_081255cc);
                        ret = 9;
                    } else if (StarRec_PAL_strcpy((char *)inst->name, instName) == 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_0812562c);
                        ret = 9;
                    } else if (StarRec_LL_addLast(comp->instances, inst) != 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_08125678);
                        ret = 9;
                    } else {
                        *created = 1;
                    }
                }
            }
        }
        if (ret != 1) {
            if (inst != 0) {
                if (prompterDeInitPromptInst(&inst) != 1) {
                    ret = 9;
                    CDispatcher_SendError2Router(comp->cdispatcher, s_081256c0);
                }
            }
        }
        if (subName != 0) {
            if (dynstring_deInit(&subName) != 0) {
                ret = 9;
                CDispatcher_SendError2Router(comp->cdispatcher, s_08125708);
            }
        }
        if (domain != 0) {
            internStarRec_PAL_free(domain);
        }
        if (mode != 0) {
            internStarRec_PAL_free(mode);
        }
        if (elem != 0) {
            if (elem->name != 0) {
                internStarRec_PAL_free(elem->name);
                elem->name = 0;
            }
            if (elem->handles != 0) {
                internStarRec_PAL_free(elem->handles);
                elem->handles = 0;
            }
            internStarRec_PAL_free(elem);
        }
    }
    return ret;
}

int prompterSetPromptInstancesInComp(struct PromptComp *comp, void *configMgr)
{
    struct PromptInst *inst = 0;
    dynstring_t *name = 0;
    dynstring_t *channelName = 0;
    struct PromptDomain *elem = 0;
    const char *value = 0;
    char *domain = 0;
    char *mode = 0;
    int valueLen = 0;
    unsigned int size = 0;
    int elemIndex;
    int instIndex = 0;
    int instNum = 1;
    int empty = 0;
    int created = 0;
    int done = 0;
    int getErr;
    int ret = 1;

    if (comp == 0) {
        ret = 6;
    } else if (comp->cdispatcher == 0) {
        ret = 6;
    } else if (comp->params == 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_08123a28);
        ret = 6;
    } else if (comp->params->svcName == 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_08123a84);
        ret = 6;
    } else if (comp->instances == 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_08123ae8);
        ret = 6;
    } else if (configMgr == 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_08123b48);
        ret = 6;
    } else if (comp->decoders == 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_08123b8c);
        ret = 6;
    } else if (comp->f4 == 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_08123be8);
        ret = 6;
    } else if (comp->f12 == 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_08123c3c);
        ret = 6;
    } else {
        if (dynstring_init(&name) != 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_08123c94);
            ret = 9;
        } else if (dynstring_init(&channelName) != 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_08123ce8);
            ret = 9;
        } else {
            while (done == 0) {
                instIndex++;
                if (prompterGetConfigPrompterInstanceName(comp, name, instIndex) != 1) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_08123e24);
                    ret = 9;
                    done = 1;
                } else if (prompterGetConfigAMXInpChannelName(comp, channelName, instIndex) != 1) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_08123f64);
                    ret = 9;
                    done = 1;
                } else {
                    elemIndex = 0;
                    getErr = 0;
                    while (getErr == 0 && done != 1) {
                        valueLen = 0;
                        getErr = ConfigMgr_GetValueStringElem(configMgr, comp->params->svcName, name->str, elemIndex,
                                &value, &valueLen);
                        switch (getErr) {
                        case 0:
                            if (value != 0) {
                                if (inst == 0) {
                                    if (prompterInitPromptInst(comp, &inst, instNum) != 1) {
                                        CDispatcher_SendError2Router(comp->cdispatcher, s_08123fb4);
                                        ret = 9;
                                        done = 1;
                                    } else {
                                        instNum++;
                                    }
                                }
                                if (ret == 1) {
                                    if (inst != 0) {
                                        if (mode == 0) {
                                            mode = internStarRec_PAL_calloc(valueLen + 1, 1);
                                            if (mode == 0) {
                                                CDispatcher_SendError2Router(comp->cdispatcher, s_08123ff8);
                                                ret = 7;
                                                done = 1;
                                            } else if (StarRec_PAL_strncpy(mode, value, valueLen) == 0) {
                                                CDispatcher_SendError2Router(comp->cdispatcher, s_08124048);
                                                ret = 9;
                                                done = 1;
                                            }
                                        } else if (domain != 0) {
                                            CDispatcher_SendError2Router(comp->cdispatcher, s_08124098);
                                            ret = 9;
                                            done = 1;
                                        } else {
                                            domain = internStarRec_PAL_calloc(valueLen + 1, 1);
                                            if (domain == 0) {
                                                CDispatcher_SendError2Router(comp->cdispatcher, s_081240e0);
                                                ret = 7;
                                                done = 1;
                                            } else if (StarRec_PAL_strncpy(domain, value, valueLen) == 0) {
                                                CDispatcher_SendError2Router(comp->cdispatcher, s_0812411c);
                                                ret = 9;
                                                done = 1;
                                            } else if (elem != 0) {
                                                CDispatcher_SendError2Router(comp->cdispatcher, s_08124160);
                                                ret = 7;
                                                done = 1;
                                            } else {
                                                elem = prompterCreatePreProcDataDomainArrayElem(inst, configMgr,
                                                        domain, mode);
                                                if (elem == 0) {
                                                    CDispatcher_SendError2Router(comp->cdispatcher, s_081241ac);
                                                    ret = 9;
                                                    done = 1;
                                                } else if (inst->domains == 0) {
                                                    CDispatcher_SendError2Router(comp->cdispatcher, s_08124204);
                                                    ret = 9;
                                                    done = 1;
                                                } else if (StarRec_DynArray_Inc(inst->domains, 1) != 0) {
                                                    CDispatcher_SendError2Router(comp->cdispatcher, s_08124244);
                                                    ret = 9;
                                                    done = 1;
                                                } else if (StarRec_DynArray_GetSize(inst->domains, &size) != 0) {
                                                    CDispatcher_SendError2Router(comp->cdispatcher, s_08124288);
                                                    ret = 9;
                                                    done = 1;
                                                } else if (StarRec_DynArray_Set(inst->domains, size - 1, elem) != 0) {
                                                    CDispatcher_SendError2Router(comp->cdispatcher, s_081242d0);
                                                    ret = 9;
                                                    done = 1;
                                                } else {
                                                    elem = 0;
                                                    if (StarRec_PAL_strcmp(domain, s_0811e534) == 0) {
                                                        if (prompterInitConceptPrompting(comp, inst, configMgr) != 1) {
                                                            CDispatcher_SendError2Router(comp->cdispatcher, s_08124314);
                                                            ret = 9;
                                                            done = 1;
                                                        }
                                                    }
                                                    if (domain != 0) {
                                                        internStarRec_PAL_free(domain);
                                                        domain = 0;
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        CDispatcher_SendError2Router(comp->cdispatcher, s_08124360);
                                        ret = 9;
                                        done = 1;
                                    }
                                }
                            }
                            elemIndex++;
                            break;
                        case 9:
                            if (mode != 0) {
                                internStarRec_PAL_free(mode);
                                mode = 0;
                            }
                            if (inst != 0) {
                                if (prompterCreatePromptInstance(comp, inst, name->str, channelName->str) != 1) {
                                    CDispatcher_SendError2Router(comp->cdispatcher, s_081249a0);
                                    ret = 9;
                                    done = 1;
                                } else {
                                    inst = 0;
                                }
                            } else {
                                created = 0;
                                if (prompterCreatePromptInstanceFromSubConfig(comp, configMgr, name->str,
                                        channelName->str, instIndex, &created) != 1) {
                                    CDispatcher_SendError2Router(comp->cdispatcher, s_08125768);
                                    ret = 9;
                                    done = 1;
                                } else if (created == 0) {
                                    if (StarRec_LL_isEmpty(comp->instances, &empty) != 0) {
                                        CDispatcher_SendError2Router(comp->cdispatcher, s_081257c0);
                                        ret = 9;
                                        done = 1;
                                    } else {
                                        if (empty == 1) {
                                            CDispatcher_SendError2Router(comp->cdispatcher, s_08125800);
                                            ret = 9;
                                        }
                                        done = 1;
                                    }
                                }
                            }
                            break;
                        default:
                            CDispatcher_SendError2Router(comp->cdispatcher, s_08125864);
                            ret = 9;
                            done = 1;
                            break;
                        }
                    }
                }
            }
            if (ret != 1) {
                if (inst != 0) {
                    if (prompterDeInitPromptInst(&inst) != 1) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_081256c0);
                        ret = 9;
                    }
                }
            }
        }
        if (name != 0) {
            if (dynstring_deInit(&name) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_081258c8);
                ret = 9;
            }
        }
        if (channelName != 0) {
            if (dynstring_deInit(&channelName) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_08125920);
                ret = 9;
            }
        }
        if (domain != 0) {
            internStarRec_PAL_free(domain);
        }
        if (mode != 0) {
            internStarRec_PAL_free(mode);
        }
        if (elem != 0) {
            if (elem->name != 0) {
                internStarRec_PAL_free(elem->name);
                elem->name = 0;
            }
            if (elem->handles != 0) {
                internStarRec_PAL_free(elem->handles);
                elem->handles = 0;
            }
            internStarRec_PAL_free(elem);
        }
    }
    return ret;
}
