#include "cdchannel.h"

typedef struct GCFChannelData {
    int a0;
    void *channel;
    CDRouterIf *router;
} GCFChannelData;

extern const char gcfToolsFile[] __attribute__((visibility("hidden")));
extern const char gcfSemicolon[] __attribute__((visibility("hidden")));

void CDM_ThrowMsg(void *m, const char *text, const char *file, int line, int type, int ret);
int sGCFChannel_SendMsg2Router(GCFChannelData *cd, const char *msg) __asm__("FUN_0000c9fc");
int dynstring_init(char ***pds);
int dynstring_append(char **ds, const char *format, ...);
int dynstring_deInit(char ***pds);
int GCFChannel_SendCtrlRack(GCFChannelData *cd, const char *name);

int GCFChannel_SendCtrlRack(GCFChannelData *cd, const char *name)
{
    int ret = 0;
    char **ds = NULL;
    int rc;

    if (cd == NULL) {
        CDM_ThrowMsg(NULL, "GCFChannel_SendCtrlRack(): invalid parameter \"pChannelData\".",
                     gcfToolsFile, 0x36f, 1, 1);
        ret = 2;
    } else if (cd->channel == NULL) {
        CDM_ThrowMsg(NULL, "GCFChannel_SendCtrlRack(): invalid parameter \"pChannelData->pChannel\".",
                     gcfToolsFile, 0x375, 1, 1);
        ret = 2;
    } else if (cd->router == NULL) {
        CDM_ThrowMsg(NULL, "GCFChannel_SendCtrlRack(): invalid parameter \"pChannelData->pRouter\".",
                     gcfToolsFile, 0x37b, 1, 1);
        ret = 2;
    } else if (name == NULL) {
        CDM_ThrowMsg(cd, "GCFChannel_SendCtrlRack(): invalid parameter \"pServiceName\".",
                     gcfToolsFile, 0x381, 1, 1);
        ret = 2;
    } else if (*name == 0) {
        CDM_ThrowMsg(cd, "GCFChannel_SendCtrlRack(): invalid parameter \"(*pServiceName)\".",
                     gcfToolsFile, 0x387, 1, 1);
        ret = 2;
    } else if (dynstring_init(&ds) != 0) {
        CDM_ThrowMsg(cd, "GCFChannel_SendCtrlRack(): dynstring_init() failed.",
                     gcfToolsFile, 0x391, 1, 1);
        ret = 4;
    } else {
        if (dynstring_append(ds, "CTRL RACK ") != 0) {
            CDM_ThrowMsg(cd, "GCFChannel_SendCtrlRack(): dynstring_append() failed.",
                         gcfToolsFile, 0x39a, 1, 1);
            ret = 4;
        } else if (dynstring_append(ds, name) != 0) {
            CDM_ThrowMsg(cd, "GCFChannel_SendCtrlRack(): dynstring_append() failed.",
                         gcfToolsFile, 0x3a1, 1, 1);
            ret = 4;
        } else if (dynstring_append(ds, gcfSemicolon) != 0) {
            CDM_ThrowMsg(cd, "GCFChannel_SendCtrlRack(): dynstring_append() failed.",
                         gcfToolsFile, 0x3a8, 1, 1);
            ret = 4;
        } else {
            rc = sGCFChannel_SendMsg2Router(cd, *ds);
            ret = rc;
            if (rc != 0) {
                CDM_ThrowMsg(cd, "GCFChannel_SendCtrlRack(): sGCFChannel_SendMsg2Router() failed.",
                             gcfToolsFile, 0x3b5, 1, 1);
            }
        }
        if (dynstring_deInit(&ds) != 0) {
            CDM_ThrowMsg(cd, "GCFChannel_SendCtrlRack(): dynstring_deInit() failed.",
                         gcfToolsFile, 0x3be, 1, 1);
            ret = 4;
        }
    }
    return ret;
}
