#include "scp.h"

typedef struct DynString {
    char *str;
    unsigned int len;
} DynString;

typedef struct SamChanDef {
    const char *name;
    const char **services;
    int (*init)(void **chan, void *arg);
    int (*deinit)(void **chan);
    void *arg;
} SamChanDef;

typedef struct SamAddonDef {
    const char *name;
    int (*init)(void **addon, void *arg);
    int (*deinit)(void **addon);
    void *arg;
} SamAddonDef;

typedef struct SamChan {
    void *chan;
    const char *name;
    int (*deinit)(void **chan);
    struct SamChan *next;
} SamChan;

typedef struct SamAddon {
    const char *name;
    void *addon;
    int (*deinit)(void **addon);
    struct SamAddon *next;
} SamAddon;

typedef struct SAM SAM;

typedef struct SamIf {
    int a0;
    int (*setDefault)(void *chan, SAM *sam);
    void *routerConfig;
    SamChanDef *channels;
    SamAddonDef *addons;
} SamIf;

struct SAM {
    StarRec_PAL_Mutex mutex;
    SamIf *iface;
    void *router;
    void *config;
    SamChan *chans;
    SamChan *defaultChan;
    int a24[3];
    int ready;
    SamAddon *addons;
    SamChanDef *channels;
    int prepared;
};

int ConfigMgr_GetNumValueElems(void *c, const char *section, const char *key, unsigned int *count);
int ConfigMgr_GetValueStringElem(void *c, const char *section, const char *key, int index, const char **text,
                                 unsigned int *len);
int ConfigMgr_SetValueString(void *c, const char *section, const char *key, const char *value);
int ConfigMgr_FreeKey(void *c, const char *section, const char *key);
void *StarRec_PAL_memcpy(void *dst, const void *src, unsigned int n);
char *StarRec_PAL_strstr(const char *s, const char *sub);
int dynstring_init(DynString **d);
int dynstring_deInit(DynString **d);
int dynstring_reset(DynString *d);
int dynstring_append(DynString *d, const char *fmt, ...);
int GCFRouter_InitEx(void **router, void *config);
int GCFRouter_AddChannel(void *router, void *chan);
int GCFRouter_AddDefaultChannel(void *router, void *chan);
int sMemCfg_Load(void *c, void *config) __asm__("FUN_0000c888");
int sSAM_Run(SAM *sam) __asm__("FUN_00020380");

static __inline__ __attribute__((always_inline)) int sSAM_SelectChannels(SAM *sam)
{
    int ret = 0;
    int selected = 0;
    const char *text = NULL;
    unsigned int count = 0;
    unsigned int len = 0;
    int rc;
    SamChanDef *src;
    SamChanDef *dst;
    int i;

    if (sam->channels != NULL) {
        ret = 1;
    } else {
        rc = ConfigMgr_GetNumValueElems(sam->config, "SAM", "ChannelNames", &count);
        switch (rc) {
        case 9:
            sam->channels = sam->iface->channels;
            break;
        case 0:
            selected = 1;
            break;
        default:
            ret = 3;
            break;
        }
        if (selected == 1) {
            sam->channels = internStarRec_PAL_calloc(count + 2, sizeof(SamChanDef));
            if (sam->channels == NULL) {
                ret = 4;
            } else {
                dst = sam->channels;
                src = sam->iface->channels;
                StarRec_PAL_memcpy(dst, src, sizeof(SamChanDef));
                dst++;
                src++;
                while (src != NULL && src->name != NULL && ret == 0) {
                    rc = 0;
                    i = 0;
                    while (ret == 0 && rc != 9) {
                        rc = ConfigMgr_GetValueStringElem(sam->config, "SAM", "ChannelNames", i, &text, &len);
                        switch (rc) {
                        case 0:
                            if (StarRec_PAL_strncmp(src->name, text, len) == 0) {
                                StarRec_PAL_memcpy(dst, src, sizeof(SamChanDef));
                                dst++;
                                rc = 9;
                            }
                            break;
                        case 9:
                            break;
                        default:
                            return 3;
                        }
                        i++;
                    }
                    if (ret == 0) {
                        src++;
                    }
                }
            }
        }
        if (ret != 0 && sam->channels != NULL && sam->iface->channels != sam->channels) {
            internStarRec_PAL_free(sam->channels);
            sam->channels = NULL;
        }
    }
    return ret;
}

static __inline__ __attribute__((always_inline)) int sSAM_GetAllServices(SAM *sam, DynString *d)
{
    int ret = 0;
    SamChanDef *def;
    const char **p;

    if (d == NULL || d->len != 0) {
        ret = 1;
    } else {
        def = sam->iface->channels;
        while (ret == 0 && def != NULL && def->name != NULL) {
            if (def->services == NULL) {
                if (dynstring_append(d, "%s ", def->name) != 0) {
                    ret = 3;
                }
            } else {
                p = def->services;
                while (p != NULL && *p != NULL && ret == 0) {
                    if (dynstring_append(d, "%s ", *p) != 0) {
                        ret = 3;
                    } else {
                        p++;
                    }
                }
            }
            if (ret == 0) {
                def++;
            }
        }
    }
    return ret;
}

static __inline__ __attribute__((always_inline)) int sSAM_GetSelectedServices(SAM *sam, DynString *d)
{
    int ret = 0;
    const char *text = NULL;
    unsigned int len = 0;
    char name[128] = {0};
    SamChanDef *def;
    const char **p;
    int rc;
    int i;

    if (sam == NULL) {
        ret = 1;
    } else if (sam->channels == NULL) {
        ret = 1;
    } else if (d == NULL) {
        ret = 1;
    } else if (d->len != 0) {
        ret = 1;
    } else {
        def = sam->channels;
        while (ret == 0 && def != NULL && def->name != NULL) {
            if (def->services == NULL) {
                if (dynstring_append(d, "%s ", def->name) != 0) {
                    ret = 3;
                }
            } else {
                i = 0;
                rc = 0;
                while (ret == 0 && rc == 0) {
                    rc = ConfigMgr_GetValueStringElem(sam->config, def->name, "SvcNameList", i, &text, &len);
                    if (rc != 0) {
                        if (rc != 9) {
                            ret = 3;
                        }
                    } else {
                        if (len > 127) {
                            ret = 3;
                        } else {
                            StarRec_PAL_memset(name, 0, sizeof(name));
                            StarRec_PAL_strncpy(name, text, len);
                            if (dynstring_append(d, "%s ", name) != 0) {
                                ret = 3;
                            }
                        }
                    }
                    i++;
                }
                if (i == 0 && rc == 9) {
                    if (ret == 0) {
                        p = def->services;
                        while (p != NULL && *p != NULL && ret == 0) {
                            if (dynstring_append(d, "%s ", *p) != 0) {
                                ret = 3;
                            } else {
                                p++;
                            }
                        }
                    }
                }
            }
            if (ret == 0) {
                def++;
            }
        }
    }
    return ret;
}

static __inline__ __attribute__((always_inline)) int sSAM_FilterServices(SAM *sam)
{
    int ret = 0;
    DynString *all = NULL;
    DynString *selected = NULL;
    DynString *key = NULL;
    const char *text = NULL;
    DynString *value = NULL;
    unsigned int done = 0;
    int found = 0;
    int first = 1;
    unsigned int len = 0;
    char name[128] = {0};
    int rc;
    int i;
    int k;

    if (sam == NULL) {
        ret = 1;
    } else if (dynstring_init(&all) != 0) {
        ret = 3;
    } else if (dynstring_init(&selected) != 0) {
        ret = 3;
    } else if (dynstring_init(&key) != 0) {
        ret = 3;
    } else if (dynstring_init(&value) != 0) {
        ret = 3;
    } else if (sSAM_GetAllServices(sam, all) != 0) {
        ret = 3;
    } else if (sSAM_GetSelectedServices(sam, selected) != 0) {
        ret = 3;
    } else {
        k = 0;
        while (done == 0 && ret == 0) {
            if (dynstring_append(key, "%s_%d", "RegfSvcList", k + 1) != 0) {
                ret = 3;
            } else {
                rc = 0;
                i = 0;
                while (rc == 0 && ret == 0 && done == 0) {
                    rc = ConfigMgr_GetValueStringElem(sam->config, sam->iface->channels->name, key->str, i, &text,
                                                      &len);
                    switch (rc) {
                    case 0:
                        if (len + 1 > 127) {
                            ret = 3;
                        } else {
                            StarRec_PAL_memset(name, 0, sizeof(name));
                            StarRec_PAL_strncpy(name, text, len);
                            name[len] = ' ';
                            if (StarRec_PAL_strstr(selected->str, name) != NULL) {
                                found = 1;
                            } else if (StarRec_PAL_strstr(all->str, name) == NULL) {
                                found = 1;
                            }
                            if (found == 1) {
                                name[len] = '\0';
                                if (first == 1) {
                                    if (dynstring_append(value, "%s", name) != 0) {
                                        ret = 3;
                                    } else {
                                        first = 0;
                                    }
                                } else {
                                    if (dynstring_append(value, ",%s", name) != 0) {
                                        ret = 3;
                                    }
                                }
                                found = 0;
                            }
                        }
                        break;
                    case 9:
                        if (i == 0) {
                            done = 1;
                        }
                        break;
                    default:
                        ret = 3;
                        break;
                    }
                    i++;
                }
                if (ret == 0 && done == 0) {
                    if (value->len != 0) {
                        if (ConfigMgr_SetValueString(sam->config, sam->iface->channels->name, key->str, value->str)
                            != 0) {
                            ret = 3;
                        }
                    } else {
                        if (ConfigMgr_FreeKey(sam->config, sam->iface->channels->name, key->str) != 0) {
                            ret = 3;
                        }
                    }
                    if (ret == 0) {
                        if (dynstring_reset(key) != 0) {
                            ret = 3;
                        } else if (dynstring_reset(value) != 0) {
                            ret = 3;
                        } else {
                            first = 1;
                        }
                    }
                }
            }
            k++;
        }
    }
    if (all != NULL) {
        if (dynstring_deInit(&all) != 0) {
            ret = 3;
        }
    }
    if (selected != NULL) {
        if (dynstring_deInit(&selected) != 0) {
            ret = 3;
        }
    }
    if (key != NULL) {
        if (dynstring_deInit(&key) != 0) {
            ret = 3;
        }
    }
    if (value != NULL) {
        if (dynstring_deInit(&value) != 0) {
            ret = 3;
        }
    }
    return ret;
}

static __inline__ __attribute__((always_inline)) int sSAM_Prepare(SAM *sam)
{
    int ret = 0;

    if (sam->prepared == 0) {
        if ((ret = sSAM_SelectChannels(sam)) == 0 && (ret = sSAM_FilterServices(sam)) == 0) {
            sam->prepared = 1;
        } else {
            if (sam->channels != NULL && sam->iface->channels != sam->channels) {
                internStarRec_PAL_free(sam->channels);
                sam->channels = NULL;
            }
        }
    }
    return ret;
}

int sSAM_Run(SAM *sam)
{
    SamChanDef *def = NULL;
    void *chan = NULL;
    int first = 1;
    void *addon = NULL;
    SamAddonDef *addonDef;
    SamAddon *a;
    SamChan *c;

    if (sam == NULL) {
        return 1;
    }
    if (sSAM_Prepare(sam) != 0) {
        return 3;
    }
    if (sMemCfg_Load(sam->config, sam->iface->routerConfig) != 0) {
        return 3;
    }
    if (GCFRouter_InitEx(&sam->router, sam->iface->routerConfig) != 0) {
        return 3;
    }
    addonDef = sam->iface->addons;
    while (addonDef != NULL && addonDef->init != NULL) {
        if (addonDef->init(&addon, addonDef->arg) != 0) {
            return 3;
        }
        if (addon != NULL) {
            a = internStarRec_PAL_calloc(1, sizeof(SamAddon));
            if (a == NULL) {
                return 4;
            }
            a->name = addonDef->name;
            a->addon = addon;
            a->deinit = addonDef->deinit;
            a->next = sam->addons;
            sam->addons = a;
        }
        addon = NULL;
        addonDef++;
    }
    def = sam->channels;
    while (def != NULL && def->init != NULL) {
        if (def->init(&chan, def->arg) != 0) {
            return 3;
        }
        if (chan != NULL) {
            c = internStarRec_PAL_calloc(1, sizeof(SamChan));
            if (c == NULL) {
                return 4;
            }
            c->chan = chan;
            c->name = def->name;
            c->deinit = def->deinit;
            c->next = sam->chans;
            sam->chans = c;
            if (first != 0) {
                if (sam->iface->setDefault != NULL) {
                    if (sam->iface->setDefault(chan, sam) != 0) {
                        return 3;
                    }
                }
                if (GCFRouter_AddDefaultChannel(sam->router, c->chan) != 0) {
                    return 3;
                }
                sam->defaultChan = c;
                first = 0;
            } else {
                if (GCFRouter_AddChannel(sam->router, c->chan) != 0) {
                    return 3;
                }
            }
        }
        chan = NULL;
        def++;
    }
    sam->ready = 0;
    return 0;
}
