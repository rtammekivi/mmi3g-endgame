/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "verulelist.h"

extern char s_0814227c[], s_081422bc[], s_08142300[], s_08142354[], s_0814239c[], s_081423dc[], s_08142428[];

struct VERulePattern *CreateVERulePatternListElement(struct VERulePatternList *list, const char *rulename,
                                                     const char *patternfile)
{
    struct VERulePattern *p;

    if (list == 0)
        return 0;
    if (rulename == 0) {
        CDispatcher_SendError2Router(list->cdispatcher, s_0814227c);
        return 0;
    }
    if (patternfile == 0) {
        CDispatcher_SendError2Router(list->cdispatcher, s_081422bc);
        return 0;
    }
    p = internStarRec_PAL_malloc(sizeof(*p));
    if (p == 0) {
        CDispatcher_SendError2Router(list->cdispatcher, s_08142300);
        return 0;
    }
    p->next = 0;
    p->patternfile = 0;
    p->rulename = 0;
    p->rulename = internStarRec_PAL_malloc(StarRec_PAL_strlen(rulename) + 1);
    if (p->rulename == 0) {
        internStarRec_PAL_free(p);
        CDispatcher_SendError2Router(list->cdispatcher, s_08142354);
        return 0;
    }
    if (StarRec_PAL_strcpy(p->rulename, rulename) == 0) {
        internStarRec_PAL_free(p);
        internStarRec_PAL_free(p->rulename);
        CDispatcher_SendError2Router(list->cdispatcher, s_0814239c);
        return 0;
    }
    p->patternfile = internStarRec_PAL_malloc(StarRec_PAL_strlen(patternfile) + 1);
    if (p->patternfile == 0) {
        internStarRec_PAL_free(p);
        internStarRec_PAL_free(p->rulename);
        CDispatcher_SendError2Router(list->cdispatcher, s_081423dc);
        return 0;
    }
    if (StarRec_PAL_strcpy(p->patternfile, patternfile) == 0) {
        internStarRec_PAL_free(p);
        internStarRec_PAL_free(p->rulename);
        internStarRec_PAL_free(p->patternfile);
        CDispatcher_SendError2Router(list->cdispatcher, s_08142428);
        return 0;
    }
    return p;
}
