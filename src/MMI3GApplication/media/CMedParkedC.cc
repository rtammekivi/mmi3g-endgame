/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN7Obj7760C1Ev=0x091825b2 _ZN7Obj7760D1Ev=0x091825ec _ZN5ObjB1C1EPv=0x08f6f90c _ZN5ObjB1D1Ev=0x08f6f8d8 _ZN9CBaseA9D0C2Ev=0x0876c280 _ZN10CBaseA9D16C2Ev=0x0919d900 _ZN9CCinhA9daC1EPv=0x087a9da4 _ZTV9CCinhA9da=0x09605920 */
#pragma interface
#include "CHBTrace.h"
#include "CHBString.h"


int mapCe0c(const long long &v) __asm__("FUN_0879ce0c");
int mapCe0c(const long long &v)
{
    switch (v) {
    case 1: return 1;
    case 2: return 2;
    case 3: return 2;
    case 4: return 3;
    default: return 0;
    }
}

extern const CHBTraceInfo ti_d4c8 __asm__("d_09cf937c");
struct Sub100_d4c8 { int v; inline int get() const { return v; } };
struct Sub38_d4c8 { char pad0[100]; Sub100_d4c8 m_64; char pad1[156 - 104]; int m_9c; };
struct Sub54_d4c8 { void trigger() __asm__("FUN_08094a38"); };
struct CD4C8 {
    char pad0[56]; Sub38_d4c8 *m_38; int m_3c; int m_40; char pad1[84 - 68]; Sub54_d4c8 m_54;
    int fn(int flag) __asm__("FUN_0879d4c8");
};
int CD4C8::fn(int flag)
{
    CHBTrace trace(&ti_d4c8);
    int r = flag;
    if (m_38->m_9c != 2 || m_38->m_64.get() != 2)
        r = 0;
    if (r || m_40 >= 0)
        m_54.trigger();
    return r;
}

extern const CHBTraceInfo ti_427c __asm__("d_09cf7d74");
extern const char s_427c[] __asm__("s_095e8920");
struct Base14_427c {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16();
    virtual void onStatus(void *p);
};
struct Sub190c {
    int pad;
    int getStatus() __asm__("FUN_087a0dc4");
    void setFlag(const int &v) __asm__("FUN_087a0d98");
};
struct C427c {
    char pad0[20];
    Base14_427c m_14;
    char pad1[0x190c - 24];
    Sub190c m_190c;
    char pad2[0x1a64 - 0x1910];
    long long m_1a64;
    char pad3[0x1a80 - 0x1a6c];
    int m_1a80;
    void fn() __asm__("FUN_0877427c");
};
void C427c::fn() {
    CHBTrace trace(&ti_427c);
    int st = m_190c.getStatus();
    trace.info(s_427c, st);
    if (st == 7) {
        m_1a64 = 0;
        m_1a80 = st;
        ((Base14_427c *)&m_14)->onStatus(&m_1a64);
    }
    int z = 0;
    m_190c.setFlag(z);
}

extern const CHBTraceInfo ti_5e58 __asm__("d_09cf9da4");
extern const char s_5e58[] __asm__("s_0960d77c");
struct Mgr5e58 {
    int enter(const void *, const int &, const CHBString &, int) __asm__("FUN_08454304");
};
struct Skip5e58 {
    char pad0[68]; int m_44;
    char pad1[136 - 72]; Mgr5e58 *m_88;
    char pad2[148 - 140]; int m_94; int m_98; int m_9c;
    char pad3[212 - 160]; int m_d4;
    void getName(CHBString &out) __asm__("FUN_087b5de4");
    void enterFolder() __asm__("FUN_087b5e58");
};
void Skip5e58::enterFolder() {
    CHBTrace trace(&ti_5e58);
    CHBString name;
    getName(name);
    m_94 = 1;
    trace.info(s_5e58, m_d4, name.c_str());
    m_88->enter(&m_44, m_9c, name, 1);
}

struct Item66f4 {
    long long m_id;
    int m_8;
    int m_c;
};
struct List66f4 {
    int m_count;
    inline int count() const { return m_count; }
    Item66f4 &at(int i) __asm__("FUN_087a6390");
};
struct C66f4 {
    char pad0[108];
    List66f4 m_list;
    int getFlags(const long long &key) __asm__("FUN_087a66f4");
};
int C66f4::getFlags(const long long &key)
{
    int res = 0;
    int n = m_list.count();
    for (int i = 0; i < n; i++) {
        if (key == m_list.at(i).m_id) {
            if (m_list.at(i).m_c == 1) {
                res = 32;
                break;
            }
            if (m_list.at(i).m_c == 2) {
                res = 64;
                break;
            }
            break;
        }
    }
    return res;
}

struct OutB4C0 { int m_0, m_4, m_8; };
struct CB4C0 { bool convert(int a, int b, OutB4C0 &out) __asm__("FUN_0879b4c0"); };
bool CB4C0::convert(int a, int b, OutB4C0 &out)
{
    bool ok = true;
    switch (a) {
    case 0: out.m_4 = 2; break;
    case 1: out.m_4 = 3; break;
    case 2: out.m_4 = 1; break;
    case 100: out.m_4 = 4; break;
    case 101: ok = false; break;
    default: ok = false; break;
    }
    switch (b) {
    case 0: out.m_8 = 1; break;
    case 1: out.m_8 = 2; break;
    case 100: out.m_8 = 2; out.m_4 = 4; break;
    case 101: ok = false; break;
    case 102: ok = false; break;
    case 103: ok = false; break;
    default: ok = false; break;
    }
    return ok;
}

struct Sub4f0 {
    void add(const long long &id, void *cb, void *list, int flag) __asm__("FUN_087b67e4");
};
struct Store4bc8 {
    char pad0[132];
    unsigned int m_84;
    int m_88;
    char pad1[176 - 140];
    int m_b0;
};
struct C4bc8 {
    int pad0[2];
    Store4bc8 *m_store;
    char pad1[48 - 12];
    int m_30;
    char pad2[0x4f0 - 52];
    Sub4f0 m_4f0;
    inline Store4bc8 *store() { return m_store; }
    void fn(int flag) __asm__("FUN_08784bc8");
};
void C4bc8::fn(int flag)
{
    m_4f0.add(store()->m_84, &m_30, &store()->m_88, flag);
    m_4f0.add(store()->m_84, &m_30, &store()->m_b0, flag);
}

extern const CHBTraceInfo ti_7760 __asm__("d_09cf7e34");
extern const char s_7760_ok[] __asm__("s_095e9778");
extern const char s_7760_err[] __asm__("s_095e978c");
struct Obj7760 {
    Obj7760();
    ~Obj7760();
    long long m_id;
};
struct Item7760 {
    long long m_id;
    int m_8;
};
struct List7760 {
    int m_count;
    inline int count() const { return m_count; }
    Item7760 &at(int i) __asm__("FUN_08777728");
};
struct C7760 {
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void select(const Obj7760 &o, const int &v);
    char pad0[0xa4 - 4];
    List7760 m_list;
    void selectIdx(int idx) __asm__("FUN_08777760");
};
void C7760::selectIdx(int idx)
{
    CHBTrace trace(&ti_7760);
    int sz = m_list.count();
    if (sz > idx) {
        if (idx >= 0) {
            Obj7760 o;
            o.m_id = m_list.at(idx).m_id;
            int v = m_list.at(idx).m_8;
            trace.info(s_7760_ok, idx);
            select(o, v);
            goto done;
        }
    }
    trace.warning(s_7760_err, idx, sz);
done:;
}

struct C9a68 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26();
    virtual void v27(void *);
    virtual void v28(const long long &);
    virtual void v29();
    virtual void v30(const long long &);
    virtual void v31();
    void call3(void *) __asm__("FUN_087b997c");
    void dispatch() __asm__("FUN_087b9a68");
    char pad0[0x418 - 4];
    unsigned int m_418;
    char pad1[0x570 - 0x41c];
    int m_state;
    char pad2[0x58c - 0x574];
    unsigned long long m_58c;
    char pad3[0x5ac - 0x594];
    int m_5ac;
};
void C9a68::dispatch()
{
    switch (m_state) {
    case 0: v28(m_58c); break;
    case 3: call3(&m_5ac); break;
    case 1: v30(m_418); break;
    case 2: v31(); break;
    case 5: v27(&m_5ac); break;
    case 4: break;
    }
}

extern void hbLock(void *) __asm__("FUN_0806b8b0");
extern void hbUnlock(void *) __asm__("FUN_0806b908");
struct LockGuard {
    void *m_mtx;
    LockGuard(void *m) : m_mtx(m) { hbLock(m); }
    ~LockGuard() { hbUnlock(m_mtx); }
};
extern const CHBTraceInfo ti_90d0 __asm__("d_09cd990c");
extern const char s_90d0_0[] __asm__("s_094eb8dc");
extern const char s_90d0_1[] __asm__("s_094eb8f8");
extern const CHBTraceInfo ti_95a8 __asm__("d_09cd9900");
extern const char s_95a8_1[] __asm__("s_094ebabc");
extern const char s_9c80_0[] __asm__("s_094ebd28");
extern const char s_9c80_1[] __asm__("s_094ebd40");
extern const char s_9c80_2[] __asm__("s_094ebd64");

struct SubMsg90 {
    int m_0;
    int m_id;
    CHBString text90() const __asm__("FUN_083a8c94");
    CHBString text95() const __asm__("FUN_083a8cdc");
    CHBString text9c() const __asm__("FUN_083a8b2c");
};
struct Msg90 {
    char pad[20];
    SubMsg90 m_sub;
    inline const SubMsg90 &payload() const { return m_sub; }
};
struct Win90 {
    void setLoc(const CHBString &) __asm__("FUN_083aad24");
    void setUrl(const CHBString &) __asm__("FUN_083aa7e4");
    void alert(const CHBString &) __asm__("FUN_083aaa5c");
};
struct CBrowser90 {
    char pad0[16];
    int m_mtx;
    Win90 *findWin(int id) __asm__("FUN_083a8d6c");
    void onSetLoc(const Msg90 *msg) __asm__("FUN_083a90d0");
    void onSetUrl(const Msg90 *msg) __asm__("FUN_083a95a8");
    void onAlert(const Msg90 *msg) __asm__("FUN_083a9c80");
};
void CBrowser90::onSetLoc(const Msg90 *msg)
{
    LockGuard lock(&m_mtx);
    const SubMsg90 &sub = msg->payload();
    CHBTrace trace(&ti_90d0);
    trace.info(s_90d0_0);
    int id = sub.m_id;
    Win90 *w = findWin(id);
    if (w)
        w->setLoc(sub.text90());
    else
        trace.warning(s_90d0_1, id);
}
void CBrowser90::onSetUrl(const Msg90 *msg)
{
    LockGuard lock(&m_mtx);
    const SubMsg90 &sub = msg->payload();
    CHBTrace trace(&ti_95a8);
    int id = sub.m_id;
    Win90 *w = findWin(id);
    if (w)
        w->setUrl(sub.text95());
    else
        trace.warning(s_95a8_1, id);
}
void CBrowser90::onAlert(const Msg90 *msg)
{
    LockGuard lock(&m_mtx);
    const SubMsg90 &sub = msg->payload();
    CHBTrace trace(&ti_90d0);
    trace.info(s_9c80_0);
    int id = sub.m_id;
    if (id) {
        Win90 *w = findWin(id);
        if (w)
            w->alert(sub.text9c());
        else
            trace.warning(s_9c80_1);
    } else {
        trace.warning(s_9c80_2);
    }
}

extern const CHBTraceInfo ti_1d70 __asm__("d_09cf9bcc");
extern const char s_1d70_drv[] __asm__("s_0960bfe8");
extern const char s_1d70_ldr[] __asm__("s_0960bffc");

struct ObjB1 {
    ObjB1(void *p);
    ~ObjB1();
    int m_pad[3];
};
struct Ev1D70 {
    char pad[28];
    unsigned int m_id;
};
struct Ctx1D70 {
    char pad0[0xac];
    int m_ac;
    char pad1[0xb8 - 0xb0];
    int m_b8;
    char pad2[0xd8 - 0xbc];
    int m_d8;
    int m_dc;
};
struct C1D70 {
    void handleLoader(void *p) __asm__("FUN_087b1930");
    void handleDrive(Ctx1D70 *c, const ObjB1 &o) __asm__("FUN_087b1a18");
    void onEvent(const Ev1D70 *ev, Ctx1D70 *ctx) __asm__("FUN_087b1d70");
};
void C1D70::onEvent(const Ev1D70 *ev, Ctx1D70 *ctx)
{
    CHBTrace trace(&ti_1d70);
    switch (ev->m_id) {
    case 0xc0000001u: {
        void *p = &ctx->m_ac;
        if (ctx->m_dc == 2) {
            ObjB1 o(p);
            handleDrive(ctx, o);
        } else {
            trace.warning(s_1d70_drv);
        }
        break;
    }
    case 0xc0000000u: {
        void *p = &ctx->m_b8;
        if (ctx->m_d8 == 2)
            handleLoader(p);
        else
            trace.warning(s_1d70_ldr);
        break;
    }
    }
}

extern const char s_a9_0[] __asm__("s_0960594c");
extern const char s_a9_1[] __asm__("s_0960595c");
extern const CHBTraceInfo ti_a9 __asm__("d_09cf9888");
extern const char s_a9_file[] __asm__("s_0960596c");
extern const char s_a9_e1[] __asm__("s_09605988");
extern const char s_a9_e2[] __asm__("s_096059b8");

struct ProxyOnOff { void reg(unsigned int id, void *cb) __asm__("FUN_0876b728"); };
struct ProxyPm { void reg(unsigned int id, void *cb) __asm__("FUN_0919d344"); };
extern ProxyOnOff *mkOnOff(const char *s) __asm__("FUN_0876b654");
extern ProxyPm *mkPm(const char *s) __asm__("FUN_0919d270");
extern void hbAssertA9(int line, const char *file, const char *msg) __asm__("FUN_0807eea8");

struct CBaseA9D0 {
    CBaseA9D0();
    virtual ~CBaseA9D0();
    virtual void v2();
    virtual void v3();
    int pad[3];
};
struct CBaseA9D16 {
    CBaseA9D16();
    virtual ~CBaseA9D16();
    int pad[3];
};
struct CCinhA9da : CBaseA9D0, CBaseA9D16 {
    CCinhA9da(void *a);
    void *m_20;
    ProxyOnOff *m_24;
    ProxyPm *m_28;
    int m_2c;
    int m_30;
};
CCinhA9da::CCinhA9da(void *a)
    : CBaseA9D0(), CBaseA9D16(), m_20(a), m_24(mkOnOff(s_a9_0)), m_28(mkPm(s_a9_1)), m_2c(1), m_30(1)
{
    CHBTrace trace(&ti_a9);
    if (!m_24)
        hbAssertA9(39, s_a9_file, s_a9_e1);
    m_24->reg(0xc0000002u, (CBaseA9D0 *)this);
    m_24->reg(0xc0000005u, (CBaseA9D0 *)this);
    if (!m_28)
        hbAssertA9(43, s_a9_file, s_a9_e2);
    m_28->reg(0xc0000000u, (CBaseA9D16 *)this);
}

extern const CHBTraceInfo ti_39d8 __asm__("d_09ce1a38");
extern const char s_39d8_0[] __asm__("s_0958d1e8");
extern const char s_39d8_1[] __asm__("s_0958d228");
struct Prop39d8 {
    char pad[0x1a8];
    unsigned char getVal() __asm__("FUN_0809d03c");
};
struct Dev39d8 {
    char *getProp() __asm__("FUN_0874fe26");
};
extern int getByte39d8(void *p) __asm__("FUN_0809d03c");
struct C39d8 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9();
    virtual void v10();
    virtual void v11(); virtual void v12();
    virtual void v13();
    char pad0[44 - 4];
    Dev39d8 *m_dev;
    char pad1[88 - 48];
    unsigned char m_disk;
    char pad2[112 - 89];
    int m_state;
    void onActiveDisk() __asm__("FUN_085d39d8");
};
void C39d8::onActiveDisk()
{
    CHBTrace trace(&ti_39d8);
    if (m_dev) {
        if ((unsigned char)getByte39d8(m_dev->getProp() + 0x1a8) != 0) {
            m_disk = getByte39d8(m_dev->getProp() + 0x1a8);
            if (m_state == 5)
                v10();
            else
                v13();
        } else {
            trace.info(s_39d8_0);
        }
    }
    trace.info(s_39d8_1, m_disk);
}

extern const CHBTraceInfo ti_54f4 __asm__("d_09ce1f18");
extern const char s_54f4_0[] __asm__("s_09594bf8");
extern const char s_54f4_1[] __asm__("s_09594c14");
extern const char s_54f4_2[] __asm__("s_09594c44");
extern const char s_54f4_3[] __asm__("s_09594c74");
extern int killProc54f4(int pid, int sig) __asm__("FUN_0804a80c");
struct Sub54f4 {
    void retry() __asm__("FUN_085f3760");
    void start() __asm__("FUN_085f3678");
};
struct C54f4 {
    int findPid() __asm__("FUN_085e5344");
    void startTest() __asm__("FUN_085e54f4");
    char pad0[0xe0];
    unsigned short m_tries;
    unsigned short m_pad;
    Sub54f4 *m_sub;
};
void C54f4::startTest()
{
    CHBTrace trace(&ti_54f4);
    trace.info(s_54f4_0);
    int pid = findPid();
    if (pid > 0) {
        if (++m_tries <= 3) {
            trace.info(s_54f4_1, m_tries);
            killProc54f4(pid, 9);
            m_sub->retry();
        } else {
            trace.info(s_54f4_2);
        }
    } else {
        trace.info(s_54f4_3);
        m_tries = 0;
        m_sub->start();
    }
}

extern const CHBTraceInfo ti_56fc __asm__("d_09ce1b7c");
extern const char s_56fc_ok[] __asm__("s_0958e0dc");
extern const char s_56fc_err[] __asm__("s_0958e124");
extern char *myStrncpy(char *, const char *, unsigned int) __asm__("FUN_0804b1ac");

struct SlotItem56 {
    int m_0, m_4, m_8;
    CHBString m_str;
};
struct SlotList56 {
    unsigned int m_count;
    SlotItem56 &at(unsigned int i) __asm__("FUN_085d4a44");
};
struct SlotInfo56 {
    unsigned int slot;
    unsigned int len;
    char name[604];
};
struct Reply56 {
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void v3(); virtual void v4(); virtual void v5();
    virtual void reply(const SlotInfo56 &info, int err);
};
struct C56fc {
    int pad0[2];
    Reply56 *m_reply;
    char pad1[56 - 12];
    SlotList56 m_list;
    void handleGetSlotInfo(const unsigned int *slot) __asm__("FUN_085d56fc");
};
void C56fc::handleGetSlotInfo(const unsigned int *slot)
{
    CHBTrace trace(&ti_56fc);
    SlotInfo56 info;
    info.slot = *slot;
    SlotList56 &list = m_list; if (info.slot < list.m_count) {
        SlotItem56 &item = list.at(info.slot);
        myStrncpy(info.name, item.m_str.c_str(), 601);
        info.len = ((unsigned)(item.m_str.size() + 1) < 600) ? (item.m_str.size() + 1) : 600;
        trace.info(s_56fc_ok, info.slot, info.name);
        m_reply->reply(info, 0);
    } else {
        trace.error(s_56fc_err);
        m_reply->reply(info, 89);
    }
}

struct Base525c {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void notify(const int &v);
};
struct C525c : Base525c {
    char pad0[0xcc - 4];
    int m_cc;
    unsigned short m_ticks;
    unsigned short m_pad;
    int m_d4;
    int m_d8;
    int m_dc;
    void tick() __asm__("FUN_085e525c");
};
void C525c::tick()
{
    m_ticks++;
    if (m_cc == 1) {
        m_cc = 0;
        notify(0);
        m_d4 = 1;
        m_ticks = 0;
        m_d8++;
    } else if (m_d4 != 0) {
        if (m_ticks > 14) {
            m_d4 = 0;
            notify(1);
            m_ticks = 0;
            m_dc++;
        }
    } else if (m_ticks > 9) {
        m_ticks = 0;
        m_dc++;
        notify(1);
    }
}
