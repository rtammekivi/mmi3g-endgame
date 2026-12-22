/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -Isrc/MMI3GApplication/hb */
class CHBEvent;
class CHBEventTarget;

class CHBEventTargets {
public:
    void dispatch(CHBEvent *event, int key, void (*handler)(CHBEvent *, CHBEventTarget *), CHBEventTarget *target) __asm__("FUN_080775d8");

private:
    int m_0[11];
};

class CHBDispatcher {
public:
    int m_0[16];
    CHBEventTargets m_targets;
};

class CHBEvent {
public:
    void dispatch(CHBDispatcher *dispatcher, int key, void (*handler)(CHBEvent *, CHBEventTarget *)) __asm__("FUN_080766d0");

private:
    int m_0;
    CHBEventTarget *m_target;
};

void CHBEvent::dispatch(CHBDispatcher *dispatcher, int key, void (*handler)(CHBEvent *, CHBEventTarget *))
{
    CHBEventTarget *target = m_target;
    dispatcher->m_targets.dispatch(this, key, handler, target);
}
