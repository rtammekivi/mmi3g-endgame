/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "match.h"

int SPMMatch_ReadNames(struct SPMMatcher *matcher, const char *name, struct SPMMultiListConfig ***names) __asm__("FUN_080792e0");
int SPMMatch_FreeNames(struct SPMMultiListConfig **names) __asm__("FUN_08079358");
int MatcherCloseMultiList(struct SPMMatcher *matcher) __asm__("FUN_08080acc");
int SPM_MatchSCLDelete(struct SPMMatcher *matcher, const char *name) __asm__("FUN_08081048");

int SPM_MatchSCLDelete(struct SPMMatcher *matcher, const char *name)
{
    struct SPMNameNode *node = 0;
    int ret = 1;
    struct SPMMultiListConfig **names = 0;

    if (matcher == 0 || name == 0)
        return 6;
    if (SPMMatch_ReadNames(matcher, name, &names) == 1) {
        node = (*names)->first;
        while (node != 0 && ret == 1) {
            if (node->name != 0) {
                ret = SPMMatchSCLDeleteOneSCL(matcher, node->name, matcher->config->temporary);
                if (ret != 1) {
                    matcher->state = 4;
                    matcher->error = 6;
                    ret = 6;
                }
            }
            node = node->next;
        }
        if (SPMMatch_FreeNames(names) != 1) {
            matcher->state = 4;
            matcher->error = 6;
            ret = 6;
        }
    } else if (matcher->multiList != 0 && StarRec_PAL_strcmp(name, matcher->multiList->name) == 0) {
        ret = MatcherCloseMultiList(matcher);
    } else {
        ret = SPMMatchSCLDeleteOneSCL(matcher, name, 0);
    }
    return ret;
}
