#include "scp.h"

typedef struct ConfigBlockItem {
    void *entry;
    struct ConfigBlockItem *next;
} ConfigBlockItem;

typedef struct ConfigBlock {
    ConfigBlockItem *first;
    struct ConfigBlock *next;
} ConfigBlock;

typedef struct ConfigMgr {
    StarRec_PAL_Mutex mutex;
    int a4;
    ConfigBlock *blocks;
    int state;
} ConfigMgr;

int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n);
int sConfig_ParseLine(const char *text, char ***prefix, char ***key, char ***value) __asm__("FUN_0000db70");
int sConfig_Add(ConfigMgr *c, char ***prefix, char ***key, char ***value, void **entry) __asm__("FUN_0000e428");
int sConfig_RemoveChain(ConfigMgr *c, void *entry) __asm__("FUN_0000e980");
int sConfigBlock_Free(ConfigBlock **block) __asm__("FUN_0000df2c");
int ConfigMgr_LoadStringArray(ConfigMgr *c, const char **lines);

static __inline__ int sConfigBlock_New(ConfigBlock **block)
{
    int ret = 0;

    if (*block != NULL) {
        ret = 2;
    } else {
        *block = internStarRec_PAL_calloc(1, sizeof(ConfigBlock));
        if (*block == NULL) {
            ret = 4;
        }
    }
    return ret;
}

static __inline__ void sConfigBlock_Commit(ConfigMgr *c, ConfigBlock **block)
{
    if (*block != NULL) {
        (*block)->next = c->blocks;
        c->blocks = *block;
        *block = NULL;
    }
}

static __inline__ int sConfigBlock_AddEntry(ConfigBlock *block, void **entry)
{
    int ret = 0;
    _Bool found = 0;
    ConfigBlockItem *n;
    ConfigBlockItem *e;

    if (block == NULL) {
        ret = 2;
    } else if (*entry == NULL) {
        ret = 2;
    } else {
        n = block->first;
        while ((n != NULL) & !found) {
            if (*entry == n->entry) {
                found = 1;
                *entry = NULL;
            } else {
                n = n->next;
            }
        }
        if (!found) {
            e = internStarRec_PAL_calloc(1, sizeof(ConfigBlockItem));
            if (e == NULL) {
                ret = 4;
            } else {
                e->entry = *entry;
                e->next = block->first;
                *entry = NULL;
                block->first = e;
            }
        }
    }
    return ret;
}

int ConfigMgr_LoadStringArray(ConfigMgr *c, const char **lines)
{
    int ret = 0;
    int inBlock = 0;
    char **sec = NULL;
    char **key = NULL;
    char **val = NULL;
    void *entry = NULL;
    ConfigBlock *block = NULL;
    const char *line;

    if (c == NULL) {
        ret = 1;
    } else if (lines == NULL) {
        ret = 2;
    } else if (*lines == NULL) {
        ret = 2;
    } else if (StarRec_PAL_MutexWait(c->mutex) != 0) {
        ret = 3;
    } else {
        if (c->state == 1) {
            ret = 3;
        } else {
            while (((line = *lines) != NULL) & (ret == 0)) {
                entry = NULL;
                if (*line == '#') {
                    if (StarRec_PAL_strncmp("#BLOCK_BEGIN", line, StarRec_PAL_strlen("#BLOCK_BEGIN")) == 0) {
                        if (inBlock == 1 || sConfigBlock_New(&block) != 0) {
                            ret = 3;
                        } else {
                            inBlock = 1;
                        }
                    } else if (StarRec_PAL_strncmp("#BLOCK_END", line, StarRec_PAL_strlen("#BLOCK_END")) == 0) {
                        if (inBlock == 0 || block == NULL || block->first == NULL) {
                            ret = 3;
                        } else {
                            sConfigBlock_Commit(c, &block);
                            inBlock = 0;
                        }
                    }
                } else if (sConfig_ParseLine(line, &sec, &key, &val) != 0) {
                    ret = 3;
                } else if (key != NULL && val != NULL) {
                    if (sConfig_Add(c, &sec, &key, &val, &entry) != 0) {
                        ret = 3;
                    } else if (inBlock == 1) {
                        if (c->blocks != NULL && sConfig_RemoveChain(c, entry) != 0) {
                            ret = 3;
                        }
                        if (ret == 0) {
                            if (sConfigBlock_AddEntry(block, &entry) != 0) {
                                ret = 3;
                            }
                        }
                    }
                }
                lines++;
            }
            if (inBlock && ret == 0) {
                ret = 3;
            }
        }
        if (ret != 0 && block != NULL) {
            sConfigBlock_Free(&block);
        }
        if (StarRec_PAL_MutexSignal(c->mutex) != 0) {
            ret = 3;
        }
    }
    return ret;
}
