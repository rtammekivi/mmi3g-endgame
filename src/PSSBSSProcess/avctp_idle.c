/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int StarRec_PAL_SemaInit(void **s, int n) __asm__("FUN_08047120");
int StarRec_PAL_SemaWait(void *s) __asm__("FUN_08047dd0");
int StarRec_PAL_SemaSignal(void *s) __asm__("FUN_08047e24");

static void *sem;
static int waiting;

void avctp_idleInit(void)
{
    if (sem == 0 && StarRec_PAL_SemaInit(&sem, 0) != 0)
        sem = 0;
}

int avctp_idleSignal(void)
{
    if (!waiting)
        return 0;
    waiting = 0;
    StarRec_PAL_SemaSignal(sem);
    return 1;
}

void avctp_idleWait(void)
{
    if (sem == 0)
        return;
    waiting = 1;
    StarRec_PAL_SemaWait(sem);
}
