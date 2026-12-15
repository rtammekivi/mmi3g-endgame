/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

int GCFStruct_CreateRespHeader(void *req, void **resp);
int GCFStruct_AppendIdentFV(void *resp, const char *name, const char *value);
int GCFCreator_Create(void *resp, char **msg);
int GCFStruct_FreeGCFStruct(void *resp);

extern const char str_error[] __asm__("s_0811c3c0");

int GDM_BuildStatusReply(char **reply, void *req, const char *status) __asm__("FUN_08052970");

int GDM_BuildStatusReply(char **reply, void *req, const char *status)
{
    int ret = 0;
    void *resp = 0;
    char *msg = 0;

    if (reply == 0 || *reply != 0 || req == 0 || status == 0) {
        ret = 2;
    } else {
        if (GCFStruct_CreateRespHeader(req, &resp) != 0)
            ret = 4;
        else if (GCFStruct_AppendIdentFV(resp, str_error, status) != 0)
            ret = 4;
        else if (GCFCreator_Create(resp, &msg) != 0)
            ret = 4;
        else
            *reply = msg;
        if (GCFStruct_FreeGCFStruct(resp) != 0)
            ret = 4;
    }
    return ret;
}
