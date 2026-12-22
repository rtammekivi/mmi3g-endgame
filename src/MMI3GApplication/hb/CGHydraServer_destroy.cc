/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer */
/* asmtree-syms: _ZN13CGHydraServerD1Ev=0x080afcf4 _ZN13CGHydraServerD0Ev=0x080afaf4 _ZTV13CGHydraServer=0x093db578 _ZN9CHBObjectD2Ev=0x080753b4 _ZN16CHydraServerStubD2Ev=0x08c87c68 _ZN16CHBTimerListenerD2Ev=0x080857fc _ZN8CHBTimerD1Ev=0x08094ab4 _ZN13CHBStringListD1Ev=0x0804d4b0 _ZN14CHydraRequestsD1Ev=0x0805f374 _ZN15CHBSharedMemoryD1Ev=0x08c7b53c _ZN14CHydraDatabaseD1Ev=0x080b7730 _ZdlPv=0x0807e414 */
#pragma interface

struct CGTraceInfo {
    const char *m_file;
    int m_line;
    const char *m_function;
};

class CGTraceScope {
public:
    CGTraceScope(const CGTraceInfo *info) : m_info(info), m_check(~reinterpret_cast<unsigned>(this)) {}

    ~CGTraceScope() { m_check = 0; }

private:
    const CGTraceInfo *m_info;
    unsigned m_check;
};

class CGTraceEntry {
public:
    CGTraceEntry(const CGTraceInfo *info) : m_info(info) {}

    ~CGTraceEntry() {}

    void log(const char *format, ...) __asm__("FUN_080b5b28");

private:
    const CGTraceInfo *m_info;
};

class CGTraceLog {
public:
    virtual ~CGTraceLog();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual int isEnabled(int level);
};

extern CGTraceLog *cgTraceLog __asm__("d_09a318d4");

enum { CGTRACE_WARNING = 2, CGTRACE_START = 16, CGTRACE_CALL = 32, CGTRACE_CHANGE = 64 };

#define CGTRACE(level, info, arguments)                                                                                \
    do {                                                                                                               \
        if (cgTraceLog && cgTraceLog->isEnabled(level)) {                                                              \
            CGTraceEntry entry(info);                                                                                  \
            entry.log arguments;                                                                                       \
        }                                                                                                              \
    } while (0)

class CHBObject {
public:
    virtual ~CHBObject();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual void vf44();

private:
    int m_4[4];
};

class CHydraServerStub {
public:
    virtual ~CHydraServerStub();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5c();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6c();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7c();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();

private:
    int m_4[152];
};

class CHBTimerListener {
public:
    virtual ~CHBTimerListener();
};

class CHBTimer {
public:
    ~CHBTimer();

private:
    int m_0[6];
};

class CHBStringList {
public:
    ~CHBStringList();

private:
    int m_0[4];
};

class CHydraRequests {
public:
    ~CHydraRequests();

private:
    int m_0[4];
};

class CHBSharedMemory {
public:
    ~CHBSharedMemory();
    void detach() __asm__("FUN_08c7b328");
    void unlink() __asm__("FUN_08c7b144");

private:
    int m_0[4];
};

class CHydraDatabase {
public:
    ~CHydraDatabase();

private:
    int m_0;
};

class CHydraController {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void release();
};

class CHydraAllocator {
public:
    virtual ~CHydraAllocator();
    void check() __asm__("FUN_080af0c8");
};

class CHydraHeap {
public:
    virtual ~CHydraHeap();
    void check() __asm__("FUN_080af0dc");
};

extern int hydraReferences __asm__("d_09a318b8");
extern CHydraAllocator *hydraAllocator __asm__("d_09a318b4");
extern CHydraHeap *hydraHeap __asm__("d_09a318b0");
extern const CGTraceInfo traceDestroy __asm__("d_093dc740");
extern const char sDestroyServer[] __asm__("s_093dbd84");

int hydraSetErrorHandler(void *handler) __asm__("FUN_080b7a00");
void hydraCloseLog() __asm__("FUN_080b580c");
void hydraCloseTrace() __asm__("FUN_080b5480");

static inline void releaseHydra()
{
    if (--hydraReferences == 0) {
        hydraAllocator->check();
        delete hydraAllocator;
        hydraAllocator = 0;
        hydraHeap->check();
        delete hydraHeap;
        hydraHeap = 0;
    }
}

class CGHydraServer : public CHBObject, public CHydraServerStub, public CHBTimerListener {
public:
    virtual ~CGHydraServer();

private:
    int m_636[4];
    CHBSharedMemory *m_memory;
    int m_656;
    CHydraDatabase *m_database;
    CHydraController *m_controller;
    CHydraController *m_controllers[14];
    int m_724[28];
    CHydraRequests m_requests;
    CHBStringList m_names;
    CHBTimer m_queueTimer;
    CHBTimer m_resourceTimer;
    int m_916[4];
    CHBTimer m_statusTimer;
};

CGHydraServer::~CGHydraServer()
{
    CGTraceScope scope(&traceDestroy);
    CGTRACE(CGTRACE_START, &traceDestroy, (sDestroyServer));
    releaseHydra();
    m_controller->release();
    m_controller = 0;
    for (int i = 14; i != 0;) {
        --i;
        if (m_controllers[i])
            m_controllers[i]->release();
    }
    if (m_database) {
        delete m_database;
        m_database = 0;
    }
    m_656 = 0;
    if (m_memory) {
        m_memory->detach();
        m_memory->unlink();
        delete m_memory;
        m_memory = 0;
    }
    hydraSetErrorHandler(0);
    hydraCloseLog();
    hydraCloseTrace();
}
