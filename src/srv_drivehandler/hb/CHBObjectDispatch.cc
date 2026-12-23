/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop */
class CHBAttachable;

class CHBAttacher {
public:
    virtual ~CHBAttacher();
    virtual void attach(CHBAttachable *object);
};

typedef int (*CHBAttachFunction)(CHBAttachable *object, CHBAttacher *attacher);

class CHBAttachable {
public:
    void deferObject(int priority) __asm__("FUN_0804e7a8");
    void defer(int priority, void *list, CHBAttachFunction function) __asm__("FUN_0804ecfc");
    void attachToWorker(int priority) __asm__("FUN_0804c0cc");
    void attachToAgent(int priority) __asm__("FUN_0804c628");
};

CHBAttacher *currentWorker() __asm__("FUN_0804aef0");
CHBAttacher *currentAgent() __asm__("FUN_0805c1bc");
int attachWorker(CHBAttachable *object, CHBAttacher *attacher) __asm__("FUN_0804c12c");
int attachAgent(CHBAttachable *object, CHBAttacher *attacher) __asm__("FUN_0804c688");
extern char workerWaiters[] __asm__("d_080804f4");
extern char agentWaiters[] __asm__("d_08080500");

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
