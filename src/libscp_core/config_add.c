#include "scp.h"

typedef struct CaEntry {
    struct CaEntry *next;
    char **key;
    char **value;
} CaEntry;

int dynstring_deInit(char ***pds);
int sKeyList_Find(void *c, const char *text, void **out) __asm__("FUN_0000df90");
int sChain_Append(void *c, char **prefix, void **out) __asm__("FUN_0000e320");
int sPrefixList_Find(void *section, const char *text, CaEntry **out) __asm__("FUN_0000e050");
int sChain4_Append(void *section, char **key, char **value, CaEntry **out) __asm__("FUN_0000e3a0");
int sConfig_Add(void *c, char ***prefix, char ***key, char ***value, CaEntry **entry) __asm__("FUN_0000e428");

static __inline__ int sConfig_Replace(CaEntry *e, char ***key, char ***value)
{
    int ret = 0;

    if (e == NULL) {
        ret = 2;
    } else if (e->key == NULL) {
        ret = 2;
    } else if (e->value == NULL) {
        ret = 2;
    } else if (key == NULL) {
        ret = 2;
    } else if (*key == NULL) {
        ret = 2;
    } else if (value == NULL) {
        ret = 2;
    } else if (*value == NULL) {
        ret = 2;
    } else if (dynstring_deInit(&e->key) != 0) {
        ret = 3;
    } else if (dynstring_deInit(&e->value) != 0) {
        ret = 3;
    } else {
        e->key = *key;
        e->value = *value;
        *key = NULL;
        *value = NULL;
    }
    return ret;
}

int sConfig_Add(void *c, char ***prefix, char ***key, char ***value, CaEntry **entry)
{
    int ret = 0;
    void *section = NULL;
    const char *text = NULL;

    if (c == NULL) {
        ret = 1;
    } else if (prefix == NULL) {
        ret = 2;
    } else if (key == NULL) {
        ret = 2;
    } else if (value == NULL) {
        ret = 2;
    } else if (*key == NULL && *value == NULL) {
        ret = 2;
    } else if (entry == NULL) {
        ret = 2;
    } else if (*entry != NULL) {
        ret = 2;
    } else {
        if (*prefix != NULL) {
            text = **prefix;
        }
        if (sKeyList_Find(c, text, &section) != 0) {
            ret = 3;
        } else {
            if (section == NULL) {
                if (sChain_Append(c, *prefix, &section) != 0) {
                    ret = 3;
                } else {
                    *prefix = NULL;
                }
            } else if (*prefix != NULL) {
                if (dynstring_deInit(prefix) != 0) {
                    ret = 3;
                }
            }
            if (ret == 0) {
                ret = sPrefixList_Find(section, **key, entry);
                if (ret == 0) {
                    if (*entry == NULL) {
                        ret = sChain4_Append(section, *key, *value, entry);
                        if (ret == 0) {
                            *key = NULL;
                            *value = NULL;
                        }
                    } else {
                        ret = sConfig_Replace(*entry, key, value);
                    }
                }
            }
        }
    }
    return ret;
}
