#include "cdchannel.h"

typedef struct GCFChannelData {
    int a0;
    void *channel;
    CDRouterIf *router;
} GCFChannelData;

extern const char gcfToolsFile[] __attribute__((visibility("hidden")));

void CDM_ThrowMsg(void *m, const char *text, const char *file, int line, int type, int ret);
int sGCFChannel_SendMsg2Router(GCFChannelData *cd, const char *msg) __asm__("FUN_0000c9fc");
int dynstring_init(char ***pds);
int dynstring_append(char **ds, const char *format, ...);
int dynstring_deInit(char ***pds);
int GCFChannel_SendCtrlRegf(GCFChannelData *cd, const char *name);

int GCFChannel_SendCtrlRegf(GCFChannelData *cd, const char *name)
{
    int ret = 0;
    char **ds = NULL;
    int rc;

    if (cd == NULL) {
        CDM_ThrowMsg(NULL, "GCFChannel_SendCtrlRegf(): invalid parameter \"pChannelData\".",
                     gcfToolsFile, 0x304, 1, 1);
        ret = 2;
    } else if (cd->channel == NULL) {
        CDM_ThrowMsg(NULL, "GCFChannel_SendCtrlRegf(): invalid parameter \"pChannelData->pChannel\".",
                     gcfToolsFile, 0x30a, 1, 1);
        ret = 2;
    } else if (cd->router == NULL) {
        CDM_ThrowMsg(NULL, "GCFChannel_SendCtrlRegf(): invalid parameter \"pChannelData->pRouter\".",
                     gcfToolsFile, 0x310, 1, 1);
        ret = 2;
    } else if (name == NULL) {
        CDM_ThrowMsg(cd, "GCFChannel_SendCtrlRegf(): invalid parameter \"pServiceName\".",
                     gcfToolsFile, 0x316, 1, 1);
        ret = 2;
    } else if (*name == 0) {
        CDM_ThrowMsg(cd, "GCFChannel_SendCtrlRegf(): invalid parameter \"(*pServiceName)\".",
                     gcfToolsFile, 0x31c, 1, 1);
        ret = 2;
    } else if (dynstring_init(&ds) != 0) {
        CDM_ThrowMsg(cd, "GCFChannel_SendCtrlRegf(): dynstring_init() failed.",
                     gcfToolsFile, 0x326, 1, 1);
        ret = 4;
    } else {
        if (dynstring_append(ds, "CTRL REGF ") != 0) {
            CDM_ThrowMsg(cd, "GCFChannel_SendCtrlRegf(): dynstring_append() failed.",
                         gcfToolsFile, 0x32f, 1, 1);
            ret = 4;
        } else if (dynstring_append(ds, name) != 0) {
            CDM_ThrowMsg(cd, "GCFChannel_SendCtrlRegf(): dynstring_append() failed.",
                         gcfToolsFile, 0x336, 1, 1);
            ret = 4;
        } else if (dynstring_append(ds, ";") != 0) {
            CDM_ThrowMsg(cd, "GCFChannel_SendCtrlRegf(): dynstring_append() failed.",
                         gcfToolsFile, 0x33d, 1, 1);
            ret = 4;
        } else {
            rc = sGCFChannel_SendMsg2Router(cd, *ds);
            ret = rc;
            if (rc != 0) {
                CDM_ThrowMsg(cd, "GCFChannel_SendCtrlRegf(): sGCFChannel_SendMsg2Router() failed.",
                             gcfToolsFile, 0x34a, 1, 1);
            }
        }
        if (dynstring_deInit(&ds) != 0) {
            CDM_ThrowMsg(cd, "GCFChannel_SendCtrlRegf(): dynstring_deInit() failed.",
                         gcfToolsFile, 0x353, 1, 1);
            ret = 4;
        }
    }
    return ret;
}
