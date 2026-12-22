/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "recogresult.h"

extern char s_0816fd2c[], s_0816fd50[];

int RecogResult_SendSignalInfo(struct Recog *recog, int count)
{
    struct DynString *text = 0;
    int ret = 0;

    if (recog == 0 || recog->active == 0 || recog->router == 0 || recog->handle < 0) {
        ret = RECOG_ERROR;
    } else if (count <= 0) {
        ret = RECOG_ERROR;
    } else {
        if (dynstring_init(&text) != 0 || dynstring_append(text, s_0816fd2c, s_0816fd50) != 0
            || CDispatcher_SendInfo2Router(recog->router, text->text) != 0)
            ret = RECOG_ERROR;
        if (text != 0)
            dynstring_deInit(&text);
    }
    return ret;
}

