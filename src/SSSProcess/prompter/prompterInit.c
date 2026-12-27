/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct DecoderDef { const char *name; int init; int deinit; };
struct Params { const char *name; const char *svc; int f8[3]; struct DecoderDef *decoders; };
struct Comp {
    void *cdispatcher; void *decoderMgr; char *ttsDecoder; void *svcComp; int f16; void *decoders; void *instances;
    int sendInfo; int blockSize; int sampleRate; int windowSize; int abortByMode; struct Params *params;
};
struct DecoderNames { const char *names[4]; };
struct TtsNames { const char *names[2]; };
struct Inst { int f0[6]; void *domains; int f28[20]; const char *domain; int f112; const char *decoder; int f120[35]; int f260; };

void *internStarRec_PAL_calloc(unsigned int n, unsigned int size);
void *internStarRec_PAL_malloc(unsigned int n);
void internStarRec_PAL_free(void *p);
int StarRec_PAL_strlen(const char *s);
int StarRec_PAL_strcmp(const char *a, const char *b);
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n);
int CDispatcher_SendError2Router(void *c, const char *m);
int CDispatcher_SendInfo2Router(void *c, const char *m);
int CDispatcher_GetSvcCompHandle(void *c, const char *name, void **h);
int ConfigMgr_GetValueStringElem(void *mgr, const char *prefix, const char *key, int elem, const char **value, int *len);
int ConfigMgr_GetValueStringDef(void *mgr, const char *prefix, const char *key, const char *def, const char **value, int *len);
int ConfigMgr_GetValueIntegerElemDef(void *mgr, const char *prefix, const char *key, int elem, int min, int max, int def,
    int *value);
int StarRec_DecoderMgr_Init(void **m) __asm__("FUN_0809e694");
int StarRec_DecoderMgr_Register(void *m, const char *name, int init, int deinit) __asm__("FUN_0809e714");
int DecMgr_GetParam(void *m, const char *name, const char *key, const char *value) __asm__("FUN_0809e9a0");
int StarRec_LL_init(void **l);
int StarRec_LL_addLast(void *l, void *d);
int StarRec_LL_isEmpty(void *l, int *e);
int StarRec_LL_getFirst(void *l, void *d);
int StarRec_LL_getNext(void *l, void *d);
int StarRec_DynArray_GetSize(void *a, int *n);
int StarRec_DynArray_Get(void *a, int i, void *d);
int itostr(int v, char **s);
int prompterSendInfo(struct Inst *i, const char *m, const char *n) __asm__("FUN_080548b8");
int prompterSetPromptInstancesInComp(struct Comp *c, void *cfg) __asm__("FUN_080587d8");
int prompterRegisterCallbacks(struct Comp *c, void *cfg) __asm__("FUN_08054ee0");
int prompterDeInit(struct Comp **c) __asm__("FUN_08056c64");
int prompterInit(struct Comp **pcomp, void *cdispatcher, void *configMgr, struct Params *params) __asm__("FUN_0805963c");
extern const struct DecoderNames d_08125d44;
extern const struct TtsNames d_08125d58;
extern char s_08125978[], s_081259a4[], s_081259d8[], s_08125a00[], s_08125a34[], s_08125a58[], s_08125ab8[],
    s_08125ad0[], s_08125b20[], s_08125b34[], s_08125b84[], s_08125ba4[], s_08125c00[], s_08125c14[], s_08125c60[],
    s_08125c94[], s_08125cc4[], s_08125cf8[], s_08125d60[], s_08125dbc[], s_08125e20[], s_08125e64[], s_08125ec0[],
    s_08125f14[], s_08125f28[], s_08125f68[], s_08125fac[], s_08125fec[], s_0812602c[], s_0812607c[], s_081260e8[],
    s_08126150[], s_081261a8[], s_081261b8[], s_08126210[], s_0812626c[], s_081262d4[], s_0812633c[], s_081263a8[],
    s_081263fc[], s_08126438[], s_08126470[], s_081264c8[], s_0812651c[], s_08126554[], s_08126580[], s_081265c8[],
    s_081265fc[], s_08126618[], s_0812667c[], s_081266b0[], s_081266ec[], s_0812671c[], s_08126754[], s_08126768[],
    s_081267ac[], s_081267f4[], s_0812680c[], s_08126814[], s_08126854[], s_0812685c[], s_081268ac[], s_081268f4[],
    s_0812692c[], s_08126964[], s_08126994[], s_081269cc[], s_08126a04[], s_08126a3c[], s_08126a6c[], s_08126ab4[],
    s_08126ae4[];

#define ERR(m) CDispatcher_SendError2Router(comp->cdispatcher, m)

static inline int prompterCheckDecoderConfiguration(struct Comp *const comp, void *const configMgr)
{
    const char *value = 0;
    int elem = 0;
    char *name = 0;
    unsigned int len = 0;
    unsigned int j = 0;
    int ret = 1;
    int err = 0;
    int empty = 0;
    struct DecoderNames decoders = d_08125d44;
    struct TtsNames tts = d_08125d58;

    if (comp == 0 || comp->cdispatcher == 0) {
        ret = 6;
    } else if (comp->params == 0) {
        ERR(s_08125d60);
        ret = 6;
    } else if (comp->params->name == 0) {
        ERR(s_08125dbc);
        ret = 6;
    } else if (configMgr == 0) {
        ERR(s_08125e20);
        ret = 6;
    } else if (comp->decoders == 0) {
        ERR(s_08125e64);
        ret = 6;
    } else if (comp->ttsDecoder != 0) {
        ERR(s_08125ec0);
        ret = 6;
    } else {
        elem = 0;
        do {
            len = 0;
            empty = 0;
            err = ConfigMgr_GetValueStringElem(configMgr, comp->params->name, s_08125f14, elem, &value, &len);
            switch (err) {
            case 0:
                if (value != 0) {
                    name = internStarRec_PAL_malloc(len + 1);
                    if (name == 0) {
                        ERR(s_08125f28);
                        ret = 7;
                    } else {
                        if (StarRec_PAL_strncpy(name, value, len) == 0) {
                            ERR(s_08125f68);
                            ret = 9;
                            internStarRec_PAL_free(name);
                        } else {
                            name[len] = 0;
                            if (StarRec_LL_addLast(comp->decoders, name) != 0) {
                                ERR(s_08125fac);
                                ret = 9;
                                internStarRec_PAL_free(name);
                            }
                        }
                        name = 0;
                    }
                }
                elem++;
                break;
            case 9:
                elem = 0;
                if (StarRec_LL_isEmpty(comp->decoders, &empty) != 0) {
                    ERR(s_08125fec);
                    ret = 9;
                } else if (empty == 1) {
                    while (decoders.names[j] != 0) {
                        len = StarRec_PAL_strlen(decoders.names[j]);
                        if (len == 0) {
                            ERR(s_0812602c);
                            ret = 9;
                        } else {
                            name = internStarRec_PAL_malloc(len + 1);
                            if (name == 0) {
                                ERR(s_08125f28);
                                ret = 9;
                            } else {
                                if (StarRec_PAL_strncpy(name, decoders.names[j], len) == 0) {
                                    ERR(s_0812607c);
                                    ret = 9;
                                    internStarRec_PAL_free(name);
                                } else {
                                    name[len] = 0;
                                    if (StarRec_LL_addLast(comp->decoders, name) != 0) {
                                        ERR(s_081260e8);
                                        ret = 9;
                                        internStarRec_PAL_free(name);
                                    }
                                }
                                name = 0;
                            }
                        }
                        j++;
                    }
                }
                elem++;
                break;
            default:
                ERR(s_08126150);
                ret = 9;
                break;
            }
        } while (err == 0);
        len = 0;
        j = 0;
        err = ConfigMgr_GetValueStringElem(configMgr, comp->params->name, s_081261a8, 0, &value, &len);
        switch (err) {
        case 0:
            if (value != 0) {
                if (comp->ttsDecoder != 0) {
                    internStarRec_PAL_free(comp->ttsDecoder);
                    comp->ttsDecoder = 0;
                }
                comp->ttsDecoder = internStarRec_PAL_malloc(len + 1);
                if (comp->ttsDecoder == 0) {
                    ERR(s_081261b8);
                    ret = 9;
                } else if (StarRec_PAL_strncpy(comp->ttsDecoder, value, len) == 0) {
                    ERR(s_08126210);
                    ret = 9;
                    internStarRec_PAL_free(comp->ttsDecoder);
                    comp->ttsDecoder = 0;
                } else {
                    comp->ttsDecoder[len] = 0;
                }
            }
            break;
        case 9:
            while (tts.names[j] != 0) {
                len = StarRec_PAL_strlen(tts.names[j]);
                if (len == 0) {
                    ERR(s_0812626c);
                    ret = 9;
                } else {
                    if (comp->ttsDecoder != 0) {
                        internStarRec_PAL_free(comp->ttsDecoder);
                        comp->ttsDecoder = 0;
                    }
                    comp->ttsDecoder = internStarRec_PAL_malloc(len + 1);
                    if (comp->ttsDecoder == 0) {
                        ERR(s_081262d4);
                        ret = 9;
                    } else if (StarRec_PAL_strncpy(comp->ttsDecoder, tts.names[j], len) == 0) {
                        ERR(s_0812633c);
                        ret = 9;
                        if (len != 0) {
                            internStarRec_PAL_free(name);
                            name = 0;
                        } else {
                            internStarRec_PAL_free(name);
                            name = 0;
                        }
                    } else {
                        comp->ttsDecoder[len] = 0;
                    }
                }
                j++;
            }
            break;
        default:
            ERR(s_081263a8);
            ret = 9;
            break;
        }
    }
    return ret;
}

static inline int prompterPrepareDecoding(struct Comp *const comp, void *configMgr)
{
    int isDefault;
    const char *section = 0;
    struct Inst *inst = 0;
    const char **domain = 0;
    void *rate = 0;
    char *name = 0;
    int size = 0;
    unsigned int sectionLen = 0;
    int noTts = 0;
    int started = 0;
    int initialized = 0;
    int found = 0;
    int res = 0;
    int ret = 1;
    unsigned int err;
    int i;

    if (comp == 0 || comp->cdispatcher == 0) {
        ret = 6;
    } else if (comp->instances == 0) {
        ret = 6;
        ERR(s_08126470);
    } else if (comp->params == 0) {
        ret = 6;
        ERR(s_081264c8);
    } else if (configMgr == 0) {
        ERR(s_0812651c);
        ret = 6;
    } else {
        if (itostr(comp->sampleRate, &rate) != 1) {
            ERR(s_08126554);
            ret = 9;
        } else if (StarRec_LL_getFirst(comp->instances, &inst) != 0) {
            ERR(s_08126580);
            ret = 9;
        } else if (inst == 0) {
            ERR(s_081265c8);
            ret = 9;
        } else if (ConfigMgr_GetValueIntegerElemDef(configMgr, comp->params->name, s_081265fc, 0, 0, 1, 0, &noTts) != 0) {
            ERR(s_08126618);
            ret = 9;
        } else {
            while (inst != 0) {
                size = 0;
                isDefault = 0;
                if (inst->domains == 0) {
                    ERR(s_0812667c);
                    ret = 9;
                    inst = 0;
                } else if (StarRec_DynArray_GetSize(inst->domains, &size) != 0) {
                    ERR(s_081266b0);
                    ret = 9;
                    inst = 0;
                } else if (size == 0) {
                    ERR(s_081266ec);
                    inst = 0;
                    ret = 9;
                } else if (StarRec_DynArray_Get(inst->domains, 0, &domain) != 0) {
                    ERR(s_0812671c);
                    ret = 9;
                    inst = 0;
                } else {
                    inst->domain = *domain;
                    name = comp->ttsDecoder;
                    inst->decoder = name;
                    while (name != 0) {
                        for (i = 0; comp->params->decoders[i].name != 0; i++) {
                            if (StarRec_PAL_strcmp(comp->params->decoders[i].name, name) == 0) {
                                if (isDefault == 0) {
                                    if (inst->f260 == 1) {
                                        if (StarRec_PAL_strcmp(comp->ttsDecoder, name) == 0) {
                                            isDefault = 1;
                                            name = (char *)inst->domain;
                                        }
                                    } else {
                                        name = (char *)inst->domain;
                                        isDefault = 1;
                                    }
                                }
                                err = StarRec_DecoderMgr_Register(comp->decoderMgr, name, comp->params->decoders[i].init,
                                    comp->params->decoders[i].deinit);
                                if (err == 0) {
                                    if (DecMgr_GetParam(comp->decoderMgr, name, s_08126754, rate) != 0) {
                                        if ((found = prompterSendInfo(inst, s_08126768, name)) != 1)
                                            CDispatcher_SendInfo2Router(comp->cdispatcher, s_081267ac);
                                    }
                                    if (StarRec_PAL_strcmp(inst->domain, name) == 0 && noTts == 0) {
                                        if (ConfigMgr_GetValueStringDef(configMgr, comp->params->name, s_081267f4, s_0812680c, &section,
                                                &sectionLen) != 0)
                                            ERR(s_08126814);
                                        if (section != 0)
                                            err = DecMgr_GetParam(comp->decoderMgr, name, s_08126854, section);
                                        else
                                            err = 1;
                                    }
                                }
                                switch (err) {
                                case 0:
                                    found = 1;
                                    break;
                                case 3:
                                    found = 1;
                                    if (prompterSendInfo(inst, s_0812685c, comp->params->decoders[i].name) != 1)
                                        CDispatcher_SendInfo2Router(comp->cdispatcher, s_0812692c);
                                    break;
                                case 4:
                                    found = 1;
                                    if (prompterSendInfo(inst, s_081268ac, comp->params->decoders[i].name) != 1)
                                        CDispatcher_SendInfo2Router(comp->cdispatcher, s_0812692c);
                                    break;
                                default:
                                    found = 1;
                                    if (prompterSendInfo(inst, s_081268f4, comp->params->decoders[i].name) != 1)
                                        CDispatcher_SendInfo2Router(comp->cdispatcher, s_0812692c);
                                    break;
                                }
                            }
                        }
                        if (found != 1) {
                            if (prompterSendInfo(inst, s_08126964, name) != 1)
                                CDispatcher_SendInfo2Router(comp->cdispatcher, s_08126994);
                        } else {
                            initialized = 1;
                            found = 0;
                        }
                        name = 0;
                        if (inst->f260 == 1) {
                            if (started == 0) {
                                if (StarRec_LL_getFirst(comp->decoders, &name) != 0) {
                                    ERR(s_081269cc);
                                    ret = 9;
                                    inst = 0;
                                    name = 0;
                                } else {
                                    started = 1;
                                }
                            } else {
                                name = 0;
                                err = StarRec_LL_getNext(comp->decoders, &name);
                                if (err != 0 && err != 3) {
                                    ERR(s_08126a04);
                                    ret = 9;
                                    inst = 0;
                                    name = 0;
                                }
                            }
                        }
                    }
                    if (initialized != 1) {
                        ERR(s_08126a3c);
                        ret = 9;
                        inst = 0;
                    } else {
                        inst = 0;
                        res = StarRec_LL_getNext(comp->instances, &inst);
                        if (res != 0 && res != 3) {
                            ERR(s_08126a6c);
                            ret = 9;
                            inst = 0;
                        }
                    }
                }
            }
        }
        if (rate != 0) {
            internStarRec_PAL_free(rate);
            rate = 0;
        }
    }
    return ret;
}

#define FAIL(m) do { CDispatcher_SendError2Router(cdispatcher, m); ret = 1; } while (0)
#define KEY(k, lo, hi, def, f) ConfigMgr_GetValueIntegerElemDef(configMgr, comp->params->name, k, 0, lo, hi, def, &comp->f) != 0

int prompterInit(struct Comp **pcomp, void *cdispatcher, void *configMgr, struct Params *params)
{
    struct Comp *comp = 0;
    int ret = 0;

    if (pcomp == 0) {
        ret = 1;
    } else if (*pcomp != 0) {
        ret = 1;
    } else if (cdispatcher == 0) {
        ret = 1;
    } else if (configMgr == 0) {
        CDispatcher_SendError2Router(cdispatcher, s_08125978);
    } else if (params == 0) {
        CDispatcher_SendError2Router(cdispatcher, s_081259a4);
    } else {
        comp = internStarRec_PAL_calloc(1, sizeof(*comp));
        if (comp == 0) {
            FAIL(s_081259d8);
        } else {
            comp->cdispatcher = cdispatcher;
            comp->params = params;
            comp->ttsDecoder = 0;
            comp->svcComp = 0;
            comp->decoders = 0;
            comp->decoderMgr = 0;
            comp->instances = 0;
            comp->f16 = 0;
            comp->blockSize = 0;
            comp->sampleRate = 0;
            comp->windowSize = 0;
            comp->abortByMode = 0;
            comp->sendInfo = 0;
            if (CDispatcher_GetSvcCompHandle(cdispatcher, params->svc, &comp->svcComp) != 0)
                FAIL(s_08125a00);
            else if (KEY(s_08125a34, 0, 1, 0, abortByMode))
                FAIL(s_08125a58);
            else if (KEY(s_08125ab8, 1, 100, 10, windowSize))
                FAIL(s_08125ad0);
            else if (KEY(s_08125b20, 5000, 49152, 11025, sampleRate))
                FAIL(s_08125b34);
            else if (KEY(s_08125b84, 0, 1, 0, sendInfo))
                FAIL(s_08125ba4);
            else if (KEY(s_08125c00, 100, 20000, 1024, blockSize))
                FAIL(s_08125c14);
            else if ((comp->blockSize & 1) != 0)
                FAIL(s_08125c60);
            else if (StarRec_DecoderMgr_Init(&comp->decoderMgr) != 0)
                FAIL(s_08125c94);
            else if (StarRec_LL_init(&comp->decoders) != 0)
                FAIL(s_08125cc4);
            else if (StarRec_LL_init(&comp->instances) != 0)
                FAIL(s_08125cf8);
            else if (prompterCheckDecoderConfiguration(comp, configMgr) != 1)
                FAIL(s_081263fc);
            else if (prompterSetPromptInstancesInComp(comp, configMgr) != 1)
                FAIL(s_08126438);
            else if (prompterPrepareDecoding(comp, configMgr) != 1)
                FAIL(s_08126ab4);
            else if (prompterRegisterCallbacks(comp, configMgr) != 1)
                FAIL(s_08126ae4);
        }
        if (ret != 0)
            prompterDeInit(&comp);
        else
            *pcomp = comp;
    }
    return 0;
}
