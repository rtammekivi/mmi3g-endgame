/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsrservice.h"

int GCFStruct_GetIdentifier(struct DsrMessage *msg, const char *name, const char **value);
int GCFStruct_GetString(struct DsrMessage *msg, const char *name, const char **value);
int GCFStruct_AppendIdentFV(void *msg, const char *name, const char *value);
int StarRec_PAL_strcmp(const char *a, const char *b);
int StarRec_PAL_remove(const char *path);
void *StarRec_PAL_fopen(const char *path, const char *mode);
int StarRec_PAL_fclose(void *file);
int SS_GetFilePath(void *cdispatcher, const char *dirname, const char *filename, char **path) __asm__("FUN_0806d624");
int SS_GetCatFilePath(void *cdispatcher, const char *dirname, const char *cat_dirname, const char *cat,
                      const char *filename, char **path) __asm__("FUN_0806d3c0");
void SS_FreePath(char *path) __asm__("FUN_0806d7a0");
int SSDSR_DeleteFileAvailableCb(struct SSDsr *dsr, struct DsrMessage *msg) __asm__("FUN_080f0570");

extern char s_08167ed8[], s_08168324[], s_081688b8[], s_081688c4[], s_081693d8[], s_0816943c[], s_0816af30[];
extern char s_0816b658[], s_0816c728[], s_08170bc4[], s_08170c00[], s_08170c38[], s_08170c6c[], s_08170ca8[];
extern char s_08170cb4[], s_08170cf4[], s_08170d00[], s_08170d40[], s_08170d4c[], s_08170d8c[], s_08170dbc[];
extern char s_08170dc8[], s_08170dd8[], s_08170df0[], s_08170e08[], s_08170e1c[], s_08170e2c[], s_08170e3c[];
extern char s_08170e50[], s_08170e64[], s_08170e70[], s_08170e7c[], s_08170e8c[], s_08170e98[], s_08170ea4[];
extern char s_08170eb4[], s_08170ec0[], s_08170ef0[], s_08170ef4[], s_08170f00[], s_08170f4c[];

static inline int SSDSR_DeleteFileAvailable(struct SSDsr *dsr, int check, const char *directory, const char *category,
                                            const char *filename)
{
    int ok = 1;
    int err = 0;
    char *path = 0;
    void *file;

    if (dsr->router == 0) {
        ok = 0;
    } else if (directory == 0 || category == 0 || filename == 0) {
        CDispatcher_SendError2Router(dsr->router, s_08170d8c);
        ok = 0;
    } else {
        if (StarRec_PAL_strcmp(s_08170dbc, directory) == 0)
            err = SS_GetFilePath(dsr->router, s_081693d8, filename, &path);
        else if (StarRec_PAL_strcmp(s_08170dc8, directory) == 0)
            err = SS_GetFilePath(dsr->router, s_0816943c, filename, &path);
        else if (StarRec_PAL_strcmp(s_08170dd8, directory) == 0)
            err = SS_GetFilePath(dsr->router, s_0816af30, filename, &path);
        else if (StarRec_PAL_strcmp(s_08170df0, directory) == 0)
            err = SS_GetFilePath(dsr->router, s_0816c728, filename, &path);
        else if (StarRec_PAL_strcmp(s_08170e08, directory) == 0)
            err = SS_GetFilePath(dsr->router, s_08168324, filename, &path);
        else if (StarRec_PAL_strcmp(s_08170e1c, directory) == 0)
            err = SS_GetFilePath(dsr->router, s_08170e2c, filename, &path);
        else if (StarRec_PAL_strcmp(s_08170e3c, directory) == 0)
            err = SS_GetFilePath(dsr->router, s_08170e50, filename, &path);
        else if (StarRec_PAL_strcmp(s_08170e64, directory) == 0)
            err = SS_GetCatFilePath(dsr->router, s_08170e70, s_08170e7c, category, filename, &path);
        else if (StarRec_PAL_strcmp(s_08170e8c, directory) == 0)
            err = SS_GetCatFilePath(dsr->router, s_08170e98, s_08170ea4, category, filename, &path);
        else if (StarRec_PAL_strcmp(s_08170eb4, directory) == 0)
            err = SS_GetFilePath(dsr->router, s_0816b658, filename, &path);
        if (err == 0) {
            CDispatcher_SendError2Router(dsr->router, s_08170ec0);
            ok = 0;
        } else if (check == 0) {
            if (StarRec_PAL_remove(path) != 0)
                ok = 0;
        } else {
            file = StarRec_PAL_fopen(path, s_08170ef0);
            if (file == 0)
                ok = 0;
            else if (StarRec_PAL_fclose(file) == -1)
                ok = 0;
        }
    }
    SS_FreePath(path);
    return ok;
}

int SSDSR_DeleteFileAvailableCb(struct SSDsr *dsr, struct DsrMessage *msg)
{
    int ret = 0;
    int check = 0;
    int err;
    const char *directory = 0;
    const char *category = 0;
    const char *filename = 0;
    void *response = 0;

    if (dsr == 0) {
        ret = 1;
    } else if (msg == 0) {
        CDispatcher_SendError2Router(dsr->router, s_08170bc4);
        ret = 1;
    } else if (SSDsr_SetErrorMsg(dsr, 0, 0) != 1) {
        CDispatcher_SendError2Router(dsr->router, s_08170c00);
    } else if (msg->type != 1) {
        CDispatcher_SendError2Router(dsr->router, s_08170c38);
        ret = 1;
    } else if (GCFStruct_CreateRespHeader(msg, &response) != 0) {
        CDispatcher_SendError2Router(dsr->router, s_08170c6c);
        ret = 1;
    } else if (GCFStruct_GetIdentifier(msg, s_08170ca8, &directory) != 0) {
        CDispatcher_SendError2Router(dsr->router, s_08170cb4);
        ret = 1;
    } else if (GCFStruct_GetString(msg, s_08170cf4, &category) != 0) {
        CDispatcher_SendError2Router(dsr->router, s_08170d00);
        ret = 1;
    } else if (GCFStruct_GetString(msg, s_08170d40, &filename) != 0) {
        CDispatcher_SendError2Router(dsr->router, s_08170d4c);
        ret = 1;
    } else {
        if (StarRec_PAL_strcmp(s_08167ed8, msg->name->text) != 0)
            check = 1;
        else
            ret = 0;
        if (SSDSR_DeleteFileAvailable(dsr, check, directory, category, filename) != 1)
            err = GCFStruct_AppendIdentFV(response, s_08170ef4, s_081688b8);
        else
            err = GCFStruct_AppendIdentFV(response, s_08170ef4, s_081688c4);
        if (err != 0) {
            CDispatcher_SendError2Router(dsr->router, s_08170f00);
            ret = 1;
        }
        if (CDispatcher_SendGCFStruct2Router(dsr->router, response) != 0) {
            CDispatcher_SendError2Router(dsr->router, s_08170f4c);
            ret = 1;
        } else {
            response = 0;
        }
    }
    if (response != 0)
        GCFStruct_FreeGCFStruct(response);
    return ret;
}
