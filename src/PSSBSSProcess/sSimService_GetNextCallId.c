/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");

struct sSimService {
    char pad00[0x60];
    int callId;
    void *mutex;
};

int sSimService_GetNextCallId(struct sSimService *s, int *id) __asm__("FUN_08154e58");

int sSimService_GetNextCallId(struct sSimService *s, int *id)
{
    int ret = 0;

    if (s != 0) {
        if (StarRec_PAL_MutexWait(s->mutex) != 0)
            ret = -1;
        else {
            *id = s->callId;
            if (++s->callId <= 0)
                s->callId = 1;
            if (StarRec_PAL_MutexSignal(s->mutex) != 0)
                ret = -1;
        }
    }
    return ret;
}
