/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CPlaylistEntryC1Ev=0x09077a40 _ZN14CPlaylistEntryD1Ev=0x087743ec _ZN18CPIPodAutoplayItemC1ERKS_=0x0878c4f8 */
#include "CHBTrace.h"
#include "CPMediaSubCtrl.h"

extern const CHBTraceInfo traceAutoplayStep __asm__("d_09cf8b74");
extern const char msgAutoplayStepA[] __asm__("s_095f5f6c");
extern const char msgAutoplayStepB[] __asm__("s_095f5f94");

struct CPIPodAutoplayItem {
    CPIPodAutoplayItem(const CPIPodAutoplayItem &item);

    int m_0;
    int m_4;
    int m_8;
    int m_12;
    CPlaylistEntry m_entry;
};

struct CPIPodAutoplayPair {
    int m_a;
    int m_b;
};

struct CPIPodAutoplayFrame {
    CPIPodAutoplayFrame(const CPIPodAutoplayItem &i) : item(i) {}
    CPIPodAutoplayItem item;
    CPIPodAutoplayPair p;
};

struct CPIPodAutoplayMapper {
    int request(void *a, void *b, int c, int d, CPIPodAutoplayPair *p) __asm__("FUN_084543e4");
};

CPIPodAutoplayItem *autoplayLast(void *list) __asm__("FUN_0878c9f0");
void autoplayPop(void *list) __asm__("FUN_0878c520");
void autoplayAppend(void *list, const CPIPodAutoplayItem &item) __asm__("FUN_0878dfe4");
int autoplayIdle(void *self) __asm__("FUN_0878c498");
void autoplayNext(void *self) __asm__("FUN_0878e218");

struct CPIPodAutoplayStep {
    void step() __asm__("FUN_0878e674");

    char m_pad0[4];
    char m_key4[0x184 - 4];
    CPIPodAutoplayMapper *m_mapper;
    char m_pad188[0x194 - 0x188];
    char m_list[0x1cc - 0x194];
    char m_key1cc[4];
};

void CPIPodAutoplayStep::step()
{
    CHBTrace trace(&traceAutoplayStep);
    register int idle __asm__("r12") = autoplayIdle(this);
    if (idle)
        return;
    CPIPodAutoplayFrame fr(*autoplayLast(m_list));
    CPIPodAutoplayItem &item = fr.item;
    CPIPodAutoplayPair &p = fr.p;
    autoplayPop(m_list);
    int pos = item.m_8;
    if (pos >= item.m_4) {
        item.m_8 = idle;
        autoplayAppend(m_list, item);
        if (trace.isEnabled(64))
            trace.debug(msgAutoplayStepA, item.m_entry.m_title.c_str());
        autoplayNext(this);
        return;
    }
    p.m_b = pos + 1;
    int n = 2;
    if (pos + 2 > item.m_4)
        n = item.m_4 - pos;
    item.m_8 = pos + n;
    if (trace.isEnabled(64))
        trace.debug(msgAutoplayStepB, n, pos, item.m_8, item.m_4, item.m_entry.m_title.c_str());
    autoplayAppend(m_list, item);
    p.m_a = idle;
    m_mapper->request(m_key4, m_key1cc, p.m_b, n, &p);
}
