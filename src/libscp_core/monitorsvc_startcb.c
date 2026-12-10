#include "scp.h"

extern const char monitorOk[] __asm__("d_00043f08") __attribute__((visibility("hidden")));
extern const char monitorErrorText[] __asm__("d_00043fcc") __attribute__((visibility("hidden")));
extern const char monitorErrorKey[] __asm__("d_00043fdc") __attribute__((visibility("hidden")));
extern const char monitorInvalidValue[] __asm__("d_00045ba0") __attribute__((visibility("hidden")));
extern const char logToFile[] __asm__("d_0004643c") __attribute__((visibility("hidden")));
extern const char logToCom[] __asm__("d_00046448") __attribute__((visibility("hidden")));
extern const char logToBoth[] __asm__("d_00046454") __attribute__((visibility("hidden")));
extern const char logMode[] __asm__("d_0004664c") __attribute__((visibility("hidden")));

typedef struct MonCfg {
    char a[0x28];
    int mode;
} MonCfg;

typedef struct MonSvc {
    void *disp;
    int a4[9];
    int mode;
    int a44[17];
    MonCfg *cfg;
} MonSvc;

int CDispatcher_SendError2Router(void *d, const char *text);
int GCFStruct_GetIdentifier(void *msg, const char *name, char **out);
int sMonitor_SendFVResp(MonSvc *s, int *msg, const char *key, const char *value, int a, int b) __asm__("FUN_0001afb0");
int sMonitorSvc_CBStart(MonSvc *s, int *msg) __asm__("FUN_0001cb78");

int sMonitorSvc_CBStart(MonSvc *s, int *msg)
{
    int ret = 0;
    char *text = NULL;
    const char *result = monitorOk;
    int rc;
    MonSvc *d;

    if (s == NULL) {
        ret = 1;
    } else {
        if (d = s, msg == NULL) {
            CDispatcher_SendError2Router(d->disp, "monitorStartCb(): invalid message.");
            ret = 1;
        } else if (*msg != 1) {
            CDispatcher_SendError2Router(d->disp, "monitorStartCb(): invalid message type.");
            ret = 1;
        } else if ((rc = GCFStruct_GetIdentifier(msg, logMode, &text)) == 0) {
            if (StarRec_PAL_strcmp(text, logToCom) == 0) {
                d->cfg->mode = 2;
            } else if (StarRec_PAL_strcmp(text, logToFile) == 0) {
                d->cfg->mode = 1;
            } else if (StarRec_PAL_strcmp(text, logToBoth) == 0) {
                d->cfg->mode = 3;
            } else {
                result = monitorInvalidValue;
            }
            d->mode = d->cfg->mode;
        } else if (rc == 4) {
            d->cfg->mode = d->mode;
        } else {
            CDispatcher_SendError2Router(d->disp, "monitorStartCb(): GCFStruct_GetIdentifier(LogMode) failed.");
            result = monitorErrorText;
        }
        if (ret == 0 && sMonitor_SendFVResp(d, msg, monitorErrorKey, result, 0, 0) != 0) {
            CDispatcher_SendError2Router(d->disp, "monitorStartCb(): monitorSvcSendFVResp() failed.");
            ret = 1;
        }
    }
    return ret;
}
