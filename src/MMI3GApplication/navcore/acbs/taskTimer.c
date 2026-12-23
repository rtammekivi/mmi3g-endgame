/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
typedef struct {
    int m_task;
    char m_isSleeping;
    char m_isWoken;
} STaskTimer;

void resetTaskTimer(STaskTimer *timer) __asm__("FUN_08e85abc");

void resetTaskTimer(STaskTimer *timer)
{
    if (timer) {
        timer->m_isWoken = 0;
        timer->m_isSleeping = 0;
    }
}
