/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct SNavTrace;

extern SNavTrace limTrace __asm__("d_09d46a54");
extern const char s_0991bb48[];
extern const char s_0991bb68[];
extern const char s_0991bb8c[];

const char *limVersion() __asm__("FUN_08efbf0c");
const char *limDate() __asm__("FUN_08efbf20");
void navTrace(SNavTrace *trace, int level, const char *format, ...) __asm__("FUN_08f060a4");
int limRequestQueue() __asm__("FUN_081fc0e4");
int limResultQueue() __asm__("FUN_081fc0f8");
int limReader(int index) __asm__("FUN_08f068dc");
int limWriter(int index) __asm__("FUN_08f068f0");
void limCommand() __asm__("FUN_08efb9ac");
void registerNavCommand(const char *name, void (*command)()) __asm__("FUN_08e85280");

class CRingBuffer {
public:
    void init(void *storage, unsigned size, int flags, int reader, int writer) __asm__("FUN_081fb630");

private:
    char m_ring[60];
};

class CLim {
public:
    void init() __asm__("FUN_08efb8a0");

private:
    void reset() __asm__("FUN_08efb584");

    char m_0[0x93f4];
    int m_requestQueue;
    int m_resultQueue;
    int m_reader;
    int m_writer;
    CRingBuffer m_resultRing;
    char m_resultStorage[0xa000];
    CRingBuffer m_requestRing;
    char m_requestStorage[1024];
};

void CLim::init()
{
    navTrace(&limTrace, 1, s_0991bb48, limVersion(), limDate());
    m_requestQueue = limRequestQueue();
    m_resultQueue = limResultQueue();
    m_resultRing.init(m_resultStorage, sizeof m_resultStorage, 0, 0, 0);
    m_requestRing.init(m_requestStorage, sizeof m_requestStorage, 0, 0, 0);
    navTrace(&limTrace, 1, s_0991bb68, m_resultStorage);
    m_reader = limReader(0);
    m_writer = limWriter(0);
    reset();
    registerNavCommand(s_0991bb8c, limCommand);
}
