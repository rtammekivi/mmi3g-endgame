/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
class CNdlJobWaiter;

extern CNdlJobWaiter *ndlJobWaiters[] __asm__("d_09bdeb1c");
extern int ndlJobWaiterCount __asm__("d_09bdeb2c");

unsigned int getNdlJobWaiterCount() __asm__("FUN_082362d4");

class CNdlJobWaiter {
public:
    bool registerWaiter() __asm__("FUN_082368ac");
};

bool CNdlJobWaiter::registerWaiter()
{
    bool registered = false;
    if (getNdlJobWaiterCount() <= 3) {
        ndlJobWaiters[ndlJobWaiterCount++] = this;
        registered = true;
    }
    return registered;
}
