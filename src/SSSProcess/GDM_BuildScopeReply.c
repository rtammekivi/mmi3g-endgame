/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct GdmScopeResult {
    void *value;
    int f4;
    int kind;
};

int GCFStruct_CreateRespHeader(void *req, void **resp);
int GCFStruct_AppendIdentFV(void *resp, const char *name, const char *value);
int GCFStruct_AppendIntFV(void *resp, const char *name, int value);
int GCFCreator_Create(void *resp, char **msg);
int GCFStruct_FreeGCFStruct(void *resp);
int GDM_AppendResult(void *resp, void *db, int type, void **result, const char *name) __asm__("FUN_08051d98");

extern const char str_value[] __asm__("s_0811c3c8");
extern const char str_error[] __asm__("s_0811c3c0");

int GDM_BuildScopeReply(char **reply, void *db, void *req, struct GdmScopeResult *result, int type,
                        const char *status) __asm__("FUN_08052a08");

int GDM_BuildScopeReply(char **reply, void *db, void *req, struct GdmScopeResult *result, int type,
                        const char *status)
{
    int ret = 0;
    void *resp = 0;
    void *value;
    char *msg = 0;

    if (reply == 0 || *reply != 0 || req == 0 || status == 0) {
        ret = 2;
    } else if (GCFStruct_CreateRespHeader(req, &resp) != 0) {
        ret = 4;
    } else {
        if (db == 0 || result == 0) {
            if (GCFStruct_AppendIntFV(resp, str_value, 0) != 0)
                ret = 4;
        } else {
            if (result->kind == 1)
                value = result->value;
            else
                value = result;
            ret = GDM_AppendResult(resp, db, type, &value, str_value);
            if (ret != 0)
                ret = 4;
        }
        if (GCFStruct_AppendIdentFV(resp, str_error, status) != 0)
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
