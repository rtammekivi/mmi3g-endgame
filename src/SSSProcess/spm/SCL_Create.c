/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "scl.h"

int SCL_Create(struct SCL **out, const char *name) __asm__("FUN_080843ac");

int SCL_Create(struct SCL **out, const char *name)
{
    int len;
    int res = 0;
    int ret = 1;
    struct SCL *scl = 0;

    if (out == 0 || name == 0) {
        ret = 0;
    } else if ((scl = internStarRec_PAL_calloc(1, 64)) == 0) {
        ret = 0;
    } else if ((res = StarRec_PAL_MutexInit(&scl->mutex)) != 0) {
        internStarRec_PAL_free(scl);
        scl = 0;
        ret = 0;
    } else {
        if ((len = StarRec_PAL_strlen(name)) == 0) {
            StarRec_PAL_MutexDeInit(&scl->mutex);
            internStarRec_PAL_free(scl);
            scl = 0;
            ret = 0;
        } else if ((scl->name = internStarRec_PAL_calloc(len + 1, 1)) == 0) {
            StarRec_PAL_MutexDeInit(&scl->mutex);
            internStarRec_PAL_free(scl);
            scl = 0;
            ret = 0;
        } else {
            StarRec_PAL_memcpy(scl->name, name, len);
            scl->name[len] = 0;
            scl->entries = 0;
            scl->f32 = 0;
            scl->collation = 0;
            scl->next = 0;
            scl->language = 0;
            scl->title = 0;
            scl->f56 = 0;
            scl->f52 = 0;
            scl->separator = ';';
            scl->pattern = 0;
            scl->data = 0;
            scl->f20 = 0;
            scl->f28 = 0;
        }
    }
    if (out != 0)
        *out = scl;
    return ret;
}
