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

extern const CHBTraceInfo traceAutoplayAns __asm__("d_09cf8ad8");
extern const char msgAutoplayAnsA[] __asm__("s_095f55a0");
extern const char msgAutoplayAnsB[] __asm__("s_095f5604");
extern const char msgAutoplayAnsC[] __asm__("s_095f5648");
extern const char msgAutoplayAnsD[] __asm__("s_095f56a4");
extern const char msgAutoplayAnsE[] __asm__("s_095f5710");
extern const char msgAutoplayAnsF[] __asm__("s_095f5748");
CPIPodAutoplayItem *autoplayAt(void *list, int i) __asm__("FUN_0878c9b8");
void autoplayRequestA(void *self) __asm__("FUN_0878d494");
void autoplayRequestB(void *self) __asm__("FUN_0878d704");

struct CPIPodAutoplayStep {
    void step() __asm__("FUN_0878e674");
    void answer() __asm__("FUN_0878d7a4");

    char m_pad0[4];
    char m_key4[0x124 - 4];
    char m_key124[0x184 - 0x124];
    CPIPodAutoplayMapper *m_mapper;
    char m_pad188[4];
    char *m_info;
    char m_pad190[4];
    char m_list[0x1cc - 0x194];
    int m_1cc;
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
    m_mapper->request(m_key4, &m_1cc, p.m_b, n, &p);
}

void CPIPodAutoplayStep::answer()
{
    CHBTrace trace(&traceAutoplayAns);
    if (autoplayIdle(this))
        return;
    register int k88 __asm__("r0") = 0x88;
    __asm__("" : "+r"(k88));
    if (*(int *)((char *)m_mapper + k88) == 0) {
        char *list = m_list;
        register int size __asm__("r6") = *(int *)list;
        if (size <= 1) {
            trace.error(msgAutoplayAnsA);
            autoplayRequestB(this);
            return;
        }
        int k84 = 0x84;
        autoplayAt(list, size - 2)->m_4 = *(int *)((char *)m_mapper + k84);
        if (trace.isEnabled(64)) {
            char *mp = (char *)m_mapper;
            char *in = m_info;
            trace.debug(msgAutoplayAnsB, *(int *)(mp + k84), *(int *)(in + 52));
        }
        char *mp2 = (char *)m_mapper;
        int v = *(int *)(mp2 + k84);
        if (v == 0 || v != *(int *)(m_info + 52)) {
            trace.info(msgAutoplayAnsC);
            autoplayRequestA(this);
        } else if (autoplayLast(list)->m_12 >= *(int *)((char *)m_mapper + k84)) {
            if (trace.isEnabled(64))
                trace.debug(msgAutoplayAnsD, autoplayLast(list)->m_12);
            autoplayRequestA(this);
        } else {
            trace.info(msgAutoplayAnsE);
            m_mapper->request(m_key124, &m_1cc, autoplayLast(list)->m_12 + 1, 1, (CPIPodAutoplayPair *)0x95f50f0);
        }
    } else {
        trace.error(msgAutoplayAnsF);
        autoplayRequestB(this);
    }
}
