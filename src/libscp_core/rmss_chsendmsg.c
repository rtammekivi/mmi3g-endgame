#include "scp.h"

typedef struct RmssSmGcf {
    int type;
    int sub;
} RmssSmGcf;

typedef struct RmssSmRouter {
    void *fn0;
    int (*releaseMsgBuffer)(struct RmssSmRouter *r, char *msg);
} RmssSmRouter;

typedef struct RmssSmCfg {
    int a0;
    int a4;
    const char *name;
} RmssSmCfg;

typedef struct RmssSmCd {
    int a0;
    int a4;
    RmssSmRouter *router;
    int a12;
    RmssSmCfg *cfg;
    int a20;
    void *parser;
} RmssSmCd;

typedef struct RmssSm {
    char a0[276];
    RmssSmCd cd;
} RmssSm;

typedef struct RmssSmCh {
    int a0[4];
    RmssSm *priv;
} RmssSmCh;

extern const char rmssFile2[] __asm__("d_00055c2c") __attribute__((visibility("hidden")));

void CDM_ThrowMsg(void *m, const char *text, const char *file, int line, int type, int ret);
int GCFParse_ParseHeader(void *parser, char *msg, RmssSmGcf **gcf);
int GCFParse_FreeGCFStruct(void *parser, RmssSmGcf *gcf);
int GCFChannel_SendCtrlRack(RmssSmCd *cd, const char *name);
int sRmss_ChSendMsg(RmssSmCh *ch, char *gcf) __asm__("FUN_0003a910");

int sRmss_ChSendMsg(RmssSmCh *ch, char *gcf)
{
    int ret = 0;
    RmssSmGcf *hdr = NULL;
    RmssSm *p;
    RmssSmCd *cd;
    register RmssSm *t __asm__("r4");

    if (ch == NULL) {
        CDM_ThrowMsg(NULL, "sRmss_ChSendMsg(): invalid parameter \"pChannel\".", rmssFile2, 517, 1, 1);
        ret = 2;
    } else if ((t = ch->priv) == NULL) {
        CDM_ThrowMsg(NULL, "sRmss_ChSendMsg(): invalid parameter \"pChannel->privateData\".", rmssFile2, 523, 1, 1);
        ret = 2;
    } else if (gcf == NULL) {
        CDM_ThrowMsg(NULL, "sRmss_ChSendMsg(): invalid parameter \"pGcfMsg\".", rmssFile2, 529, 1, 1);
        ret = 2;
    } else if (*gcf == 0) {
        CDM_ThrowMsg(NULL, "sRmss_ChSendMsg(): invalid parameter \"(*pGcfMsg)\".", rmssFile2, 535, 1, 1);
        ret = 2;
    } else {
        p = t;
        cd = &p->cd;
        if (p->cd.router == NULL) {
            CDM_ThrowMsg(cd, "sRmss_ChSendMsg(): invalid parameter \"pRmss->sChannelData.pRouter\".", rmssFile2,
                         552, 1, 1);
            ret = 2;
        } else if (GCFParse_ParseHeader(p->cd.parser, gcf, &hdr) != 0) {
            CDM_ThrowMsg(cd, "sRmss_ChSendMsg(): GCFParse_ParseHeader() failed.", rmssFile2, 561, 1, 1);
            ret = 4;
        } else {
            if (hdr->type == 5 && hdr->sub == 12) {
                ret = GCFChannel_SendCtrlRack(cd, p->cd.cfg->name);
                if (ret != 0) {
                    CDM_ThrowMsg(cd, "sRmss_ChSendMsg(): GCFChannel_SendCtrlRack() failed.", rmssFile2, 581, 1,
                                 1);
                }
            }
            if (GCFParse_FreeGCFStruct(p->cd.parser, hdr) != 0) {
                CDM_ThrowMsg(cd, "sRmss_ChSendMsg(): GCFParse_ParseHeader() failed.", rmssFile2, 591, 1, 1);
                ret = 4;
            }
        }
        if (p->cd.router->releaseMsgBuffer(p->cd.router, gcf) != 0) {
            CDM_ThrowMsg(cd, "sRmss_ChSendMsg(): sGCFRouter_ReleaseMsgBufferCB() failed.", rmssFile2, 601, 1, 1);
            ret = 4;
        }
    }
    return ret;
}
