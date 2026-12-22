/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer -fno-delete-null-pointer-checks */
#include "callback.h"

int dynstring_init(char ***str);
int dynstring_deInit(char ***str);
int SPMGetResultListPath(void *cdispatcher, const char *key, const char *name, const char *file,
                         char **path) __asm__("FUN_08078c64");
void SPMCheck_FreePath(void *cdispatcher, char **path) __asm__("FUN_08078e28");
int SPM_ResultListDeleteCB(void *data, struct GCFStruct *msg) __asm__("FUN_08074894");

extern char s_08145e4c[], s_08145f90[], s_08145f9c[], s_08145fa8[], s_08146dd4[], s_08146e18[], s_08146e24[],
    s_08146e68[], s_08146e7c[], s_08146eb0[], s_08146edc[], s_08146ee4[], s_08146f18[], s_08146f20[], s_08146f28[],
    s_08146f5c[], s_08146f68[];

static inline int TracerDeleteElem(struct SPM *spm, const char *name)
{
    int ret = 0;
    int locked = 1;
    int valid;

    if (spm == 0) {
        ret = 1;
    } else if (name == 0) {
        ret = 1;
    } else if (spm->tracing == 1) {
        if (StarRec_PAL_MutexWait(spm->traceMutex) != 0) {
            ret = 1;
            locked = 0;
        } else {
            ret = Tracer_DeleteElem(spm->tracer, s_08146f5c, name);
        }
        valid = spm != 0;
        if (locked & valid) {
            if (StarRec_PAL_MutexSignal(spm->traceMutex) != 0)
                ret = 1;
        }
    }
    return ret;
}

int SPM_ResultListDeleteCB(void *data, struct GCFStruct *msg)
{
    struct SPM *spm = data;
    const char *name = 0;
    const char *type = 0;
    char *path = 0;
    int failed = 0;
    unsigned fileType = 2;
    int ret = 0;
    char **text = 0;
    int r;

    if (spm == 0 || msg == 0) {
        ret = 1;
        failed = 1;
    } else if (msg->type != 1) {
        failed = 1;
    } else if (GCFStruct_GetString(msg, s_08145e4c, &name) != 0) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_08146dd4);
        if (BuildAndSendSimpleResp(spm->cdispatcher, 6, msg) != 1)
            ret = 1;
        ret = 0;
        failed = 1;
    } else if (GCFStruct_GetIdentifier(msg, s_08146e18, &type) != 0) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_08146e24);
        if (BuildAndSendSimpleResp(spm->cdispatcher, 6, msg) != 1)
            ret = 1;
        ret = 0;
        failed = 1;
    } else if (StarRec_PAL_strcmp(type, s_08145f90) == 0) {
        fileType = 0;
    } else if (StarRec_PAL_strcmp(type, s_08145f9c) == 0) {
        fileType = 1;
    } else if (StarRec_PAL_strcmp(type, s_08145fa8) == 0) {
        fileType = 2;
    } else {
        if (BuildAndSendSimpleResp(spm->cdispatcher, 4, msg) != 1)
            ret = 1;
        ret = 0;
        failed = 1;
    }
    if (failed == 0 && spm != 0) {
        if (SPMGetResultListPath(spm->cdispatcher, s_08146e68, type, name, &path) != 1) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_08146e7c);
            if (BuildAndSendSimpleResp(spm->cdispatcher, 6, msg) != 1)
                ret = 1;
            ret = 0;
            failed = 1;
        } else if (dynstring_init(&text) != 0) {
            BuildAndSendSimpleResp(spm->cdispatcher, 6, msg);
            CDispatcher_SendError2Router(spm->cdispatcher, s_08146eb0);
            return 1;
        } else {
            switch (fileType) {
            case 0:
                if (dynstring_append(text, s_08146edc, name) != 0) {
                    CDispatcher_SendError2Router(spm->cdispatcher, s_08146ee4);
                    if (BuildAndSendSimpleResp(spm->cdispatcher, 6, msg) != 1)
                        ret = 1;
                    ret = 0;
                    failed = 1;
                }
                break;
            case 1:
                if (dynstring_append(text, s_08146f18, name) != 0) {
                    CDispatcher_SendError2Router(spm->cdispatcher, s_08146ee4);
                    if (BuildAndSendSimpleResp(spm->cdispatcher, 6, msg) != 1)
                        ret = 1;
                    ret = 0;
                    failed = 1;
                }
                break;
            case 2:
                if (dynstring_append(text, s_08146f20, name) != 0) {
                    CDispatcher_SendError2Router(spm->cdispatcher, s_08146ee4);
                    if (BuildAndSendSimpleResp(spm->cdispatcher, 6, msg) != 1)
                        ret = 1;
                    ret = 0;
                    failed = 1;
                }
                break;
            default:
                CDispatcher_SendError2Router(spm->cdispatcher, s_08146f28);
                if (BuildAndSendSimpleResp(spm->cdispatcher, 4, msg) != 1)
                    ret = 1;
                ret = 0;
                failed = 1;
                break;
            }
        }
        if (failed == 0 && text != 0) {
            r = TracerDeleteElem(spm, *text);
            if (r != 0 && r != 2) {
                CDispatcher_SendError2Router(spm->cdispatcher, s_08146f68);
                if (BuildAndSendSimpleResp(spm->cdispatcher, 6, msg) != 1)
                    ret = 1;
                ret = 0;
            } else {
                r = StarRec_PAL_remove(path);
                if (r == 0 || r == 4) {
                    if (BuildAndSendSimpleResp(spm->cdispatcher, 1, msg) != 1)
                        ret = 1;
                } else {
                    if (BuildAndSendSimpleResp(spm->cdispatcher, 6, msg) != 1)
                        ret = 1;
                }
            }
        }
    }
    if (text != 0) {
        if (dynstring_deInit(&text) != 0)
            ret = 0;
    }
    if (path != 0 && spm != 0)
        SPMCheck_FreePath(spm->cdispatcher, &path);
    return ret;
}
