/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
struct SAddressbookTimerOwner {
    char pad[0x570];
    char timer[4];
};

void startTimer(void *timer) __asm__("FUN_08883070");
void restart(SAddressbookTimerOwner *self, const int &v) __asm__("FUN_0887b710");

void restart(SAddressbookTimerOwner *self, const int &v)
{
    int k = 0;
    restart(self, k);
    startTimer(self->timer);
}
