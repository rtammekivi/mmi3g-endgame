/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "match.h"

int Spellm_TwoListMatch_Deinit(void *handle) __asm__("FUN_080d97a8");
int Spellm_Deinit(void *handle) __asm__("FUN_080d4924");
int MatcherCloseMultiList(struct SPMMatcher *matcher) __asm__("FUN_08080acc");

extern char s_0814a44c[], s_0814a488[];

int MatcherCloseMultiList(struct SPMMatcher *matcher)
{
    int i;
    int ret = 1;

    if (matcher->multiList != 0) {
        internStarRec_PAL_free(matcher->multiList->name);
        matcher->multiList->name = 0;
        internStarRec_PAL_free(matcher->multiList->f16);
        matcher->multiList->f16 = 0;
        for (i = 0; i < matcher->multiList->count; i++) {
            if (i > 0)
                SPMMatchSCLDeleteOneSCL(matcher, matcher->multiList->names[i], 1);
            internStarRec_PAL_free(matcher->multiList->names[i]);
            matcher->multiList->names[i] = 0;
        }
        internStarRec_PAL_free(matcher->multiList->names);
        matcher->multiList->names = 0;
        if (matcher->multiList->twoListMatch != 0) {
            if (Spellm_TwoListMatch_Deinit(matcher->multiList->twoListMatch) != 0) {
                CDispatcher_SendError2Router(matcher->cdispatcher,
                                             s_0814a44c);
                matcher->state = 4;
                matcher->error = 6;
                ret = 6;
            }
        }
        if (matcher->multiList->spellm != 0) {
            if (Spellm_Deinit(matcher->multiList->spellm) != 0) {
                CDispatcher_SendError2Router(matcher->cdispatcher, s_0814a488);
                matcher->state = 4;
                matcher->error = 6;
                ret = 6;
            }
        }
        internStarRec_PAL_free(matcher->multiList);
        matcher->multiList = 0;
    }
    return ret;
}
