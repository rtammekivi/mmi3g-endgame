/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CEntSourceListC1ERKS_=0x0838bda0 _ZN14CEntSourceListD1Ev=0x0838bdfc memcpy=0x08049910 */
#include "CHBTrace.h"

extern const CHBTraceInfo traceSGSource __asm__("d_09cd9614");
extern const char msgSend[] __asm__("s_094e6648");
extern const char msgCluster[] __asm__("s_094e6680");
const char *sourceName(int id) __asm__("FUN_083816d8");
const char *sinkName(int id) __asm__("FUN_08381cb0");

struct CEntSource {
    int m_src;
    int m_sink;
    int m_cluster;
    int m_state;
};

struct CEntSourceList {
    CEntSourceList(const CEntSourceList &other);
    ~CEntSourceList();
    CEntSource &at(int i) __asm__("FUN_0838bf8c");
    void remove(int first, int last) __asm__("FUN_0838bfc4");
    void append(const CEntSource &e) __asm__("FUN_0838c218");

    int m_count;
    int m_capacity;
    CEntSource *m_data;
    CEntSource m_default;
};

class CSGAudioManagement {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void onEntertainmentSources(const CEntSourceList &list);
    void sendCurrentEntertainmentSources(int src, int sink, int state, int cluster) __asm__("FUN_0838c234");
    int m_4[48];
    CEntSourceList m_sources;
};

void CSGAudioManagement::sendCurrentEntertainmentSources(int src, int sink, int state, int cluster)
{
    CHBTrace trace(&traceSGSource);
    CEntSourceList list(m_sources);
    CEntSource e;
    e.m_src = src;
    e.m_sink = sink;
    e.m_state = state;
    e.m_cluster = cluster;
    int i = 0;
    while (i < list.m_count) {
        if (e.m_cluster == list.at(i).m_cluster)
            list.remove(i, i);
        else
            i++;
    }
    list.append(e);
    onEntertainmentSources(list);
    trace.info(msgSend);
    for (i = 0; i < list.m_count;) {
        e = list.at(i++);
        trace.info(msgCluster, e.m_cluster, sourceName(e.m_src), sinkName(e.m_sink), e.m_state);
    }
}
