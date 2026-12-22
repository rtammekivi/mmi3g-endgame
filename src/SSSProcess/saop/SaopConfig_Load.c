/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

int strtoi(const char *s, unsigned int len, void *value);

extern char s_08156a68[], s_08156a78[], s_08156a84[], s_08156a98[], s_08156aa8[], s_08156ab8[], s_08156ac0[],
    s_08156acc[];

static inline int SaopConfig_CountFields(const char *str, unsigned int len, unsigned int *count)
{
    int ret = 0;
    unsigned int i;

    if (str == 0 || count == 0)
        ret = 1;
    else {
        if (len != 0)
            *count += 1;
        for (i = 0; i < len; i++) {
            if (*str == ',')
                *count += 1;
            str++;
        }
    }
    return ret;
}

static inline int SaopConfig_LoadDeviceCount(struct SaopConfig *config, const char *section)
{
    int ret = 0;
    int err;

    if (config->data == 0)
        ret = 7;
    else {
        err = ConfigMgr_GetNumValueElems(config->mgr, section, s_08156a78, &config->data->valueCnt);
        if (err != 0) {
            if (err == 9)
                ret = 5;
            else
                ret = 7;
        }
    }
    return ret;
}

static inline int SaopConfig_LoadInputStream(struct SaopConfig *config, const char *section)
{
    int ret = 0;

    if (config == 0)
        ret = 3;
    else if (section == 0)
        ret = 1;
    else if (config->data == 0)
        ret = 7;
    else {
        ret = SaopConfig_GetString(config, section, s_08156a98, &config->data->f8);
        if (ret != 0) {
            if (ret != 5)
                ret = 7;
        }
    }
    return ret;
}

static inline int SaopConfig_LoadInputChannels(struct SaopConfig *config, const char *section)
{
    int ret = 0;
    unsigned int i;
    int found = 0;
    dynstring_t *key = 0;
    unsigned int len = 0;
    const char *field = 0;

    if (config == 0)
        ret = 3;
    else if (section == 0)
        ret = 1;
    else if (config->data == 0 || dynstring_init(&key) != 0)
        ret = 7;
    else {
        if (SaopConfig_FieldGet(config->data->f8, StarRec_PAL_strlen(config->data->f8), 1, &field, &len) != 0)
            ret = 7;
        else if (field == 0 || len == 0)
            ret = 7;
        else if (strtoi(field, len, &config->data->nameCnt) != 1)
            ret = 7;
        else if (config->data->nameCnt < 1 || config->data->nameCnt > 100)
            ret = 7;
        else {
            if ((config->data->names = internStarRec_PAL_calloc(config->data->nameCnt,
                                                                sizeof(*config->data->names))) == 0)
                ret = 2;
            else {
                for (i = 0; i < config->data->nameCnt; i++) {
                    if (dynstring_append(key, s_08156a68, s_08156aa8, i + 1) != 0)
                        ret = 7;
                    else {
                        ret = SaopConfig_GetString(config, section, key->str, &config->data->names[i]);
                        if (ret != 0) {
                            if (ret == 5)
                                ret = 0;
                            else
                                ret = 7;
                        } else
                            found = 1;
                    }
                    if (dynstring_reset(key) != 0)
                        ret = 7;
                }
                if (found == 0)
                    ret = 7;
            }
        }
        if (dynstring_deInit(&key) != 0)
            ret = 7;
    }
    return ret;
}

static inline int SaopConfig_LoadDevices(struct SaopConfig *config, const char *section)
{
    int ret = 0;
    unsigned int i;
    unsigned int count = 0;
    dynstring_t *key = 0;
    const char *field = 0;
    unsigned int len = 0;
    char *id = 0;

    if (config == 0)
        ret = 3;
    else if (section == 0)
        ret = 1;
    else if (config->data == 0)
        ret = 7;
    else if (dynstring_init(&key) != 0)
        ret = 7;
    else {
        ret = SaopConfig_GetString(config, section, s_08156a78, &config->data->f20);
        if (ret != 0) {
            if (ret != 5)
                ret = 7;
        } else {
            if (SaopConfig_CountFields(config->data->f20, StarRec_PAL_strlen(config->data->f20), &count) != 0 ||
                count != config->data->valueCnt)
                ret = 7;
            else {
                if ((config->data->values = internStarRec_PAL_calloc(count, sizeof(*config->data->values))) == 0)
                    ret = 2;
                else {
                    for (i = 0; i < config->data->valueCnt && ret == 0; i++) {
                        if (SaopConfig_FieldGet(config->data->f20, StarRec_PAL_strlen(config->data->f20), i, &field,
                                                &len) != 0)
                            ret = 7;
                        else {
                            id = internStarRec_PAL_calloc(len + 1, 1);
                            if (id == 0)
                                ret = 2;
                            else {
                                StarRec_PAL_memcpy(id, field, len);
                                id[len] = 0;
                                if (dynstring_append(key, s_08156ab8, s_08156ac0, id) != 0)
                                    ret = 7;
                                else {
                                    ret = SaopConfig_GetString(config, section, key->str, &config->data->values[i]);
                                    if (ret != 0) {
                                        if (ret != 5)
                                            ret = 7;
                                    }
                                }
                            }
                        }
                        if (dynstring_reset(key) != 0)
                            ret = 7;
                        if (id != 0) {
                            internStarRec_PAL_free(id);
                            id = 0;
                        }
                        field = 0;
                        len = 0;
                    }
                }
            }
        }
        if (dynstring_deInit(&key) != 0)
            ret = 7;
    }
    return ret;
}

static inline int SaopConfig_LoadCtrlParams(struct SaopConfig *config, const char *section)
{
    int ret = 0;

    if (config == 0)
        ret = 3;
    else if (section == 0)
        ret = 1;
    else if (config->data == 0)
        ret = 7;
    else {
        ret = SaopConfig_GetString(config, section, s_08156acc, &config->data->f28);
        if (ret != 0) {
            if (ret != 5)
                ret = 7;
        }
    }
    return ret;
}

static inline int SaopConfig_LoadData(struct SaopConfig *config, const char *section)
{
    int ret = 0;

    if (section == 0)
        ret = 1;
    else if (SaopConfig_FreeData(config) != 0)
        ret = 7;
    else {
        ret = SaopConfig_LoadDeviceCount(config, section);
        if (ret != 0) {
            if (ret != 5)
                ret = 7;
        } else if (ConfigMgr_GetValueIntegerElemDef(config->mgr, config->section->str, s_08156a84, 0, 10,
                                                    256, 100, &config->data->f0) != 0)
            ret = 7;
        else {
            ret = SaopConfig_LoadInputStream(config, section);
            if (ret != 0) {
                if (ret != 5)
                    ret = 7;
            } else {
            ret = SaopConfig_LoadInputChannels(config, section);
            if (ret != 0) {
                if (ret != 5)
                    ret = 7;
            } else {
                ret = SaopConfig_LoadDevices(config, section);
                if (ret != 0) {
                    if (ret != 5)
                        ret = 7;
                } else {
                    ret = SaopConfig_LoadCtrlParams(config, section);
                    if (ret != 0) {
                        if (ret != 5)
                            ret = 7;
                    }
                }
            }
        }
        }
    }
    return ret;
}

int SaopConfig_Load(struct SaopConfig *config, const char *mode, const char *section, struct SaopConfigData **data)
{
    int ret;

    if (config == 0)
        ret = 3;
    else if (section == 0 || mode == 0 || data == 0 || *data != 0)
        ret = 1;
    else if (config->data == 0)
        ret = 7;
    else {
        ret = SaopConfig_LoadData(config, section);
        if (ret != 0) {
            ret = 5;
            *data = config->next;
        } else
            *data = config->data;
    }
    return ret;
}
