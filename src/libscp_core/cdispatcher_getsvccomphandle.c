#include "scp.h"

typedef struct SvcComp {
    void **handles;
    char **name;
    unsigned int count;
    struct SvcComp *next;
} SvcComp;

typedef struct SvcChannel {
    int a0[3];
    SvcComp *comps;
    int a16[5];
    struct SvcChannel *next;
} SvcChannel;

typedef struct SvcDispatcher {
    void *chan;
    int a4[3];
    SvcChannel *channels;
} SvcDispatcher;

int strtoi(const char *text, int len, int *value);
int CDChannel_SendError2Router(void *chan, const char *text);
char *StarRec_PAL_strrchr(const char *text, int c);

static __inline__ __attribute__((always_inline)) int sCDispatcher_ParseCompName(const char *name, unsigned int *instance, unsigned int *len)
{
    int ret = 0;
    int isNumber = 1;
    unsigned int size;
    char *sep;
    char *p;

    if (name == NULL || instance == NULL || len == NULL) {
        ret = 2;
    } else {
        *instance = 1;
        size = StarRec_PAL_strlen(name);
        *len = size;
        sep = StarRec_PAL_strrchr(name, '_');
        if (sep == NULL) {
            *instance = 1;
        } else {
            p = sep + 1;
            if (*p == 0) {
                isNumber = 0;
            } else {
                while (*p != 0 && isNumber) {
                    if (*p < '0') {
                        isNumber = 0;
                    } else if (*p > '9') {
                        isNumber = 0;
                    } else {
                        p++;
                    }
                }
            }
            if (isNumber) {
                if (strtoi(sep + 1, StarRec_PAL_strlen(sep + 1), (int *)instance) != 1) {
                    return 4;
                } else {
                    *len = size - StarRec_PAL_strlen(sep);
                    if (*instance == 0) {
                        return 2;
                    }
                }
            }
        }
    }
    return ret;
}

int CDispatcher_GetSvcCompHandle(SvcDispatcher *d, const char *name, void **handle)
{
    SvcChannel *channel = NULL;
    unsigned int instance = 1;
    unsigned int len = 0;
    int found = 0;
    SvcComp *comp;

    if (d == NULL || name == NULL || handle == NULL) {
        return 2;
    }
    *handle = NULL;
    if (sCDispatcher_ParseCompName(name, &instance, &len) != 0) {
        return 4;
    }
    for (channel = d->channels; channel != NULL && !found; channel = channel->next) {
        for (comp = channel->comps; comp != NULL && !found; comp = comp->next) {
            if (StarRec_PAL_strncmp(*comp->name, name, len) == 0 && len == StarRec_PAL_strlen(*comp->name)) {
                if (instance > comp->count) {
                    return 2;
                }
                *handle = comp->handles[instance - 1];
                found = 1;
            }
        }
    }
    if (*handle == NULL) {
        CDChannel_SendError2Router(d->chan, "CDispatcher_GetSvcCompHandle(): requested channel component not found.");
        return 4;
    }
    return 0;
}
