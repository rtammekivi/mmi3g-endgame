#include "scp.h"

int CDispatcher_SendError2Router(void *d, const char *text);
int CDispatcher_SendInfo2Router(void *d, const char *text);
void internStarRec_PAL_assert(int cond, const char *file, int line, const char *msg);

void CDC_ThrowMsg(void *d, const char *text, const char *file, int line, int type, int ret)
{
    if (text == NULL) {
    } else if (*text == 0) {
    } else {
        if (d != NULL) {
            if (type == 1) {
                CDispatcher_SendError2Router(d, text);
            } else if (type == 0) {
                CDispatcher_SendInfo2Router(d, text);
            }
        }
        if (ret == 1) {
            internStarRec_PAL_assert(0, file, line, text);
        }
    }
}
