/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

int GCFStruct_CreateRespHeader(void *req, void **resp);
int GCFStruct_AppendIdentFV(void *resp, const char *name, const char *value);
int GCFCreator_Create(void *resp, char **msg);
int GCFStruct_FreeGCFStruct(void *resp);
int GDM_AppendVersionList(void *resp, const char *name, void *list, unsigned int n) __asm__("FUN_080514ec");

extern const char str_defVersionList[] __asm__("s_0811c3d0");
extern const char str_needVersionList[] __asm__("s_0811c3e4");
extern const char str_getversionError[] __asm__("s_0811c3f8");

int GDM_BuildVersionReply(char **reply, void *req, void *def, unsigned int ndef, void *need, unsigned int nneed,
                          const char *status) __asm__("FUN_08052b04");

int GDM_BuildVersionReply(char **reply, void *req, void *def, unsigned int ndef, void *need, unsigned int nneed,
                          const char *status)
{
    int ret = 0;
    void *resp = 0;
    char *msg = 0;

    if (reply == 0 || *reply != 0 || req == 0 || status == 0) {
        ret = 2;
    } else if (GCFStruct_CreateRespHeader(req, &resp) != 0) {
        ret = 4;
    } else {
        if (GDM_AppendVersionList(resp, str_defVersionList, def, ndef) != 0)
            ret = 4;
        else if (GDM_AppendVersionList(resp, str_needVersionList, need, nneed) != 0)
            ret = 4;
        if (GCFStruct_AppendIdentFV(resp, str_getversionError, status) != 0)
            ret = 4;
        if (ret == 0) {
            if (GCFCreator_Create(resp, &msg) != 0)
                ret = 4;
            else
                *reply = msg;
        }
        if (GCFStruct_FreeGCFStruct(resp) != 0)
            ret = 4;
    }
    return ret;
}
