/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
#include "CHBTrace.h"
extern const CHBTraceInfo trace087d3430 __asm__("d_09cfa624");
extern const char enter087d3430[] __asm__("s_096283bc");
extern const char disabled087d3430[] __asm__("s_096283e8");
extern const char invalid087d3430[] __asm__("s_0962843c");
extern const char found087d3430[] __asm__("s_0962848c");
extern const char facade087d3430[] __asm__("s_096284c8");
extern const char name087d3430[] __asm__("s_09628150");
void *lookup087d3430(const CHBString &name) __asm__("FUN_08f5b488");
struct Event { char pad[28]; int m_id; };
struct Store { char pad[8]; long long m_msid; char pad2[36 - 16]; int m_type; };
struct StoreList { int m_count; Store &operator[](int i) __asm__("FUN_0876eeec"); };
struct Lists {
    char pad0[100];
    StoreList m_stores;
    char pad68[0xd0 - 104];
    int m_d0;
    char padd4[0xf8 - 0xd4];
    int m_f8;
    int m_fc;
    void registerNotify(int id, void *l) __asm__("FUN_0918d6a4");
    void unregisterNotify(int id, void *l) __asm__("FUN_0918d6b8");
};
struct Cur { char pad[8]; long long m_msid; };
struct C {
    void processEvent(Event *ev) __asm__("FUN_087d3430");
    char pad0[24];
    char m_listener[16];
    void *m_facade;
    char pad2c[4];
    Lists *m_lists;
    char pad34[0xfc - 52];
    Cur m_cur;
};
void C::processEvent(Event *ev) {
    CHBTrace trace(&trace087d3430);
    trace.info(enter087d3430);
    switch (ev->m_id) {
    case 0xc0000001:
        if (m_lists->m_fc == 2 && m_lists->m_d0 == 0) {
            trace.info(disabled087d3430);
            m_lists->registerNotify(0xc0000000, m_listener);
        }
        break;
    case 0xc0000000:
        if (m_lists->m_f8 == 2) {
            StoreList &stores = m_lists->m_stores;
            for (int i = 0; i < stores.m_count; i++) {
                Store &s = stores[i];
                if (s.m_type == 3) {
                    if (s.m_msid == 0) {
                        trace.info(invalid087d3430, s.m_msid);
                        break;
                    }
                    trace.info(found087d3430, s.m_msid);
                    m_lists->unregisterNotify(0xc0000000, m_listener);
                    m_cur.m_msid = s.m_msid;
                    if (m_facade == 0) {
                        trace.info(facade087d3430);
                        m_facade = lookup087d3430(CHBString(name087d3430));
                    }
                }
            }
        }
        break;
    }
}
