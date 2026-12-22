/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "recogresult.h"

extern char s_0816fc98[], s_0816fcc0[];

int RecogResult_SendWordScores(struct Recog *recog, int count)
{
    struct DynString *text = 0;
    struct DynString *items = 0;
    int ret = 0;
    unsigned int i;

    if (recog == 0) {
        ret = RECOG_ERROR;
    } else if (recog->active == 0) {
        ret = RECOG_ERROR;
    } else if (recog->router == 0) {
        ret = RECOG_ERROR;
    } else if (recog->handle < 0) {
        ret = RECOG_ERROR;
    } else if (count <= 0) {
        ret = RECOG_ERROR;
    } else if (recog->hasResult != 1) {
        ret = 0;
    } else {
        if (dynstring_init(&text) != 0) {
            ret = RECOG_ERROR;
        } else if (dynstring_init(&items) != 0) {
            ret = RECOG_ERROR;
        } else if (dynstring_append(text, s_0816fc98) != 0) {
            ret = RECOG_ERROR;
        } else {
            if (count > recog->wordCount)
                count = recog->wordCount;
            for (i = 0; i < count; i++) {
                if (RecogResult_AddWordScores(recog, i, items, 1) != 0) {
                    ret = RECOG_ERROR;
                    i = count;
                }
            }
            if (count == 0 || ret != 0) {
                ret = RECOG_ERROR;
                if (dynstring_append(text, s_0816fcc0) == 0)
                    ret = 0;
                else
                    ret = RECOG_ERROR;
            } else {
                if (dynstring_append(text, items->text) != 0)
                    ret = RECOG_ERROR;
            }
            if (ret == 0 && CDispatcher_SendInfo2Router(recog->router, text->text) != 0)
                ret = RECOG_ERROR;
        }
        if (text != 0)
            dynstring_deInit(&text);
        if (items != 0)
            dynstring_deInit(&items);
    }
    return ret;
}

