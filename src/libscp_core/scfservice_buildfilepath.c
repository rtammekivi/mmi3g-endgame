#include "scp.h"

typedef struct ScfSvc {
    void *disp;
} ScfSvc;

typedef struct SvcConfig {
    int a[4];
    int type;
    const char *value;
} SvcConfig;

void CDC_ThrowMsg(void *d, const char *text, const char *file, int line, int type, int ret);
int CDispatcher_GetSvcConfig(void *d, const char *svc, const char *name, SvcConfig **out);
char *Files_MakeFileName(const char *dir, const char *file);
char *StarRec_PAL_strchr(const char *s, int c);
int sSCFService_BuildFilePath(ScfSvc *s, const char *base, const char *file, char **path) __asm__("FUN_00028020");

int sSCFService_BuildFilePath(ScfSvc *s, const char *base, const char *file, char **path)
{
    int ret = 0;
    SvcConfig *cfg = NULL;
    const char *dir = NULL;
    char *p;
    unsigned char c;

    if (s == NULL) {
        CDC_ThrowMsg(NULL, "sSCFService_BuildFilePath(): invalid parameter \"pSCFService\".", "sss/SW/scfservice/scfservice.c", 8610, 1, 1);
        ret = 2;
    } else if (base == NULL) {
        CDC_ThrowMsg(s->disp, "sSCFService_BuildFilePath(): invalid parameter \"pBaseDirFVName\".", "sss/SW/scfservice/scfservice.c", 8616, 1, 1);
        ret = 3;
    } else if (*base == 0) {
        CDC_ThrowMsg(s->disp, "sSCFService_BuildFilePath(): invalid parameter \"(*pBaseDirFVName)\".", "sss/SW/scfservice/scfservice.c", 8622, 1, 1);
        ret = 3;
    } else if (file == NULL) {
        CDC_ThrowMsg(s->disp, "sSCFService_BuildFilePath(): invalid parameter \"pFileName\".", "sss/SW/scfservice/scfservice.c", 8628, 1, 1);
        ret = 3;
    } else if ((c = *file) == 0) {
        CDC_ThrowMsg(s->disp, "sSCFService_BuildFilePath(): invalid parameter \"(*pFileName)\".", "sss/SW/scfservice/scfservice.c", 8634, 1, 1);
        ret = 3;
    } else if (path == NULL) {
        CDC_ThrowMsg(s->disp, "sSCFService_BuildFilePath(): invalid parameter \"ppFilePath\".", "sss/SW/scfservice/scfservice.c", 8640, 1, 1);
        ret = 3;
    } else if (*path != NULL) {
        CDC_ThrowMsg(s->disp, "sSCFService_BuildFilePath(): invalid parameter \"(*ppFilePath)\".", "sss/SW/scfservice/scfservice.c", 8646, 1, 1);
        ret = 3;
    } else {
        if (c != '\\' && c != '/' && c != '.' && file[1] != ':') {
            if (CDispatcher_GetSvcConfig(s->disp, "SCFService", base, &cfg) != 0) {
                CDC_ThrowMsg(s->disp, "sSCFService_BuildFilePath(): CDispatcher_GetSvcConfig() failed.", "sss/SW/scfservice/scfservice.c", 8668, 1, 1);
                ret = 1;
            } else if (cfg == NULL || cfg->type != 2 || cfg->value == NULL) {
                CDC_ThrowMsg(s->disp, "sSCFService_BuildFilePath(): invalid feature value.", "sss/SW/scfservice/scfservice.c", 8676, 1, 1);
                ret = 1;
            } else {
                dir = cfg->value;
            }
        }
        if (ret == 0) {
            p = Files_MakeFileName(dir, file);
            *path = p;
            if (p == NULL) {
                CDC_ThrowMsg(s->disp, "sSCFService_BuildFilePath(): Files_MakeFileName() failed.", "sss/SW/scfservice/scfservice.c", 8698, 1, 1);
                ret = 1;
            } else {
                while (1) {
                    p = StarRec_PAL_strchr(p, 92);
                    if (p == NULL) {
                        break;
                    }
                    *p = 47;
                }
            }
        }
    }
    return ret;
}
