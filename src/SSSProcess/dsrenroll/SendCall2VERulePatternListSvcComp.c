/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "enroll.h"

typedef struct dynstring {
    char *str;
} dynstring_t;

int dynstring_init(dynstring_t **ds);
int dynstring_append(dynstring_t *ds, const char *fmt, ...);
int dynstring_deInit(dynstring_t **ds);
int CDispatcher_SendMsg2Router(void *cdispatcher, const char *msg);
int SendCall2VERulePatternListSvcComp(struct SSDsrEnroll *enroll, const char *callname, const char *rulename,
                                      const char *patternfile) __asm__("FUN_08066618");

extern char s_08136e58[], s_08136ea8[], s_08136ef8[], s_08136f4c[], s_08136f9c[], s_08136fd8[], s_08137028[];

int SendCall2VERulePatternListSvcComp(struct SSDsrEnroll *enroll, const char *callname, const char *rulename,
                                      const char *patternfile)
{
    dynstring_t *ds = 0;

    if (enroll == 0)
        return 0;
    if (callname == 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08136e58);
        return 0;
    }
    if (rulename == 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08136ea8);
        return 0;
    }
    if (patternfile == 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08136ef8);
        return 0;
    }
    if (dynstring_init(&ds) != 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08136f4c);
        return 0;
    }
    dynstring_append(ds, s_08136f9c, ++enroll->f92[1], callname,
                     rulename, patternfile);
    if (CDispatcher_SendMsg2Router(enroll->cdispatcher, ds->str) != 0) {
        if (dynstring_deInit(&ds) != 0) {
            CDispatcher_SendError2Router(enroll->cdispatcher, s_08136fd8);
        }
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08137028);
        return 0;
    }
    if (dynstring_deInit(&ds) != 0) {
        CDispatcher_SendError2Router(enroll->cdispatcher, s_08136fd8);
    }
    return 1;
}
