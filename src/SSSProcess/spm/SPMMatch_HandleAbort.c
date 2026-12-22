/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "match.h"

int Spellm_Abort(void *handle) __asm__("FUN_080d35fc");
int SPMResult_Abort(void *result) __asm__("FUN_0808196c");
int SPMMatch_HandleAbort(struct SPMMatcher *matcher) __asm__("FUN_08078ec4");

int SPMMatch_HandleAbort(struct SPMMatcher *matcher)
{
    int ret = 1;

    if (matcher == 0) {
        ret = 0;
    } else if (matcher->abort == 1) {
        matcher->state = 3;
        matcher->error = 1;
        if (Spellm_Abort(matcher->handle) != 0) {
            matcher->state = 4;
            matcher->error = 6;
            ret = 0;
        }
        if (SPMResult_Abort(matcher->result) != 1) {
            matcher->failed = 1;
            matcher->state = 4;
            matcher->error = 6;
            ret = 0;
        }
    }
    return ret;
}
