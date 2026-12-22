/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

int CDispatcher_SendError2Router(void *cdispatcher, const char *msg);
int CDispatcher_SendInfo2Router(void *cdispatcher, const char *msg);
void internStarRec_PAL_assert(int cond, const char *file, int line, const char *msg);

void uarError(void *cdispatcher, int level, const char *msg, const char *file, int line) __asm__("FUN_0809e534");
int uarInfo(void *cdispatcher, const char *msg) __asm__("FUN_0809e594");

void uarError(void *cdispatcher, int level, const char *msg, const char *file, int line)
{
    if (msg != 0) {
        if (cdispatcher != 0)
            CDispatcher_SendError2Router(cdispatcher, msg);
        if (level == 1)
            internStarRec_PAL_assert(0, file, line, msg);
    }
}

int uarInfo(void *cdispatcher, const char *msg)
{
    if (msg != 0) {
        if (cdispatcher != 0)
            CDispatcher_SendInfo2Router(cdispatcher, msg);
    }
}
