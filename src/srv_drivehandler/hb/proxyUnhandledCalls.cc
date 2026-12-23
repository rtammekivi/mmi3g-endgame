/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms:  */
void hbUnhandledCall() __asm__("FUN_08049dcc");

class CSGDriveHandlerClientBase {
public:
    void onOther() __asm__("FUN_080686e8");
};

void CSGDriveHandlerClientBase::onOther()
{
    hbUnhandledCall();
}

class CSPLoaderControlClientBase {
public:
    void onOther() __asm__("FUN_080737e8");
};

void CSPLoaderControlClientBase::onOther()
{
    hbUnhandledCall();
}

class CSGDriveHandlerProxy {
public:
    void notify(unsigned id, unsigned type, int sequence, const int listener) __asm__("FUN_08068e24");
    void postNotification(unsigned id, unsigned type, int sequence, const int listener) __asm__("FUN_08068ddc");
};

void CSGDriveHandlerProxy::notify(unsigned id, unsigned type, int sequence, const int listener)
{
    postNotification(id, type, sequence, listener);
}

class CSPLoaderControlProxy {
public:
    void notify(unsigned id, unsigned type, int sequence, const int listener) __asm__("FUN_08073e24");
    void postNotification(unsigned id, unsigned type, int sequence, const int listener) __asm__("FUN_08073ddc");
};

void CSPLoaderControlProxy::notify(unsigned id, unsigned type, int sequence, const int listener)
{
    postNotification(id, type, sequence, listener);
}
