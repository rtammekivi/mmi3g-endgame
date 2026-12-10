#include "scp.h"

typedef struct ConfigMgr {
    StarRec_PAL_Mutex mutex;
} ConfigMgr;

int sConfigMgr_GetValueString(ConfigMgr *c, const char *section, const char *key, const char **value, int *len)
    __asm__("FUN_0000e0f8");
int sConfigMgr_GetValueStringElem(ConfigMgr *c, const char *section, const char *key, int index, const char **value,
                                  int *len) __asm__("FUN_0000e1b8");
int sConfigMgr_GetNumValueElems(ConfigMgr *c, const char *section, const char *key, int *count)
    __asm__("FUN_0000e264");

int ConfigMgr_GetValueString(ConfigMgr *c, const char *section, const char *key, const char **value, int *len)
{
    int ret = 0;

    if (c == NULL) {
        ret = 1;
    } else if (key == NULL) {
        ret = 2;
    } else if (*key == '\0') {
        ret = 2;
    } else if (value == NULL) {
        ret = 2;
    } else if (len == NULL) {
        ret = 2;
    } else if (StarRec_PAL_MutexWait(c->mutex) != 0) {
        ret = 3;
    } else {
        *len = 0;
        *value = NULL;
        ret = sConfigMgr_GetValueString(c, section, key, value, len);
        if (StarRec_PAL_MutexSignal(c->mutex) != 0) {
            ret = 3;
        }
    }
    return ret;
}

int ConfigMgr_GetValueStringDef(ConfigMgr *c, const char *section, const char *key, const char *def,
                                const char **value, int *len)
{
    int ret = 0;

    if (c == NULL) {
        ret = 1;
    } else if (key == NULL) {
        ret = 2;
    } else if (*key == '\0') {
        ret = 2;
    } else if (value == NULL) {
        ret = 2;
    } else if (len == NULL) {
        ret = 2;
    } else {
        *value = NULL;
        *len = 0;
        ret = ConfigMgr_GetValueString(c, section, key, value, len);
        if (ret != 0) {
            if (ret != 9) {
                ret = 3;
            } else {
                *value = def;
                *len = StarRec_PAL_strlen(def);
                ret = 0;
            }
        }
    }
    return ret;
}

int ConfigMgr_GetNumValueElems(ConfigMgr *c, const char *section, const char *key, int *count)
{
    int ret = 0;

    if (c == NULL) {
        ret = 1;
    } else if (key == NULL) {
        ret = 2;
    } else if (*key == '\0') {
        ret = 2;
    } else if (count == NULL) {
        ret = 2;
    } else if (StarRec_PAL_MutexWait(c->mutex) != 0) {
        ret = 3;
    } else {
        *count = 0;
        ret = sConfigMgr_GetNumValueElems(c, section, key, count);
        if (StarRec_PAL_MutexSignal(c->mutex) != 0) {
            ret = 3;
        }
    }
    return ret;
}

int ConfigMgr_GetValueStringElem(ConfigMgr *c, const char *section, const char *key, int index, const char **value,
                                 int *len)
{
    int ret = 0;

    if (c == NULL) {
        ret = 1;
    } else if (key == NULL) {
        ret = 2;
    } else if (*key == '\0') {
        ret = 2;
    } else if (value == NULL) {
        ret = 2;
    } else if (len == NULL) {
        ret = 2;
    } else if (StarRec_PAL_MutexWait(c->mutex) != 0) {
        ret = 3;
    } else {
        *value = NULL;
        *len = 0;
        ret = sConfigMgr_GetValueStringElem(c, section, key, index, value, len);
        if (StarRec_PAL_MutexSignal(c->mutex) != 0) {
            ret = 3;
        }
    }
    return ret;
}
