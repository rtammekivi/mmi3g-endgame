/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsrservice.h"

extern char s_08168138[], s_08168140[], d_08168147[], s_0816814c[];

int SSDsr_SendEvent2Router(struct SSDsr *handle, const char *name)
{
    struct DynString *text = 0;
    struct SSDsr *dsr = 0;

    if (handle == 0)
        return 0;
    dsr = handle;
    if (dynstring_init(&text) != 0)
        return 0;
    if (dynstring_append(text, s_08168138) != 0)
        return 0;
    if (dynstring_append(text, dsr->id->text) != 0)
        return 0;
    if (dynstring_append(text, s_08168140) != 0)
        return 0;
    if (dynstring_append(text, name) != 0)
        return 0;
    if (dynstring_append(text, d_08168147 + 1) != 0)
        return 0;
    if (CDispatcher_SendMsg2Router(dsr->router, text->text) != 0) {
        if (text != 0)
            dynstring_deInit(&text);
        CDispatcher_SendError2Router(dsr->router, s_0816814c);
        return 0;
    }
    if (text != 0)
        dynstring_deInit(&text);
    return 1;
}
