/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Timer {
    unsigned int start;
    unsigned int duration;
    int running;
};

struct Lock {
    char pad0[8];
    void **mutex;
};

unsigned short Timer_Elapsed(struct Timer *timer) __asm__("FUN_08104e3c");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int StarRec_PAL_MutexInit(void **mutex) __asm__("FUN_08048380");
int StarRec_PAL_MutexDeInit(void **mutex) __asm__("FUN_08046924");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
int Timer_Running(struct Timer *timer) __asm__("FUN_08104e80");
int Lock_Init(struct Lock *lock) __asm__("FUN_08104ea0");
int Lock_DeInit(struct Lock *lock) __asm__("FUN_08104ee8");
int Lock_Wait(struct Lock *lock) __asm__("FUN_08104f2c");
int Lock_Signal(struct Lock *lock) __asm__("FUN_08104f5c");

int Timer_Running(struct Timer *timer)
{
    Timer_Elapsed(timer);
    return timer->running;
}

int Lock_Init(struct Lock *lock)
{
    int ret = 0;

    if (lock == 0)
        ret = 2;
    else if ((lock->mutex = internStarRec_PAL_malloc(sizeof(void *))) == 0)
        ret = 1;
    else if (StarRec_PAL_MutexInit(lock->mutex) != 0)
        ret = 1;
    return ret;
}

int Lock_DeInit(struct Lock *lock)
{
    int ret = 0;

    if (lock == 0)
        ret = 2;
    else if (StarRec_PAL_MutexDeInit(lock->mutex) != 0)
        ret = 1;
    else
        internStarRec_PAL_free(lock->mutex);
    return ret;
}

int Lock_Wait(struct Lock *lock)
{
    int ret = 0;

    if (lock == 0)
        ret = 2;
    else if (StarRec_PAL_MutexWait(*lock->mutex) != 0)
        ret = 1;
    return ret;
}

int Lock_Signal(struct Lock *lock)
{
    if (lock != 0)
        StarRec_PAL_MutexSignal(*lock->mutex);
    return 0;
}
