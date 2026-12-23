/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

unsigned int StarRec_PAL_SemaTryWait(void *sema);
void *memset(void *dst, int value, unsigned int n);

int SttsJob_Finish(struct SttsJob *job)
{
    int ret = 0;
    int type = 0;
    int endType = 2;
    void *msg = 0;
    int status[3];
    int i;
    unsigned int r;

    memset(status, 0, sizeof(status));
    if (job == 0) {
        ret = 1;
    } else if (job->state != 3 && job->state != 4) {
        ret = 2;
    } else if (MsgQueue_GetStatus(job->queue, status) != 0) {
        ret = 10;
    } else {
        if (job->state == 4) {
            type = 3;
            endType = 4;
        }
        if (status[0] != 0) {
            for (i = 0; (i < status[0]) & (ret == 0); i++) {
                if (MsgQueue_ReceiveMsg(job->queue, &msg) != 0 ||
                    (msg != 0 && STTS_FireCallback(job, (struct SttsEvent *)&msg, type) != 0))
                    ret = 10;
            }
        }
        if (ret == 0) {
            ret = STTS_FireCallback(job, (struct SttsEvent *)&job->output, endType);
            if (ret == 0) {
                job->output = 0;
                job->callback = 0;
                job->arg = 0;
                job->state = 0;
                job->f76 = 0;
                if (job->buffer != 0) {
                    internStarRec_PAL_free(job->buffer);
                    job->buffer = 0;
                }
                do {
                    r = StarRec_PAL_SemaTryWait(job->sema);
                    if (r > 1)
                        ret = 10;
                } while ((r != 1) & (ret == 0));
            }
        }
    }
    return ret;
}
