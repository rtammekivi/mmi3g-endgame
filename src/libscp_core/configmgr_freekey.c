#include "scp.h"

typedef struct CfName {
    const char *text;
} CfName;

typedef struct CfSection {
    CfName *name;
    void *keys;
} CfSection;

typedef struct CfNode {
    CfName *name;
} CfNode;

typedef struct ConfigMgr {
    StarRec_PAL_Mutex mutex;
    CfNode *head;
} ConfigMgr;

int sKeyList_Find(ConfigMgr *c, const char *text, CfSection **out) __asm__("FUN_0000df90");
int sPrefixList_Find(CfSection *o, const char *text, void **out) __asm__("FUN_0000e050");
int sConfig_RemoveEntry(CfSection *o, const char *key) __asm__("FUN_0000e598");
int sConfig_RemoveSection(ConfigMgr *o, const char *key) __asm__("FUN_0000e6a0");

int ConfigMgr_FreeKey(ConfigMgr *c, const unsigned char *prefix, const char *key)
{
    int ret = 0;
    CfSection *sec = NULL;
    void *k = NULL;
    CfNode *s;

    ret = 1;
    if (c != NULL) {
        ret = 3;
        if (StarRec_PAL_MutexWait(c->mutex) == 0) {
            if (prefix != NULL && *prefix == '*') {
                ret = 9;
                s = c->head;
                if (s != NULL) {
                    do {
                        if (s->name != NULL) {
                            ret = sConfig_RemoveSection(c, s->name->text);
                        } else {
                            ret = sConfig_RemoveSection(c, NULL);
                        }
                    } while ((s = c->head) != NULL & ret == 0);
                }
            } else {
                if (prefix != NULL && *prefix != 0) {
                    ret = sKeyList_Find(c, (const char *)prefix, &sec);
                } else {
                    ret = sKeyList_Find(c, NULL, &sec);
                }
                if (ret == 0) {
                    ret = 9;
                    if (sec != NULL) {
                        if (key == NULL || *key == 0) {
                            if (prefix != NULL && *prefix != 0) {
                                ret = sConfig_RemoveSection(c, (const char *)prefix);
                            } else {
                                ret = sConfig_RemoveSection(c, NULL);
                            }
                        } else {
                            ret = sPrefixList_Find(sec, key, &k);
                            if (ret == 0) {
                                ret = 9;
                                if (k != NULL) {
                                    ret = sConfig_RemoveEntry(sec, key);
                                    if (ret == 0 && sec->keys == NULL) {
                                        if (prefix != NULL && *prefix != 0) {
                                            ret = sConfig_RemoveSection(c, sec->name->text);
                                        } else {
                                            ret = sConfig_RemoveSection(c, NULL);
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            if (StarRec_PAL_MutexSignal(c->mutex) != 0) {
                ret = 3;
            }
        }
    }
    return ret;
}
