/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int StarRec_PAL_SemaInit(void **s, int n) __asm__("FUN_08047120");
int StarRec_PAL_SemaTryWait(void *s) __asm__("FUN_08048524");
int StarRec_PAL_SemaSignal(void *s) __asm__("FUN_08047e24");
void StarRec_PAL_msleep(int ms) __asm__("FUN_08046b70");

enum { WAIT_POLLS = 100, WAIT_POLL_MS = 20 };

static void *sem;
static volatile int waiting;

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
    int i;

    if (sem == 0)
        return;
    waiting = 1;
    for (i = 0; i < WAIT_POLLS && StarRec_PAL_SemaTryWait(sem) == 1; i++)
        StarRec_PAL_msleep(WAIT_POLL_MS);
    waiting = 0;
}
