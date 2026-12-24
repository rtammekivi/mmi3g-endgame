#include "scp.h"

typedef struct SvEntry {
    int state;
    char **key;
    char **value;
} SvEntry;

typedef struct ConfigMgr {
    StarRec_PAL_Mutex mutex;
} ConfigMgr;

int dynstring_init(char ***pds);
int dynstring_append(char **ds, const char *format, ...);
int dynstring_reset(char **ds);
int dynstring_deInit(char ***pds);
int sKeyList_Find(ConfigMgr *c, const char *text, void **out) __asm__("FUN_0000df90");
int sChain_Append(ConfigMgr *c, char **prefix, void **out) __asm__("FUN_0000e320");
int sPrefixList_Find(void *section, const char *text, SvEntry **out) __asm__("FUN_0000e050");
int sChain4_Append(void *section, char **key, char **value, SvEntry **out) __asm__("FUN_0000e3a0");
int sConfig_RemoveEntry(void *section, const char *key) __asm__("FUN_0000e598");
int sConfig_RemoveSection(ConfigMgr *c, const char *key) __asm__("FUN_0000e6a0");
extern const char stringFormat[] __attribute__((visibility("hidden")));

int ConfigMgr_SetValueString(ConfigMgr *c, const char *section, const char *key, const char *value)
{
    int ret = 0;
    void *sec = NULL;
    SvEntry *entry = NULL;
    char **name = NULL;
    char **keyText = NULL;
    char **valueText = NULL;
    SvEntry *node = NULL;

    if (c == NULL) {
        ret = 1;
    } else if (key == NULL) {
        ret = 2;
    } else if (*key == 0) {
        ret = 2;
    } else if (value == NULL) {
        ret = 2;
    } else if (StarRec_PAL_MutexWait(c->mutex) != 0) {
        ret = 3;
    } else {
        if (section == NULL || *section == 0) {
            ret = sKeyList_Find(c, NULL, &sec);
        } else {
            ret = sKeyList_Find(c, section, &sec);
        }
        if (sec == NULL && ret == 0) {
            if (section == NULL || *section == 0) {
                ret = sChain_Append(c, NULL, &sec);
            } else {
                if (dynstring_init(&name) != 0) {
                    ret = 3;
                } else if (dynstring_append(name, stringFormat, section) != 0) {
                    ret = 3;
                } else {
                    ret = sChain_Append(c, name, &sec);
                }
            }
        }
        if (ret == 0) {
            ret = sPrefixList_Find(sec, key, &entry);
            if (ret == 0) {
                if (entry == NULL) {
                    if (dynstring_init(&keyText) != 0) {
                        ret = 3;
                    } else if (dynstring_init(&valueText) != 0) {
                        ret = 3;
                    } else if (dynstring_append(keyText, stringFormat, key) != 0) {
                        ret = 3;
                    } else if (dynstring_append(valueText, stringFormat, value) != 0) {
                        ret = 3;
                    } else {
                        ret = sChain4_Append(sec, keyText, valueText, &node);
                    }
                } else {
                    if (dynstring_reset(entry->value) != 0) {
                        ret = 3;
                    } else if (dynstring_append(entry->value, stringFormat, value) != 0) {
                        ret = 3;
                    } else {
                        entry->state = 0;
                    }
                }
            }
        }
        if (ret != 0) {
            if (sec != NULL && name != NULL) {
                if (section == NULL || *section == 0) {
                    sConfig_RemoveSection(c, NULL);
                } else {
                    sConfig_RemoveSection(c, section);
                }
            } else if (entry != NULL && keyText != NULL) {
                sConfig_RemoveEntry(sec, key);
            }
            if (name != NULL) {
                dynstring_deInit(&name);
            }
            if (keyText != NULL) {
                dynstring_deInit(&keyText);
            }
            if (valueText != NULL) {
                dynstring_deInit(&valueText);
            }
        }
        if (StarRec_PAL_MutexSignal(c->mutex) != 0) {
            ret = 3;
        }
    }
    return ret;
}
