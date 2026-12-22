/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "convert.h"

int SPMConvert_CheckNextLineError(struct SPMConverter *conv, int error, int *more) __asm__("FUN_080759f4");

extern char s_08148070[], s_081480b4[];

int SPMConvert_CheckNextLineError(struct SPMConverter *conv, int error, int *more)
{
    int ret = 1;
    int failed = 0;
    int state = 0;
    int line = 0;

    if (conv != 0 && more != 0) {
        if (dynstring_reset(conv->text) != 0)
            failed = 1;
        else if (StarRecSML_GetState(conv->sml, &state, &line) != 0)
            failed = 1;
        else if (dynstring_append(conv->text, s_08148070, line,
                                  error) != 0)
            failed = 1;
        if (failed == 0) {
            if (conv->stopOnError == 0) {
                CDispatcher_SendError2Router(conv->cdispatcher, conv->text->str);
                ret = 0;
                *more = 0;
            } else {
                CDispatcher_SendInfo2Router(conv->cdispatcher, conv->text->str);
            }
        } else {
            if (conv->stopOnError == 0) {
                CDispatcher_SendError2Router(conv->cdispatcher, s_081480b4);
                ret = 0;
                *more = 0;
            } else {
                CDispatcher_SendInfo2Router(conv->cdispatcher, s_081480b4);
            }
        }
    }
    return ret;
}
