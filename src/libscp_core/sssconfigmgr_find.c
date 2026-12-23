#include "scp.h"

typedef struct SharedConfig {
    void *mgr;
    char *name;
    int refs;
    int a12;
    struct SharedConfig *next;
} SharedConfig;

typedef struct FrShared {
    int a0;
    SharedConfig *first;
} FrShared;

extern FrShared *sharedLock __asm__("d_00059c50") __attribute__((visibility("hidden")));

int ConfigMgr_Init(void **mgr);
int ConfigMgr_DeInit(void **mgr);
int StarRec_PAL_strcmp(const char *a, const char *b);
int sSSSConfigMgr_Find(const char *name, SharedConfig **out) __asm__("FUN_00021398");

static __inline__ int sSSSConfigMgr_Search(const char *name, SharedConfig **out)
{
    SharedConfig *e = sharedLock->first;
    int ret = 9;

    while (e != NULL && ret != 0) {
        if (StarRec_PAL_strcmp(name, e->name) == 0) {
            *out = e;
            ret = 0;
        } else {
            e = e->next;
        }
    }
    return ret;
}

static __inline__ int sSSSConfigMgr_New(const char *name, void *mgr, SharedConfig **out)
{
    int ret = 0;
    SharedConfig *e;
    SharedConfig *last = NULL;
    SharedConfig *p;

    if (name == NULL || *name == '\0') {
        ret = 2;
    } else if (mgr == NULL) {
        ret = 2;
    } else if (out == NULL) {
        ret = 2;
    } else if (*out != NULL) {
        ret = 2;
    } else if (sharedLock == NULL) {
        ret = 3;
    } else if ((e = internStarRec_PAL_calloc(1, sizeof(SharedConfig))) == NULL) {
        ret = 4;
    } else {
        if ((e->name = internStarRec_PAL_calloc(StarRec_PAL_strlen(name) + 1, 1)) == NULL) {
            ret = 4;
        } else {
            StarRec_PAL_strcpy(e->name, name);
            e->refs = 1;
            e->mgr = mgr;
            e->a12 = 0;
            e->next = NULL;
            for (p = sharedLock->first; p != NULL; p = p->next) {
                last = p;
            }
            if (last == NULL) {
                sharedLock->first = e;
            } else {
                last->next = e;
            }
            *out = e;
            e = NULL;
        }
        if (ret != 0) {
            if (e != NULL) {
                if (e->name != NULL) {
                    internStarRec_PAL_free(e->name);
                }
                internStarRec_PAL_free(e);
            }
        }
    }
    return ret;
}

int sSSSConfigMgr_Find(const char *name, SharedConfig **out)
{
    int ret = 0;
    void *mgr = NULL;

    if (out == NULL) {
        ret = 2;
    } else if (*out != NULL) {
        ret = 2;
    } else if (sharedLock == NULL) {
        ret = 3;
    } else {
        if (name == NULL || *name == '\0') {
            if (sharedLock->first == NULL) {
                ret = 9;
            } else {
                *out = sharedLock->first;
                sharedLock->first->refs++;
            }
        } else {
            ret = sSSSConfigMgr_Search(name, out);
            switch (ret) {
            case 0:
                (*out)->refs++;
                break;
            case 9:
                ret = ConfigMgr_Init(&mgr);
                if (ret == 0) {
                    ret = sSSSConfigMgr_New(name, mgr, out);
                }
                break;
            }
        }
        if (ret != 0 && mgr != NULL) {
            ConfigMgr_DeInit(&mgr);
        }
    }
    return ret;
}
