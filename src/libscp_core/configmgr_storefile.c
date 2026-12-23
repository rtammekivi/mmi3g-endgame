#include "scp.h"

typedef struct CfItem {
    unsigned int state;
    const char **key;
    const char **value;
    struct CfItem *next;
} CfItem;

typedef struct CfSection {
    const char **name;
    CfItem *items;
    struct CfSection *next;
} CfSection;

typedef struct ConfigMgr {
    StarRec_PAL_Mutex mutex;
    CfSection *sections;
} ConfigMgr;

int StarRec_IoFileInit(void **io, const char *name, int mode, int type);
int StarRec_IoFileClose(void **io);
int StarRec_IoHeaderSet(void *io, const char *type, int major, int minor, const char *encoding, const char *comment);
int StarRec_IoLinePut(void *io, const char *line, int *len);
int StarRec_PAL_remove(const char *file);
int StarRec_PAL_rename(const char *from, const char *to);
int dynstring_init(char ***ds);
int dynstring_reset(char **ds);
int dynstring_deInit(char ***ds);
int dynstring_append(char **ds, const char *format, ...);
int sConfig_CheckHeader(void *io) __asm__("FUN_0000da38");
int sDynString_ReadLines(void *io, char **ds) __asm__("FUN_0000dad4");
int sConfig_ParseLine(const char *text, char ***prefix, char ***key, char ***value) __asm__("FUN_0000db70");
int sCfg_FormatLine(const char **prefix, const char **key, const char **value, char **ds) __asm__("FUN_0000de60");
int sKeyList_Find(ConfigMgr *c, const char *text, CfSection **out) __asm__("FUN_0000df90");
int sPrefixList_Find(CfSection *section, const char *text, CfItem **out) __asm__("FUN_0000e050");
int sConfig_SetState(ConfigMgr *c, const char *prefix, const char *key, int state) __asm__("FUN_0000ea80");

extern const char stringFormat[] __attribute__((visibility("hidden")));
extern const char configFileType[] __attribute__((visibility("hidden")));
extern const char configFileEncoding[] __attribute__((visibility("hidden")));
extern const char defaultConfigFile[] __attribute__((visibility("hidden")));

int ConfigMgr_StoreFile(ConfigMgr *c, const char *file, const char *prefix, const char *key)
{
    int ret = 0;
    int write = 1;
    char **name = NULL;
    char **line = NULL;
    char **sec = NULL;
    char **id = NULL;
    char **val = NULL;
    CfSection *section = NULL;
    CfItem *item = NULL;
    int rc = 0;
    void *in = NULL;
    void *out = NULL;
    int len = 0;

    if (c == NULL) {
        ret = 1;
    } else if (StarRec_PAL_MutexWait(c->mutex) != 0) {
        ret = 3;
    } else {
        ret = sConfig_SetState(c, prefix, key, 1);
        if (ret == 0) {
            if (file != NULL && *file != 0) {
                rc = StarRec_IoFileInit(&in, file, 1, 2);
                if (rc != 0) {
                    if (StarRec_IoFileInit(&out, file, 4, 2) != 0) {
                        ret = 5;
                    }
                }
            } else {
                if (StarRec_IoFileInit(&in, defaultConfigFile, 1, 2) != 0) {
                    ret = 5;
                }
            }
            if (in != NULL && ret == 0) {
                if (dynstring_init(&name) != 0) {
                    ret = 3;
                } else if (file != NULL && *file != 0) {
                    if (dynstring_append(name, stringFormat, file) != 0) {
                        ret = 3;
                    }
                } else {
                    if (dynstring_append(name, stringFormat, defaultConfigFile) != 0) {
                        ret = 3;
                    }
                }
                if (ret == 0) {
                    if (dynstring_append(name, stringFormat, "_tmp") != 0) {
                        ret = 3;
                    } else {
                        rc = StarRec_IoFileInit(&out, *name, 4, 2);
                        if (rc != 0) {
                            ret = 5;
                        }
                    }
                }
            }
            if (ret == 0) {
                if (StarRec_IoHeaderSet(out, configFileType, 1, 0, configFileEncoding, "") != 0) {
                    ret = 3;
                } else if (in == NULL) {
                    if (StarRec_IoLinePut(out, "\0", &len) != 0) {
                        ret = 7;
                    }
                }
            }
            if (ret == 0) {
                if (dynstring_init(&line) != 0) {
                    ret = 3;
                } else if (in != NULL) {
                    if (sConfig_CheckHeader(in) != 0) {
                        ret = 3;
                    }
                    while (rc != 5 && ret == 0) {
                        rc = sDynString_ReadLines(in, line);
                        switch (rc) {
                        case 0:
                            if (sConfig_ParseLine(*line, &sec, &id, &val) != 0) {
                                ret = 3;
                            } else {
                                if (id != NULL && val != NULL) {
                                        if (sec != NULL) {
                                            register ConfigMgr *mgr __asm__ ("r4") = c;
                                            register CfSection **found __asm__ ("r6") = &section;

                                            ret = sKeyList_Find(mgr, *sec, found);
                                        } else {
                                            register ConfigMgr *mgr __asm__ ("r4") = c;
                                            register CfSection **found __asm__ ("r6") = &section;

                                            ret = sKeyList_Find(mgr, NULL, found);
                                        }
                                    if (ret == 0 && section != NULL) {
                                        ret = sPrefixList_Find(section, *id, &item);
                                        if (ret == 0 && item != NULL) {
                                            if (item->state <= 1) {
                                                if (sCfg_FormatLine(section->name, item->key, item->value, line) != 0) {
                                                    ret = 3;
                                                } else {
                                                    item->state = 0;
                                                }
                                            } else {
                                                write = 0;
                                            }
                                        }
                                    }
                                }
                                if (ret == 0 && write) {
                                    if (StarRec_IoLinePut(out, *line, &len) != 0) {
                                        ret = 3;
                                    }
                                }
                                if (sec != NULL && ret == 0) {
                                    if (dynstring_deInit(&sec) != 0) {
                                        ret = 3;
                                    } else {
                                        sec = NULL;
                                    }
                                }
                                if (id != NULL && ret == 0) {
                                    if (dynstring_deInit(&id) != 0) {
                                        ret = 3;
                                    } else {
                                        id = NULL;
                                    }
                                }
                                if (val != NULL && ret == 0) {
                                    if (dynstring_deInit(&val) != 0) {
                                        ret = 3;
                                    } else {
                                        val = NULL;
                                    }
                                }
                                if (ret == 0) {
                                    if (dynstring_reset(line) != 0) {
                                        ret = 3;
                                    } else {
                                        section = NULL;
                                        write = 1;
                                        item = NULL;
                                    }
                                }
                            }
                            break;
                        case 5:
                            break;
                        default:
                            ret = 6;
                            break;
                        }
                    }
                }
                if (ret == 0 && line != NULL) {
                    section = c->sections;
                    while (section != NULL && ret == 0) {
                        item = section->items;
                        while (item != NULL && ret == 0) {
                            if (item->state == 1) {
                                if (sCfg_FormatLine(section->name, item->key, item->value, line) != 0) {
                                    ret = 3;
                                } else if (StarRec_IoLinePut(out, *line, &len) != 0) {
                                    ret = 7;
                                } else {
                                    item->state = 0;
                                    if (dynstring_reset(line) != 0) {
                                        ret = 3;
                                    }
                                }
                            }
                            item = item->next;
                        }
                        section = section->next;
                    }
                }
            }
        }
        if (StarRec_PAL_MutexSignal(c->mutex) != 0) {
            ret = 3;
        }
        if (ret == 0) {
            if (in != NULL && name != NULL) {
                if (StarRec_IoFileClose(&in) != 0 || StarRec_IoFileClose(&out) != 0) {
                    ret = 8;
                } else if (file != NULL) {
                    if (StarRec_PAL_remove(file) != 0 || StarRec_PAL_rename(*name, file) != 0) {
                        ret = 3;
                    }
                } else {
                    if (StarRec_PAL_remove(defaultConfigFile) != 0
                        || StarRec_PAL_rename(*name, defaultConfigFile) != 0) {
                        ret = 3;
                    }
                }
                if (dynstring_deInit(&name) != 0) {
                    ret = 3;
                }
            } else {
                if (StarRec_IoFileClose(&out) != 0) {
                    ret = 8;
                }
            }
        }
        if (ret != 0) {
            if (out != NULL) {
                StarRec_IoFileClose(&out);
            }
            if (in != NULL) {
                StarRec_IoFileClose(&in);
                if (out != NULL && name != NULL) {
                    StarRec_PAL_remove(*name);
                }
            } else if (out != NULL) {
                StarRec_PAL_remove(file);
            }
        }
        if (line != NULL) {
            if (dynstring_deInit(&line) != 0) {
                ret = 3;
            }
        }
        if (name != NULL) {
            if (dynstring_deInit(&name) != 0) {
                ret = 3;
            }
        }
        if (line != NULL) {
            if (dynstring_deInit(&line) != 0) {
                ret = 3;
            }
        }
        if (sec != NULL) {
            if (dynstring_deInit(&sec) != 0) {
                ret = 3;
            }
        }
        if (id != NULL) {
            if (dynstring_deInit(&id) != 0) {
                ret = 3;
            }
        }
        if (val != NULL) {
            if (dynstring_deInit(&val) != 0) {
                ret = 3;
            }
        }
    }
    return ret;
}
