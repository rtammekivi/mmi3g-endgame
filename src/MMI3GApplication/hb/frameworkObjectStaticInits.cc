/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CHBMOSTManagerSlot {
public:
    void construct() __asm__("FUN_08063db8");
    void destroy() __asm__("FUN_080640f0");
};

class CHBMOSTPending {
public:
    void construct() __asm__("FUN_08064338");
    void destroy() __asm__("FUN_080657e8");
};

class CHBProcess {
public:
    void construct() __asm__("FUN_08072630");
    void destroy() {}
};

class CHBChannel {
public:
    void construct() __asm__("FUN_08073cdc");
    void destroy() {}
};

class CHBNullTracePersistence {
public:
    void construct() __asm__("FUN_0807c7c0");
    void destroy() __asm__("FUN_0807c7e4");
};

class CHBSharedBytes {
public:
    void construct() __asm__("FUN_0807d9d4");
    void destroy() __asm__("FUN_0807dda8");
};

class CHBTraceCommand {
public:
    typedef int (*Handler)();
    void construct(Handler handler, const char *name, const char *help) __asm__("FUN_0807c028");
    void destroy() __asm__("FUN_0807c174");
};

extern CHBMOSTManagerSlot mostManager __asm__("d_09a6af60");
extern CHBMOSTPending pendingAddresses __asm__("d_09a6af70");
extern CHBProcess hbInvalidProcess __asm__("d_09a6b37c");
extern CHBChannel hbInvalidChannel __asm__("d_09a6b3b0");
extern CHBTraceCommand nullCommand __asm__("d_09a6b538");
extern CHBNullTracePersistence noPersistence __asm__("d_09a6b554");
extern CHBSharedBytes noBytes __asm__("d_09a6b558");
extern const char dummyName[] __asm__("s_093d5790");
int handleNullCommand() __asm__("FUN_0807bda0");

void staticInitMOSTManager(int initialize, int priority) __asm__("FUN_08064110");
void staticInitMOSTDeviceRegistry(int initialize, int priority) __asm__("FUN_08065808");
void staticInitProcess(int initialize, int priority) __asm__("FUN_080726f4");
void staticInitChannel(int initialize, int priority) __asm__("FUN_08073da4");
void staticInitTraceCallbackManager(int initialize, int priority) __asm__("FUN_0807bf88");
void staticInitTracePersistence(int initialize, int priority) __asm__("FUN_0807c86c");
void staticInitSharedBytes(int initialize, int priority) __asm__("FUN_0807de20");

void staticInitMOSTManager(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        mostManager.construct();
    if (int now = priority == 0xffff && initialize == 0)
        mostManager.destroy();
}

void staticInitMOSTDeviceRegistry(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        pendingAddresses.construct();
    if (int now = priority == 0xffff && initialize == 0)
        pendingAddresses.destroy();
}

void staticInitProcess(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        hbInvalidProcess.construct();
    if (int now = priority == 0xffff && initialize == 0)
        hbInvalidProcess.destroy();
}

void staticInitChannel(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        hbInvalidChannel.construct();
    if (int now = priority == 0xffff && initialize == 0)
        hbInvalidChannel.destroy();
}

void staticInitTraceCallbackManager(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        nullCommand.construct(handleNullCommand, dummyName, dummyName);
    if (int now = priority == 0xffff && initialize == 0)
        nullCommand.destroy();
}

void staticInitTracePersistence(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        noPersistence.construct();
    if (int now = priority == 0xffff && initialize == 0)
        noPersistence.destroy();
}

void staticInitSharedBytes(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        noBytes.construct();
    if (int now = priority == 0xffff && initialize == 0)
        noBytes.destroy();
}
