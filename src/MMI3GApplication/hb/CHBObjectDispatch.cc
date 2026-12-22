/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
class CHBAttachable;

class CHBAttacher {
public:
    virtual ~CHBAttacher();
    virtual void attach(CHBAttachable *object);
};

typedef int (*CHBAttachFunction)(CHBAttachable *object, CHBAttacher *attacher);

class CHBAttachable {
public:
    void deferObject(int priority) __asm__("FUN_0807617c");
    void defer(int priority, void *list, CHBAttachFunction function) __asm__("FUN_080766d0");
    void attachToWorker(int priority) __asm__("FUN_080723d0");
    void attachToAgent(int priority) __asm__("FUN_080739a0");
};

CHBAttacher *currentWorker() __asm__("FUN_08071178");
CHBAttacher *currentAgent() __asm__("FUN_0807286c");
int attachWorker(CHBAttachable *object, CHBAttacher *attacher) __asm__("FUN_08072430");
int attachAgent(CHBAttachable *object, CHBAttacher *attacher) __asm__("FUN_08073a00");
extern char workerWaiters[] __asm__("d_09a6b378");
extern char agentWaiters[] __asm__("d_09a6b3ac");

void CHBAttachable::attachToWorker(int priority)
{
    CHBAttacher *worker = currentWorker();
    if (worker) {
        worker->attach(this);
    } else {
        deferObject(priority);
        defer(priority, workerWaiters, attachWorker);
    }
}

void CHBAttachable::attachToAgent(int priority)
{
    CHBAttacher *agent = currentAgent();
    if (agent) {
        agent->attach(this);
    } else {
        deferObject(priority);
        defer(priority, agentWaiters, attachAgent);
    }
}
