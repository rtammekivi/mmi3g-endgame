#include "scp.h"

typedef struct ISCoreSl {
    void *disp;
} ISCoreSl;

int GCFStruct_InitListFV(void **fv, const char *name);
int GCFStruct_AppendFV(void *hdr, void *fv);
int GCFStruct_AppendIdentFV(void *hdr, const char *name, const char *value);
int GCFStruct_FreeFV(void *fv);
int GCFStruct_AppendListFV(void *fv, void *list);
int CDispatcher_SendGCFStruct2Router(void *d, void *hdr);
int sIntegrity_Status(ISCoreSl *c, int code, const char **text) __asm__("FUN_0002ca2c");
int sISCore_SendNestedListFVResp(ISCoreSl *c, void *hdr, const char *name, void *list, const char *resp, int code)
    __asm__("FUN_0002da90");

int sISCore_SendNestedListFVResp(ISCoreSl *c, void *hdr, const char *name, void *list, const char *resp, int code)
{
    int ret = 0;
    void *tmp;
    void *empty;
    const char *text;
    void *lst = NULL;

    empty = NULL;
    tmp = NULL;
    text = NULL;

    if (c == NULL) {
        ret = 1;
    } else if (hdr == NULL) {
        ret = 1;
    } else if (name == NULL && list == NULL) {
        ret = 1;
    } else if (name != NULL && *name == 0 && list == NULL) {
        ret = 1;
    } else if (resp == NULL) {
        ret = 1;
    } else if (*resp == 0) {
        ret = 1;
    } else {
        if (list == NULL) {
            if (GCFStruct_InitListFV(&tmp, name) != 0 || GCFStruct_InitListFV(&empty, NULL) != 0
                || GCFStruct_AppendListFV(tmp, empty) != 0) {
                ret = 7;
            } else {
                lst = tmp;
                empty = NULL;
            }
        } else {
            lst = list;
        }
        if (ret == 0) {
            ret = 7;
            if (GCFStruct_AppendFV(hdr, lst) == 0) {
                ret = sIntegrity_Status(c, code, &text);
                if (ret != 0 || GCFStruct_AppendIdentFV(hdr, resp, text) != 0
                    || CDispatcher_SendGCFStruct2Router(c->disp, hdr) != 0) {
                    ret = 7;
                }
            }
        }
        if (ret != 0) {
            if (empty != NULL) {
                GCFStruct_FreeFV(empty);
            }
            if (tmp != NULL) {
                GCFStruct_FreeFV(tmp);
            }
        }
    }
    return ret;
}
