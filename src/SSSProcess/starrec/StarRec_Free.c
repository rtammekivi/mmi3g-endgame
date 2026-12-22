/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

extern struct StarRecRef *StarRec_refs[64] __asm__("d_081808c8");

void StarRec_Free(struct StarRec **handle)
{
    struct StarRec *rec = *handle;

    if (StarRecRef_Release(StarRec_refs, rec) >= 0 && rec != 0) {
        StarRecLexicon_Free(&rec->lexicon);
        StarRecModel_Free(&rec->f4);
        StarRecSearch_Free(&rec->f28);
        StarRecDict_Free(&rec->dict);
        StarRecFeat_Free(&rec->f12);
        if (rec->model != 0) {
            STARREC_FREE(rec->model->f24);
            STARREC_FREE(rec->model->f20);
            STARREC_FREE(rec->model->f28);
            STARREC_FREE(rec->model->f32);
            STARREC_FREE(rec->model->f40);
            STARREC_FREE(rec->model->f36);
            STARREC_FREE(rec->model->f44);
            STARREC_FREE(rec->model->f48);
            STARREC_FREE(rec->model);
        }
        STARREC_FREE(rec->f40);
        STARREC_FREE(rec->f44);
        STARREC_FREE(rec->f48);
        STARREC_FREE(*handle);
    }
}
