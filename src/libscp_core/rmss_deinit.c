#include "scp.h"

typedef struct RmssData {
    char a0[276];
    char msg[24];
    void *parser;
    void *config;
    int a308;
    StarRec_PAL_Sema sema;
    int a316[2];
    char *name;
} RmssData;

typedef struct RmssChannel {
    int a0[4];
    RmssData *priv;
} RmssChannel;

extern const char rmssFile2[] __asm__("d_00055c2c") __attribute__((visibility("hidden")));

void CDM_ThrowMsg(void *m, const char *text, const char *file, int line, int type, int ret);
int SSSConfigMgr_Free(void **config);
int StarRec_Rmss_DeInit(RmssChannel **ppChannel);

int StarRec_Rmss_DeInit(RmssChannel **ppChannel)
{
    int ret = 0;
    RmssData *p;

    if (ppChannel == NULL) {
        CDM_ThrowMsg(NULL, "StarRec_Rmss_DeInit(): invalid parameter \"ppChannel\".", rmssFile2, 2366, 1, 1);
        ret = 2;
    } else if (*ppChannel == NULL) {
        CDM_ThrowMsg(NULL, "StarRec_Rmss_DeInit(): invalid parameter \"(*ppChannel)\".", rmssFile2, 2372, 1, 1);
        ret = 2;
    } else {
        p = (*ppChannel)->priv;
        if (p != NULL) {
            if (p->config != NULL && p->name != NULL) {
                internStarRec_PAL_free(p->name);
                p->name = NULL;
            }
            if (p->config != NULL && SSSConfigMgr_Free(&p->config) != 0) {
                CDM_ThrowMsg(p->msg, "StarRec_Rmss_DeInit(): SSSConfigMgr_Free() failed.", rmssFile2, 2404, 1, 1);
                ret = 4;
            }
            if (p->parser != NULL && GCFParse_DeInit(&p->parser) != 0) {
                CDM_ThrowMsg(p->msg, "StarRec_Rmss_DeInit(): GCFParse_DeInit() failed.", rmssFile2, 2416, 1, 1);
                ret = 4;
            }
            if (p->sema != NULL && StarRec_PAL_SemaDeInit(&p->sema) != 0) {
                CDM_ThrowMsg(p->msg, "StarRec_Rmss_DeInit(): StarRec_PAL_SemaDeInit() failed.", rmssFile2, 2428, 1,
                             1);
                ret = 4;
            }
            internStarRec_PAL_free(p);
        }
        internStarRec_PAL_free(*ppChannel);
        *ppChannel = NULL;
    }
    return ret;
}
