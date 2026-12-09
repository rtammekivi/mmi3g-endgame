#include "scp.h"

typedef struct CDMRif {
    void *fn[4];
    int (*sendError)(struct CDMRif *r, void *chan, int id, const char *text);
    int (*sendInfo)(struct CDMRif *r, void *chan, int id, const char *text);
} CDMRif;

typedef struct CDM {
    int id;
    void *chan;
    CDMRif *rif;
} CDM;

void internStarRec_PAL_assert(int cond, const char *file, int line, const char *msg);

void CDM_ThrowMsg(CDM *m, const char *text, const char *file, int line, int type, int ret)
{
    if (text == NULL) {
    } else if (*text == 0) {
    } else {
        if (m != NULL && m->rif != NULL && m->chan != NULL) {
            if (type == 1) {
                m->rif->sendError(m->rif, m->chan, m->id, text);
            } else if (type == 0) {
                m->rif->sendInfo(m->rif, m->chan, m->id, text);
            }
        }
        if (ret == 1) {
            internStarRec_PAL_assert(0, file, line, text);
        }
    }
}
