/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZTV16CHBEventReceiver=0x08076998 _ZN16CHBEventReceiverD0Ev=0x0804de7c _ZN16CHBEventReceiverD1Ev=0x0804de24 _ZN16CHBEventReceiverD2Ev=0x0804ddcc _ZdlPv=0x08054dcc */
class CHBEventReceiver;

class CHBEventRegistry {
public:
    static CHBEventRegistry *current() __asm__("FUN_0804f088");
    void removeListener(CHBEventReceiver *receiver) __asm__("FUN_0804f1cc");
    void removeTarget(CHBEventReceiver *receiver) __asm__("FUN_0804f20c");
};

class CHBEventReceiver {
public:
    virtual void onEvent();
    virtual ~CHBEventReceiver();

private:
    int m_listening;
    int m_8;
    int m_registered;
};

CHBEventReceiver::~CHBEventReceiver()
{
    if (m_registered) {
        CHBEventRegistry *registry = CHBEventRegistry::current();
        if (registry)
            registry->removeTarget(this);
    }
    if (m_listening) {
        CHBEventRegistry *registry = CHBEventRegistry::current();
        if (registry)
            registry->removeListener(this);
    }
}
