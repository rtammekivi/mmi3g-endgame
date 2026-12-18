/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __movstrSI12_i4=0x0804d180 _ZN10CDmsTxBaseC2Ei=0x0879371c _ZN10CSub40CtorC1Ev=0x08774414 _ZN10CDmsTx456cC1EPvi=0x0879456c _ZTV10CDmsTx456c=0x09625694 _ZN7CObj204nwEj=0x0807e738 _ZN7CObj204C1ERKx=0x087d1d28 _ZN9CBaseA910C2EPv=0x087ad560 _ZN9CSub2A910C2Ev=0x08463170 _ZN8CMem48A9C1EPv=0x08794aec _ZN9CMem594A9C1Ev=0x0918c44c _ZN9CMem5ccA9C1Ev=0x09182524 _ZN9CMem5d8A9C1Ev=0x0879a8f8 _ZN11CCDCPresCtrC1EPvS0_=0x0879a910 _ZTV11CCDCPresCtr=0x095fe3fc */
#pragma interface
#include "CHBTrace.h"
#include "CHBString.h"


struct CDmsTxBase {
    CDmsTxBase(int x);
    virtual ~CDmsTxBase();
    int pad[4];
};
struct CSub40Ctor {
    CSub40Ctor();
    int pad[10];
};
struct CDmsTx456c : CDmsTxBase {
    CDmsTx456c(void *owner, int x);
    void *m_owner;
    long long m_24;
    long long m_32;
    CSub40Ctor m_40;
    CHBString m_80;
    long long m_84;
    int m_92;
};
CDmsTx456c::CDmsTx456c(void *owner, int x)
    : CDmsTxBase(x), m_owner(owner), m_24(0), m_32(0), m_40(), m_80(), m_84(0), m_92(0)
{
}

extern const CHBTraceInfo ti_5d2274 __asm__("d_09ce1ccc");
struct Target2274 { void detach(void *b) __asm__("FUN_08c6f068"); };
struct Holder2274 {
    char *getObj() __asm__("FUN_085d2264");
    void cleanup() __asm__("FUN_085d2274");
    int pad[11];
    Target2274 *m_target;
};
void Holder2274::cleanup()
{
    CHBTrace trace(&ti_5d2274);
    Target2274 *t = m_target;
    if (t) {
        register char *p __asm__("r0") = getObj();
        if (p)
            p += 12;
        else
            p = 0;
        t->detach(p);
        m_target = 0;
    }
}

extern const char s0_a[] __asm__("s_09600398");
extern const char s1_a[] __asm__("s_096003a8");
extern const char s2_a[] __asm__("s_096003bc");
extern const char s3_a[] __asm__("s_096003d0");
extern const char s5_a[] __asm__("s_096003e4");
extern const char s6_a[] __asm__("s_096003fc");
extern const char s7_a[] __asm__("s_09600414");
extern const char s9_a[] __asm__("s_09600430");
extern const char s13_a[] __asm__("s_09600440");
extern const char s14_a[] __asm__("s_0960045c");
extern const char s15_a[] __asm__("s_09600478");
extern const char sdef_a[] __asm__("s_09600494");

const char *captionTypeName(int v) __asm__("FUN_0879e504");
const char *captionTypeName(int v)
{
    switch (v) {
    case 0: return s0_a;
    case 1: return s1_a;
    case 2: return s2_a;
    case 3: return s3_a;
    case 5: return s5_a;
    case 6: return s6_a;
    case 7: return s7_a;
    case 9: return s9_a;
    case 13: return s13_a;
    case 14: return s14_a;
    case 15: return s15_a;
    default: return sdef_a;
    }
}

extern const char e0[] __asm__("s_095ecd20");
extern const char e1[] __asm__("s_095ecd24");
extern const char e2[] __asm__("s_095ecd2c");
extern const char e3[] __asm__("s_095ecd34");
extern const char e4[] __asm__("s_095ecd3c");
extern const char e5[] __asm__("s_095ecd44");
extern const char e6[] __asm__("s_095ecd48");
extern const char e7[] __asm__("s_095ecd50");
extern const char e9[] __asm__("s_095ecd58");
extern const char e10[] __asm__("s_095ecd60");
extern const char e11[] __asm__("s_095ecd68");
extern const char e22[] __asm__("s_095ecd70");
extern const char e16[] __asm__("s_095ecd78");
extern const char e19[] __asm__("s_095ecd80");
extern const char e13[] __asm__("s_095ecd88");
extern const char edef[] __asm__("s_095ecd90");

const char *errnoName(void *self, int v) __asm__("FUN_0877ca90");
const char *errnoName(void *self, int v)
{
    switch (v) {
    case 0: return e0;
    case 1: return e1;
    case 2: return e2;
    case 3: return e3;
    case 4: return e4;
    case 5: return e5;
    case 6: return e6;
    case 7: return e7;
    case 9: return e9;
    case 10: return e10;
    case 11: return e11;
    case 22: return e22;
    case 16: return e16;
    case 19: return e19;
    case 13: return e13;
    default: return edef;
    }
}

void traceInit(void *, const void *) __asm__("FUN_08079758");
void traceInfo(void *, const char *, ...) __asm__("FUN_08079ddc");
void traceFini(void *) __asm__("FUN_0807970c");

struct SList1d8c {
    int lbf(void *key) __asm__("FUN_08771b50");
    void *at(int i) __asm__("FUN_0876fdfc");
    void insertAt(int i, int n, void *key) __asm__("FUN_08771c20");
    int insert(void *key) __asm__("FUN_08771d8c");
    int m_count;
    int m_pad[7];
    int m_32;
    int m_cmp;
};
int cmp1d8c(void *c, void *a, void *b) __asm__("FUN_08771a80");

int SList1d8c::insert(void *key)
{
    int ret = 0;
    int i = lbf(key);
    if (m_32 || i >= m_count || cmp1d8c(&m_cmp, at(i), key)) {
        insertAt(i, 1, key);
        ret = 1;
    }
    return ret;
}

extern const CHBTraceInfo ti_55a4 __asm__("d_09cf7d98");
extern const char msg_55a4[] __asm__("s_095e9074");
struct ActiveMedia {
    void init() __asm__("FUN_0918ec7c");
    void fini() __asm__("FUN_0918ecb6");
    long long m_deviceID;
    int m_mediaID;
};
struct Sub55a4 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void setActiveMedia(const ActiveMedia &m);
};
struct Ctrl55a4 {
    void setActiveMediaCallback(const ActiveMedia &p) __asm__("FUN_087755a4");
    int pad[5];
    Sub55a4 m_sub;
};
void Ctrl55a4::setActiveMediaCallback(const ActiveMedia &p)
{
    struct {
        char trace[4];
        ActiveMedia m;
    } l;
    traceInit(l.trace, &ti_55a4);
    traceInfo(l.trace, msg_55a4, p.m_mediaID, (int)p.m_deviceID);
    ActiveMedia &m = l.m;
    m.init();
    l.m.m_mediaID = p.m_mediaID;
    l.m.m_deviceID = p.m_deviceID;
    Sub55a4 *sub = &m_sub; sub->setActiveMedia(m);
    m.fini();
    traceFini(l.trace);
}

struct Obj7088 {
    int pad[11];
    int m_44;
};
struct Mgr7088 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28();
    virtual Obj7088 *getObj(const long long &id);
};
struct Ctrl7088 {
    int getState() __asm__("FUN_08797088");
    Mgr7088 *m_mgr;
    int m_4[3];
    long long m_id;
    int m_pad[23];
    int m_116;
    int m_120;
};
int Ctrl7088::getState()
{
    if (!m_116 || !m_120)
        return 0;
    Obj7088 *o = m_mgr->getObj(m_id);
    if (m_id == 0)
        return 2;
    switch (o->m_44) {
    case 2: return 2;
    case 3: return 3;
    case 4: return 4;
    default: return 0;
    }
}

extern const CHBTraceInfo ti_d2040 __asm__("d_09cfa4e0");
extern const char msg_d2040[] __asm__("s_09627d60");
struct CBase204 {};
struct CObj204 : CBase204 {
    static void *operator new(unsigned sz) throw();
    CObj204(const long long &id);
    char m_pad[0xa8];
};
struct List204 {
    void append(CBase204 *const &p) __asm__("FUN_0805f580");
    void add(const long long &id) __asm__("FUN_087d2040");
    int m_count;
};
void List204::add(const long long &id)
{
    CHBTrace trace(&ti_d2040);
    CObj204 *o = new CObj204(id);
    if (o) {
        if (trace.isEnabled(64))
            trace.debug(msg_d2040, o, id, m_count);
        append(o);
    }
}

struct Item9ee9c {
    long long m_id;
    unsigned m_8;
};
struct List9ee9c {
    Item9ee9c &at(int i) __asm__("FUN_0876f000");
    int count() const { return m_count; }
    const int &countRef() const { return m_count; }
    int m_count;
};
struct Ctrl9ee9c {
    List9ee9c &list() { return m_list; }
    int isBit3(const long long &key) __asm__("FUN_0879ee9c");
    char m_pad[0x8c];
    List9ee9c m_list;
};
int Ctrl9ee9c::isBit3(const long long &key)
{
    for (int i = 0; i < m_list.count(); i++) {
        if (list().at(i).m_id == key)
            return (list().at(i).m_8 >> 3) & 1;
    }
    return 0;
}

struct List5130 {
    const long long &last() __asm__("FUN_08784ff8");
    int count() const { return m_count; }
    const int &countRef() const { return m_count; }
    int m_count;
};
struct Store5130 {
    List5130 &l88() { return m_88; }
    List5130 &lb0() { return m_b0; }
    char m_0[0x88];
    List5130 m_88;
    char m_8c[0xb0 - 0x8c];
    List5130 m_b0;
    char m_b4[0x20c - 0xb4];
    int m_20c;
    int m_210;
};
struct Ctrl5130 {
    bool isSameLast() __asm__("FUN_08785130");
    int m_0[2];
    Store5130 *m_store;
};
bool Ctrl5130::isSameLast()
{
    if (m_store->m_20c == 2 && m_store->m_210 == 2 && m_store->m_88.countRef() > 0 && m_store->m_b0.countRef() > 0)
        return m_store->l88().last() == m_store->lb0().last();
    return false;
}

extern const char sEmpty88f8[] __asm__("s_095f37e0");
void fallback88f8(const long long &key, CHBString &a) __asm__("FUN_0878bdc0");

struct Elem88f8 {
    CHBString m_str0;
    long long m_id;
    CHBString m_str1;
};
struct List88f8 {
    Elem88f8 &at(int i) __asm__("FUN_087888c0");
    int count() const { return m_count; }
    int m_count;
};
struct Ctrl88f8 {
    bool lookup(const long long &key, CHBString &a, CHBString &b) __asm__("FUN_087888f8");
    char m_pad[0x94];
    List88f8 m_list;
};
bool Ctrl88f8::lookup(const long long &key, CHBString &a, CHBString &b)
{
    for (int i = 0; i < m_list.count(); i++) {
        if (key == m_list.at(i).m_id) {
            a = m_list.at(i).m_str0;
            b = m_list.at(i).m_str1;
            return true;
        }
    }
    fallback88f8(key, a);
    b = sEmpty88f8;
    return false;
}

struct Pair35c8 {
    short m_0;
    short m_2;
};
struct Listener35c8 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void onA1(const char *a, const Pair35c8 *b, void *c);
    virtual void onB1(const char *a, const Pair35c8 *b, void *c);
    virtual void onAStart();
    virtual void onBStart();
    virtual void onAEnd();
    virtual void onBEnd();
};
struct Ctrl35c8 {
    void handleB(const char *a, const Pair35c8 *b, void *c) __asm__("FUN_087835c8");
    void handleA(const char *a, const Pair35c8 *b, void *c) __asm__("FUN_087a1150");
    int m_pad[6];
    Listener35c8 *m_listener;
};
void Ctrl35c8::handleB(const char *a, const Pair35c8 *b, void *c)
{
    if (*a == 0 && b->m_0 == 0 && b->m_2 == 0) {
        if (m_listener)
            m_listener->onBStart();
    }
    if (m_listener) {
        m_listener->onB1(a, b, c);
        if (*a == -1 && b->m_0 == 0 && b->m_2 == 0) {
            if (m_listener)
                m_listener->onBEnd();
        }
    }
    __asm__ volatile("" : : "r"(b));
}
void Ctrl35c8::handleA(const char *a, const Pair35c8 *b, void *c)
{
    if (*a == 0 && b->m_0 == 0 && b->m_2 == 0) {
        if (m_listener)
            m_listener->onAStart();
    }
    if (m_listener) {
        m_listener->onA1(a, b, c);
        if (*a == -1 && b->m_0 == 0 && b->m_2 == 0) {
            if (m_listener)
                m_listener->onAEnd();
        }
    }
    __asm__ volatile("" : : "r"(b));
}

extern const CHBTraceInfo ti_bce8 __asm__("d_09cf9244");
extern const char msg_bce8_1[] __asm__("s_095fed04");
extern const char msg_bce8_2[] __asm__("s_095fed3c");
extern const char msg_bce8_3[] __asm__("s_095feda0");

struct List17c {
    void *at(int i) __asm__("FUN_0878541c");
    int count() const { return m_count; }
    int m_count;
};
struct StoreBce8 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void setPlayMode(int mode);
    char m_pad[0x17c - 4];
    List17c m_list;
};
struct CtrlBce8 {
    void apply(void *item) __asm__("FUN_0879b260");
    void requestSetPlaybackMode(const int &mode) __asm__("FUN_0879bce8");
    int m_0[2];
    StoreBce8 *m_store;
    char m_pad[1468 + 60 - 12];
    int m_mode;
};
void CtrlBce8::requestSetPlaybackMode(const int &mode)
{
    CHBTrace trace(&ti_bce8);
    trace.info(msg_bce8_1, mode, m_mode);
    if (mode >= m_store->m_list.count() || mode < 0) {
        trace.error(msg_bce8_2, mode, m_store->m_list.count());
        return;
    }
    void *item = m_store->m_list.at(mode);
    m_mode = mode;
    apply(item);
    trace.info(msg_bce8_3, m_mode);
    m_store->setPlayMode(m_mode);
}

extern const CHBTraceInfo ti_e740 __asm__("d_09cf9a94");
extern const char sEmpty_e740[] __asm__("s_09608eac");
extern const char sNot_e740[] __asm__("s_09608eb0");
extern const char msg_e740[] __asm__("s_09608eb4");

struct SubE740 {
    const int &state() const { return m_138; }
    char m_0[0x138];
    int m_138;
};
struct CtrlE740 {
    int checkA() __asm__("FUN_087ae64c");
    long long getId() __asm__("FUN_087ae6ac");
    bool canStore(const int &p) __asm__("FUN_087ae740");
    char m_0[52];
    SubE740 *m_sub;
    char m_38[96 - 56];
    int m_96;
    int m_100;
    int m_104;
    int m_108;
    int m_112;
};
bool CtrlE740::canStore(const int &p)
{
    if (m_96 == 2 && p == m_112) {
        if (checkA())
            return true;
        if ((((m_100 != 1) & (m_100 != 3)) != 0) && m_100 != 4) {
            CHBTrace trace(&ti_e740);
            trace.info(msg_e740, m_sub->state() == 2 ? sEmpty_e740 : sNot_e740, getId(), p, m_100);
            return m_sub->state() == 2;
        }
    }
    return false;
}

extern const CHBTraceInfo ti_ec4c __asm__("d_09cf9440");
extern const char msg_ec4c_err[] __asm__("s_096007ec");
extern const char sResumable[] __asm__("s_09600790");
extern const char sNonResumable[] __asm__("s_0960079c");
extern const char msg_ec4c_ok[] __asm__("s_09600844");
struct ProxyEc4c {
    void abortSync(const long long &msid) __asm__("FUN_08465c0c");
};
struct SyncMachine {
    const char *stateName() __asm__("FUN_0879ea54");
    void abortCurrentJob() __asm__("FUN_0879ec4c");
    int m_0[6];
    int m_state;
    int m_28;
    unsigned long long m_msid;
    int m_40[2];
    int m_resumable;
    int m_52[21];
    ProxyEc4c *m_proxy;
};
void SyncMachine::abortCurrentJob()
{
    CHBTrace trace(&ti_ec4c);
    if (m_state != 3) {
        trace.error(msg_ec4c_err, stateName());
        return;
    }
    trace.info(msg_ec4c_ok, m_resumable ? sResumable : sNonResumable, m_msid);
    m_state = 4;
    m_proxy->abortSync(m_msid);
}

extern const char sEmptyA9[] __asm__("s_095fe4c8");

struct CBaseA910 {
    CBaseA910(void *a);
    virtual ~CBaseA910();
    virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
    virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33();
    virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
    virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41();
    virtual void v42(); virtual void v43(); 
    
    int m_pad[7];
};
struct CSub2A910 {
    CSub2A910();
    virtual ~CSub2A910();
    int m_pad[3];
};
struct CMem48A9 {
    CMem48A9(void *b);
    char m_pad[0x594 - 48];
};
struct CMem594A9 {
    CMem594A9();
    char m_pad[0x5cc - 0x594];
};
struct CMem5ccA9 {
    CMem5ccA9();
    char m_pad[0x5d8 - 0x5cc];
};
struct CMem5d8A9 {
    CMem5d8A9();
    long long m_0;
    long long m_8;
    long long m_10;
    int m_18;
    int m_1c;
    int m_20;
    CHBString m_24;
    int m_28;
    int m_2c;
};
struct ModeB748 {
    ModeB748() : m_4(2) {}
    int m_0;
    int m_4;
    int m_8;
    int m_12;
};
struct StoreB748 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void setPlayMode(int mode);
};
struct CCDCPresCtr : CBaseA910, CSub2A910 {
    CCDCPresCtr(void *a, void *b);
    void apply(const ModeB748 &m) __asm__("FUN_0879b260");
    void resetMode() __asm__("FUN_0879b748");
    CMem48A9 m_48;
    CMem594A9 m_594;
    CMem5ccA9 m_5cc;
    CMem5d8A9 m_5d8;
};

CCDCPresCtr::CCDCPresCtr(void *a, void *b)
    : CBaseA910(a), CSub2A910(), m_48(b), m_594(), m_5cc(), m_5d8()
{
    m_5d8.m_0 = 0;
    m_5d8.m_8 = 0;
    m_5d8.m_10 = 0;
    m_5d8.m_18 = 0;
    m_5d8.m_1c = 0;
    m_5d8.m_20 = 0;
    m_5d8.m_24 = sEmptyA9;
    m_5d8.m_28 = 0;
    m_5d8.m_2c = 0;
}

extern const char sEmptyB748[] __asm__("s_095fe4c8");
extern const CHBTraceInfo ti_b748 __asm__("d_09cf91f0");
extern const char msg_b748[] __asm__("s_095feb24");
struct ModeB748R {
    int m_0, m_4, m_8, m_12;
    ModeB748R(int a, int b, int c, int d) { m_4 = b; m_0 = a; m_12 = d; m_8 = c; }
};
struct StoreB748R {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void setPlayMode(int mode);
};
struct CCDCPresCtrRst {
    int m_pad0[2];
    StoreB748R *m_store;
    char m_pad1[0x5d8 - 12];
    long long m_0;
    long long m_8;
    long long m_10;
    int m_18;
    int m_1c;
    int m_20;
    CHBString m_24;
    int m_28;
    int m_2c;
    void apply(const ModeB748R &m) __asm__("FUN_0879b260");
    void resetMode() __asm__("FUN_0879b748");
};
void CCDCPresCtrRst::resetMode() {
    CHBTrace trace(&ti_b748);
    trace.info(msg_b748);
    m_0 = 0; m_8 = 0; m_10 = 0;
    m_18 = 0; m_1c = 0; m_20 = 0;
    m_24 = sEmptyB748;
    m_28 = 0; m_2c = 0;
    apply(ModeB748R(0, 2, 1, 1));
    m_store->setPlayMode(0);
}

struct Elem8644 {
    int a, b, c;
};
struct CList8644 {
    int m_count;
    int m_cap;
    Elem8644 *m_data;
    int check(int a, int b, int c) __asm__("FUN_08084924");
    void removeRange(int first, int last) __asm__("FUN_08778644");
};
void CList8644::removeRange(int first, int last) {
    if (check(first, last, 779)) {
        int i = last + 1;
        int j = first;
        while (i < m_count)
            m_data[j++] = m_data[i++];
        m_count -= (last - first + 1);
    }
}

extern void *g_09a37c78 __asm__("d_09a37c78");
extern void f_085d25b8(void *, int, unsigned int, int) __asm__("FUN_085d25b8");
int f_085d4810(unsigned int x) __asm__("FUN_085d4810");
int f_085d4810(unsigned int x) {
    if (g_09a37c78) {
        if (x > 4)
            x = 0;
        switch (x) {
        case 0: f_085d25b8(g_09a37c78, 1, 0x80000000u, 0); break;
        case 1: f_085d25b8(g_09a37c78, 4, 0x80000000u, 0); break;
        case 2: f_085d25b8(g_09a37c78, 3, 0x80000000u, 0); break;
        case 3: f_085d25b8(g_09a37c78, 1, 0x80000000u, 1); break;
        case 4: f_085d25b8(g_09a37c78, 1, 0x80000000u, 6); break;
        }
    }
    return 0;
}

extern const CHBTraceInfo ti_5b8c __asm__("d_09ce1cd8");
extern const char s_5b8c_0[] __asm__("s_0958e1a4");
extern const char s_5b8c_1[] __asm__("s_0958e1b4");

extern void *f_085d5a80(unsigned char, void *, int) __asm__("FUN_085d5a80");
extern void f_08c6dc20(void *, void *) __asm__("FUN_08c6dc20");

struct Dev5b8c {
    void *g0() __asm__("FUN_0874fdd8");
    void *g1() __asm__("FUN_0874fdea");
    void *g2() __asm__("FUN_0874fe26");
    void *g3() __asm__("FUN_0874fe9e");
    void *g4() __asm__("FUN_0874fe8a");
    void *g5() __asm__("FUN_0874fe3a");
    void *g6() __asm__("FUN_0874fe62");
    void *g7() __asm__("FUN_0874fe76");
    void *g8() __asm__("FUN_0874fe4e");
    void *g9() __asm__("FUN_0874fe12");
    void *g10() __asm__("FUN_0874fdfe");
    void *g11() __asm__("FUN_0874feda");
    void *g12() __asm__("FUN_0874fec6");
    void *g13() __asm__("FUN_0874ff02");
    void *g14() __asm__("FUN_0874feee");
    void *g15() __asm__("FUN_0874ff16");
};

struct C5b8c {
    char pad0[12];
    int m_base;
    char pad1[44 - 16];
    Dev5b8c *m_dev;
    char *getObj() __asm__("FUN_085d2264");
    void connect(const unsigned char *p) __asm__("FUN_085d5b8c");
};

void C5b8c::connect(const unsigned char *p)
{
    CHBTrace trace(&ti_5b8c);
    trace.info(s_5b8c_0);
    if (!m_dev) {
        unsigned char id = *p;
        register char *o __asm__("r0") = getObj();
        if (o)
            o += 12;
        else
            o = 0;
        m_dev = (Dev5b8c *)f_085d5a80(id, o, 0);
        f_08c6dc20(m_dev->g0(), &m_base);
        f_08c6dc20(m_dev->g1(), &m_base);
        f_08c6dc20(m_dev->g2(), &m_base);
        f_08c6dc20(m_dev->g3(), &m_base);
        f_08c6dc20(m_dev->g4(), &m_base);
        f_08c6dc20(m_dev->g5(), &m_base);
        f_08c6dc20(m_dev->g6(), &m_base);
        f_08c6dc20(m_dev->g7(), &m_base);
        f_08c6dc20(m_dev->g8(), &m_base);
        f_08c6dc20(m_dev->g9(), &m_base);
        f_08c6dc20(m_dev->g10(), &m_base);
        f_08c6dc20(m_dev->g11(), &m_base);
        f_08c6dc20(m_dev->g12(), &m_base);
        f_08c6dc20(m_dev->g13(), &m_base);
        f_08c6dc20(m_dev->g14(), &m_base);
        f_08c6dc20(m_dev->g15(), &m_base);
    } else {
        trace.error(s_5b8c_1);
    }
}

extern const CHBTraceInfo ti_fd64 __asm__("d_09cf8d18");
extern const char s_fd64_0[] __asm__("s_095f6eb8");
extern const char s_fd64_1[] __asm__("s_095f6ef4");
extern const char s_fd64_2[] __asm__("s_095f6f5c");
struct ListFD64 { int m_count; int count() const { return m_count; } };
struct StoreFD64 { char pad[0x17c]; ListFD64 m_list; };
struct CDVDFD64 {
    int pad0[2]; StoreFD64 *m_store; char pad1[0x77c - 12]; char pad2[44]; int m_mode;
    void reqSetPlayMode(const int &mode) __asm__("FUN_0878fd64");
};
void CDVDFD64::reqSetPlayMode(const int &mode) {
    CHBTrace trace(&ti_fd64);
    trace.info(s_fd64_0, mode, m_mode);
    if (mode >= m_store->m_list.count() || mode < 0) {
        trace.error(s_fd64_1, mode, m_store->m_list.count());
        return;
    }
    m_mode = mode;
    trace.info(s_fd64_2, m_mode);
}

struct SubB3AC {
    char pad[72];
    SubB3AC &operator=(const SubB3AC &o) __asm__("FUN_08780c34");
};
struct InfoB3AC {
    long long f0;
    long long f8;
    long long f10;
    long long f18;
    long long f20;
    int f28;
    int f2c;
    int f30;
    int f34;
    CHBString s1;
    CHBString s2;
    SubB3AC sub;
};
struct CB3AC {
    int pad0[2];
    InfoB3AC m_info;
    int m_flag;
    void setInfo(const InfoB3AC &info) __asm__("FUN_0878b3ac");
};
void CB3AC::setInfo(const InfoB3AC &info) {
    m_info = info;
    m_flag = 1;
}
