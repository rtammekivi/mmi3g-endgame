#include "scp.h"

typedef struct SasSendGcf {
    int type;
    int sub;
    int a8[3];
    const char *name;
} SasSendGcf;

typedef struct SasSendRouter {
    void *fn0;
    int (*releaseMsgBuffer)(struct SasSendRouter *r, char *msg);
} SasSendRouter;

typedef struct SasSendCfg {
    const char *name;
} SasSendCfg;

typedef struct SasSendData {
    int a0[4];
    void *parser;
    StarRec_PAL_Sema jobSema;
    SasSendRouter *router;
    int a28;
    SasSendCfg *cfg;
    int a36[7];
    int registered;
} SasSendData;

typedef struct SasSendServer {
    int a0[4];
    SasSendData *data;
} SasSendServer;

extern const char sasCtrlRack[] __asm__("d_00055a2c") __attribute__((visibility("hidden")));
extern const char sasTerm[] __asm__("d_00055a38") __attribute__((visibility("hidden")));
extern const char sasRegfOk[] __asm__("d_00055a3c") __attribute__((visibility("hidden")));

int GCFParse_ParseHeader(void *parser, char *msg, SasSendGcf **gcf);
int GCFParse_FreeGCFStruct(void *parser, SasSendGcf *gcf);
int sStore_SendString(SasSendServer *s, const char *text) __asm__("FUN_00037788");
int SpeechApiServer_SendMsg(SasSendServer *s, char *msg);

int SpeechApiServer_SendMsg(SasSendServer *s, char *msg)
{
    int ret = 0;
    SasSendGcf *gcf;
    SasSendData *d;
    int len;
    char *buf;

    if (s == NULL) {
        ret = 2;
    } else if ((d = s->data) == NULL) {
        ret = 2;
    } else {
        gcf = NULL;
        if (d->parser == NULL) {
            ret = 4;
        } else {
            if (GCFParse_ParseHeader(d->parser, msg, &gcf) == 0) {
                if (gcf->type == 5) {
                    if (gcf->sub == 12) {
                        len = StarRec_PAL_strlen(sasCtrlRack);
                        len += StarRec_PAL_strlen(sasTerm);
                        len += StarRec_PAL_strlen(d->cfg->name);
                        buf = internStarRec_PAL_calloc(1, len + 1);
                        if (buf != NULL) {
                            StarRec_PAL_strcpy(buf, sasCtrlRack);
                            StarRec_PAL_strcat(buf, d->cfg->name);
                            StarRec_PAL_strcat(buf, sasTerm);
                            if (sStore_SendString(s, buf) != 0) {
                                ret = 4;
                            }
                            internStarRec_PAL_free(buf);
                        } else {
                            ret = 3;
                        }
                    }
                } else if (gcf->type == 4) {
                    if (StarRec_PAL_strcmp(sasRegfOk, gcf->name) == 0) {
                        d->registered = 1;
                        if (d->jobSema != NULL) {
                            if (StarRec_PAL_SemaSignal(d->jobSema) != 0) {
                                ret = 2;
                            }
                        } else {
                            ret = 4;
                        }
                    }
                }
            } else {
                ret = 4;
            }
            if (gcf != NULL) {
                if (GCFParse_FreeGCFStruct(d->parser, gcf) != 0) {
                    ret = 4;
                }
            }
        }
        if (d->router->releaseMsgBuffer(d->router, msg) != 0) {
            ret = 4;
        }
    }
    return ret;
}
