/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsrservice.h"

int StarRec_PAL_strlen(const char *s);
int dynstring_allocAppendBuffer(struct DynString *s, int size);
int DsrF_GetParams(int handle, char *text, int size) __asm__("FUN_080aa298");
const char *DsrF_GetErrorText(int handle) __asm__("FUN_080aee48");
int SSDsr_GetStarRecParam(struct SSDsr *dsr, const char *name, char **value) __asm__("FUN_080eb3fc");

extern char s_081683fc[], s_08169498[], s_081694dc[], s_0816a394[], s_0816a3c0[], s_0816a3e8[], s_0816a404[];
extern char s_0816a438[], s_0816a43c[], s_0816a474[], s_0816a4ac[], s_0816a4d8[], s_0816a508[];

#define FREE_TEXT(dsr, text) \
    if ((text) != 0 && dynstring_deInit(&(text)) != 0) \
        CDispatcher_SendError2Router((dsr)->router, s_0816a43c)

int SSDsr_GetStarRecParam(struct SSDsr *dsr, const char *name, char **value)
{
    char *copy = 0;
    struct DynString *text = 0;
    unsigned int size;
    unsigned int i;
    int extra;
    int len;
    int err;


    if (dsr == 0)
        return 3;
    if (value == 0) {
        if (SSDsr_SetErrorMsg(dsr, s_0816a394, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_0816a404);
        return 3;
    }
    if (name == 0) {
        if (SSDsr_SetErrorMsg(dsr, s_0816a3c0, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_0816a404);
        return 3;
    }
    if (StarRec_PAL_strlen(name) == 0) {
        if (SSDsr_SetErrorMsg(dsr, s_0816a3e8, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_0816a404);
        return 3;
    }
    if (dynstring_init(&text) != 0) {
        if (SSDsr_SetErrorMsg(dsr, s_08169498, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_0816a4d8);
        return 3;
    }
    extra = 0;
    if (dynstring_append(text, s_0816a438, name) != 0) {
        FREE_TEXT(dsr, text);
        if (SSDsr_SetErrorMsg(dsr, s_081694dc, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_0816a474);
        return 3;
    }
    do {
        err = DsrF_GetParams(dsr->handle, text->text, text->size - 1);
        if (err != 0) {
            if (err == 6) {
                extra += 128;
                if (dynstring_allocAppendBuffer(text, extra) != 0) {
                    FREE_TEXT(dsr, text);
                    if (SSDsr_SetErrorMsg(dsr, s_0816a4ac, 0) != 1)
                        CDispatcher_SendError2Router(dsr->router, s_0816a4d8);
                    return 3;
                }
            } else {
                FREE_TEXT(dsr, text);
                if (SSDsr_SetErrorMsg(dsr, s_081683fc, DsrF_GetErrorText(dsr->handle)) != 1)
                    CDispatcher_SendError2Router(dsr->router, s_0816a4d8);
                return 3;
            }
        }
    } while (err == 6);
    len = StarRec_PAL_strlen(name);
    size = StarRec_PAL_strlen(text->text) - len;
    copy = internStarRec_PAL_malloc(size);
    if (copy == 0) {
        CDispatcher_SendError2Router(dsr->router, s_0816a508);
        return 3;
    }
    i = 0;
    if (i >= size - 1)
        goto end;
    do {
        copy[i] = text->text[len + i + 1];
        i++;
    } while (i < size - 1);
end:
    copy[i] = 0;
    *value = copy;
    FREE_TEXT(dsr, text);
    return 0;
}
