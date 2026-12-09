#include "scp.h"

typedef struct StoreIf {
    int (*alloc)(struct StoreIf *s, int size, char **out);
    int (*release)(struct StoreIf *s, char *buf);
    int (*send)(struct StoreIf *s, void *owner, char *buf, int size);
} StoreIf;

typedef struct StoreCtx {
    int a[6];
    StoreIf *store;
} StoreCtx;

typedef struct StoreOwner {
    int a[4];
    StoreCtx *ctx;
} StoreOwner;

int sStore_SendString(StoreOwner *o, const char *str) __asm__("FUN_00037788");

int sStore_SendString(StoreOwner *o, const char *str)
{
    int ret;
    StoreCtx *ctx = NULL;
    char *buf = NULL;
    int len;

    if (o != NULL && str != NULL) {
        ctx = o->ctx;
        if (ctx != NULL) {
            len = StarRec_PAL_strlen(str) + 1;
            if (ctx->store->alloc(ctx->store, len, &buf) != 0) {
                ret = 6;
            } else {
                StarRec_PAL_strcpy(buf, str);
                if (ctx->store->send(ctx->store, o, buf, 256) != 0) {
                    ctx->store->release(ctx->store, buf);
                    ret = 6;
                } else {
                    ret = 0;
                }
            }
        } else {
            ret = 5;
        }
    } else {
        ret = 5;
    }
    return ret;
}
