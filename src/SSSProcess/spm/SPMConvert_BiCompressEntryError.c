/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "convert.h"

int SPMConvert_BiCompressEntryError(struct SPMConverter *conv, int error, const char *entry) __asm__("FUN_080758d8");

extern char s_08148008[], s_0814804c[];

int SPMConvert_BiCompressEntryError(struct SPMConverter *conv, int error, const char *entry)
{
    int ret = 1;
    int failed = 0;
    int state = 0;
    int line = 0;

    if (conv != 0 && entry != 0) {
        if (dynstring_reset(conv->text) != 0)
            failed = 1;
        else if (StarRecSML_GetState(conv->sml, &state, &line) != 0)
            failed = 1;
        else if (dynstring_append(conv->text, s_08148008, entry,
                                  line, error) != 0)
            failed = 1;
        if (failed == 0) {
            if (conv->stopOnEntryError == 0 && (error == 7 || error == 9 || error == 11 || error == 12)) {
                CDispatcher_SendInfo2Router(conv->cdispatcher, conv->text->str);
            } else {
                CDispatcher_SendError2Router(conv->cdispatcher, conv->text->str);
                ret = 0;
            }
        } else {
            if (conv->stopOnEntryError == 0 && (error == 7 || error == 9 || error == 11 || error == 12)) {
                CDispatcher_SendInfo2Router(conv->cdispatcher, s_0814804c);
            } else {
                CDispatcher_SendError2Router(conv->cdispatcher, s_0814804c);
                ret = 0;
            }
        }
    }
    return ret;
}
