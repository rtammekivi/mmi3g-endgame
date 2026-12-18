/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZN17CInterfaceVersionD1Ev=0x08084da2 */
class ProxyBase {
public:
    void setAttributeState(unsigned int id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned int id, unsigned int id2, unsigned int type, int seq) __asm__("FUN_08093a20");
    char m_pad[108];
};
class StrA {
public:
    StrA &operator=(const StrA &s) __asm__("FUN_080641d0");
    char *p;
};
struct NamedValue {
    StrA name;
    int value;
};
class Notif {
public:
    char m_pad0[32];
    unsigned int m_type;
    unsigned int m_id;
    int m_seq;
    char m_pad44[56 - 44];
    NamedValue m_56;
};
class Proxy09088ef8 : public ProxyBase {
public:
    void handleMessage(const Notif &m) __asm__("FUN_09088ef8");
    NamedValue m_108;
};
void Proxy09088ef8::handleMessage(const Notif &m)
{
    unsigned int id = m.m_id;
    unsigned int type = m.m_type;
    int valid = 0;
    switch (type) {
    case 0x200:
        valid = 1;
    case 0x201:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            if (id == 0x80000000) {
                m_108.name = m.m_56.name;
                m_108.value = m.m_56.value;
            }
        }
        break;
    }
    dispatch(id, id, type, m.m_seq);
}

class Notif2 {
public:
    char m_pad0[32];
    unsigned int m_type;
    unsigned int m_id;
    int m_seq;
    char m_pad44[56 - 44];
    int m_56;
    int m_60;
};
class Proxy0906d9a4 : public ProxyBase {
public:
    void handleMessage(const Notif2 &m) __asm__("FUN_0906d9a4");
    int m_108;
    int m_112;
};
void Proxy0906d9a4::handleMessage(const Notif2 &m)
{
    unsigned int type = m.m_type;
    unsigned int id = m.m_id;
    int valid = 0;
    switch (type) {
    case 0x200:
        valid = 1;
    case 0x201:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0x80000000:
                m_108 = m.m_56;
                break;
            case 0x80000001:
                m_112 = m.m_60;
                break;
            }
        }
        break;
    }
    dispatch(id, id, type, m.m_seq);
}

struct A09082a34 {
    A09082a34 &operator=(const A09082a34 &o) __asm__("FUN_085f9dcc");
    char m[16];
};
struct B09082a34 {
    B09082a34 &operator=(const B09082a34 &o) __asm__("FUN_085f9878");
    char m[4];
};
class N09082a34 {
public:
    char m_pad0[32];
    unsigned int m_type;
    unsigned int m_id;
    int m_seq;
    char m_pad44[56 - 44];
    A09082a34 m_56;
    int m_72;
    const int &f72() const { return m_72; }
    B09082a34 m_76;
};
class P09082a34 : public ProxyBase {
public:
    void handleMessage(const N09082a34 &m) __asm__("FUN_09082a34");
    char m_pad108[4];
    A09082a34 m_112;
    int m_128;
    B09082a34 m_132;
};
void P09082a34::handleMessage(const N09082a34 &m)
{
    unsigned int id = m.m_id;
    unsigned int type = m.m_type;
    int valid = 0;
    switch (type) {
    case 0x200:
        valid = 1;
    case 0x201:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0x80000001:
                m_112 = m.m_56;
                m_128 = m.f72();
                break;
            case 0x80000000:
                m_132 = m.m_76;
                m_128 = m.f72();
                break;
            }
        }
        break;
    }
    dispatch(id, id, type, m.m_seq);
}

struct EventMap {
    char m_pad[28];
    unsigned int *m_ids;
};
extern EventMap eventMap0907094c __asm__("d_09d7e1f8");
struct A0907094c {
    A0907094c &operator=(const A0907094c &o) __asm__("FUN_081668fc");
    char m[180];
};
struct B0907094c {
    B0907094c &operator=(const B0907094c &o) __asm__("FUN_080d6bd4");
    char m[16];
};
struct D0907094c {
    A0907094c a;
    int x;
    const int &getX() const { return x; }
    B0907094c b;
    int y;
};
class N0907094c {
public:
    char m_pad0[32];
    unsigned int m_type;
    unsigned int m_id;
    int m_seq;
    char m_pad44[56 - 44];
    D0907094c d;
};
class P0907094c : public ProxyBase {
public:
    void handleMessage(const N0907094c &m) __asm__("FUN_0907094c");
    char m_pad108[8];
    D0907094c m_116;
};
void P0907094c::handleMessage(const N0907094c &m)
{
    unsigned int id = m.m_id;
    unsigned int type = m.m_type;
    unsigned int id2 = id;
    int valid = 0;
    switch (type) {
    case 0x200:
        valid = 1;
    case 0x201:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0x80000000: {
                const D0907094c &d = m.d;
                m_116.a = d.a;
                m_116.x = d.getX();
                break;
            }
            case 0x80000001: {
                const D0907094c &d = m.d;
                m_116.b = d.b;
                m_116.y = d.y;
                break;
            }
            }
        }
        break;
    case 0x204:
    case 0x205: {
        unsigned int e = eventMap0907094c.m_ids[id];
        if (e < 0xc0000000) {
            setAttributeState(e, 1);
            id2 = e;
        }
        break;
    }
    }
    dispatch(id2, id, type, m.m_seq);
}


class CInterfaceVersion {
public:
    ~CInterfaceVersion();
    CInterfaceVersion &operator=(const CInterfaceVersion &v) __asm__("FUN_0806d09c");
    short major;
    short minor;
    short patch;
};
class StrB {
public:
    StrB &operator=(const StrB &s) __asm__("FUN_08086194");
    char *p;
};
class N090695fc {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const int &f80() const { return m_80; }
    char m_pad0[32];
    unsigned int m_type;
    unsigned int m_id;
    int m_seq;
    char m_pad44[56 - 44];
    int m_56;
    int m_60;
    StrB m_64;
    char m_pad68[80 - 68];
    int m_80;
};
class P090695fc {
public:
    void setAttributeState(unsigned int id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned int id, unsigned int id2, unsigned int type, int seq) __asm__("FUN_08093a20");
    void handleMessage(const N090695fc &m) __asm__("FUN_090695fc");
    void *m_vptr;
    char m_pad4[32];
    CInterfaceVersion m_version;
    char m_pad42[100 - 42];
    int m_100;
    char m_pad104[120 - 104];
    int m_120;
    StrB m_124;
    char m_pad128[140 - 128];
    int m_140;
};

void P090695fc::handleMessage(const N090695fc &m)
{
    unsigned int id = m.m_id;
    unsigned int type = m.m_type;
    int valid = 0;
    switch (type) {
    case 0x202:
        valid = 1;
    case 0x203:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0xfffffffe:
                m_version = m.interfaceVersion();
                break;
            case 0xc0000000:
                m_100 = m.m_56;
                break;
            }
        }
        break;
    case 0x200:
        valid = 1;
    case 0x201:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0x80000000:
                m_120 = m.m_60;
                m_124 = m.m_64;
                break;
            case 0x80000001:
                m_140 = m.f80();
                break;
            }
        }
        break;
    }
    dispatch(id, id, type, m.m_seq);
}

class N09060ad8 {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const int &f68() const { return m_68; }
    char m_pad0[32];
    unsigned int m_type;
    unsigned int m_id;
    int m_seq;
    char m_pad44[56 - 44];
    short m_56;
    short m_58;
    short m_60;
    short m_62;
    short m_64;
    short m_66;
    int m_68;
};
class P09060ad8 {
public:
    void setAttributeState(unsigned int id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned int id, unsigned int id2, unsigned int type, int seq) __asm__("FUN_08093a20");
    void handleMessage(const N09060ad8 &m) __asm__("FUN_09060ad8");
    void *m_vptr;
    char m_pad4[32];
    CInterfaceVersion m_version;
    char m_pad42[100 - 42];
    short m_100;
    short m_102;
    short m_104;
    short m_106;
    short m_108;
    short m_110;
    int m_112;
};

void P09060ad8::handleMessage(const N09060ad8 &m)
{
    unsigned int id = m.m_id;
    unsigned int type = m.m_type;
    int valid = 0;
    switch (type) {
    case 0x202:
        valid = 1;
    case 0x203:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0xfffffffe:
                m_version = m.interfaceVersion();
                break;
            case 0xc0000000:
                m_100 = m.m_56;
                break;
            case 0xc0000001:
                m_102 = m.m_58;
                break;
            case 0xc0000002:
                m_104 = m.m_60;
                break;
            case 0xc0000003:
                m_106 = m.m_62;
                break;
            case 0xc0000004:
                m_108 = m.m_64;
                break;
            case 0xc0000005:
                m_112 = m.f68();
                break;
            }
        }
        break;
    }
    dispatch(id, id, type, m.m_seq);
}

struct EventMap0906f180 {
    char m_pad[28];
    unsigned int *m_ids;
};
extern EventMap0906f180 eventMap0906f180 __asm__("d_09d7e1a8");
struct A0906f180 {
    A0906f180 &operator=(const A0906f180 &o) __asm__("FUN_0906b168");
    char m[196];
};
struct B0906f180 {
    B0906f180 &operator=(const B0906f180 &o) __asm__("FUN_085aeff8");
    char m[4];
};
class N0906f180 {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    char m_pad0[32];
    unsigned int m_type;
    unsigned int m_id;
    int m_seq;
    char m_pad44[56 - 44];
    A0906f180 m_56;
    A0906f180 m_252;
    B0906f180 m_448;
};
class P0906f180 {
public:
    void setAttributeState(unsigned int id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned int id, unsigned int id2, unsigned int type, int seq) __asm__("FUN_08093a20");
    void handleMessage(const N0906f180 &m) __asm__("FUN_0906f180");
    void *m_vptr;
    char m_pad4[32];
    CInterfaceVersion m_version;
    char m_pad42[100 - 42];
    A0906f180 m_100;
    A0906f180 m_296;
    char m_pad492[504 - 492];
    B0906f180 m_504;
};

void P0906f180::handleMessage(const N0906f180 &m)
{
    unsigned int id = m.m_id;
    unsigned int type = m.m_type;
    unsigned int id2 = id;
    int valid = 0;
    switch (type) {
    case 0x202:
        valid = 1;
    case 0x203:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0xfffffffe:
                m_version = m.interfaceVersion();
                break;
            case 0xc0000000:
                m_100 = m.m_56;
                break;
            case 0xc0000001:
                m_296 = m.m_252;
                break;
            }
        }
        break;
    case 0x200:
        valid = 1;
    case 0x201:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            if (id == 0x80000000)
                m_504 = m.m_448;
        }
        break;
    case 0x204:
    case 0x205: {
        unsigned int e = eventMap0906f180.m_ids[id];
        if (e < 0xc0000000) {
            setAttributeState(e, 1);
            id2 = e;
        }
        break;
    }
    }
    dispatch(id2, id, type, m.m_seq);
}

extern EventMap0906f180 eventMap09087bd0 __asm__("d_09d7e520");
struct L09087bd0 {
    L09087bd0 &operator=(const L09087bd0 &o) __asm__("FUN_080b1208");
    char m[16];
};
class N09087bd0 {
public:
    const int &f64() const { return m_64; }
    const char &f84() const { return m_84; }
    const int &f92() const { return m_92; }
    char m_pad0[32];
    unsigned int m_type;
    unsigned int m_id;
    int m_seq;
    char m_pad44[56 - 44];
    int m_56;
    StrA m_60;
    int m_64;
    L09087bd0 m_68;
    char m_84;
    StrA m_88;
    int m_92;
    L09087bd0 m_96;
    L09087bd0 m_112;
};
class P09087bd0 : public ProxyBase {
public:
    void handleMessage(const N09087bd0 &m) __asm__("FUN_09087bd0");
    char m_pad108[136 - 108];
    int m_136;
    StrA m_140;
    int m_144;
    L09087bd0 m_148;
    char m_164;
    StrA m_168;
    int m_172;
    L09087bd0 m_176;
    L09087bd0 m_192;
};
void P09087bd0::handleMessage(const N09087bd0 &m)
{
    unsigned int id = m.m_id;
    unsigned int type = m.m_type;
    unsigned int id2 = id;
    int valid = 0;
    switch (type) {
    case 0x200:
        valid = 1;
    case 0x201:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0x80000000:
                m_136 = m.m_56;
                break;
            case 0x80000001:
                m_136 = m.m_56;
                break;
            case 0x80000002:
                m_136 = m.m_56;
                m_140 = m.m_60;
                m_144 = m.f64();
                break;
            case 0x80000003:
                m_148 = m.m_68;
                m_164 = m.f84();
                break;
            case 0x80000004:
                m_168 = m.m_88;
                break;
            case 0x80000005:
                m_172 = m.f92();
                break;
            case 0x80000006:
                m_176 = m.m_96;
                m_164 = m.f84();
                break;
            case 0x80000007:
                m_192 = m.m_112;
                break;
            }
        }
        break;
    case 0x204:
    case 0x205: {
        unsigned int e = eventMap09087bd0.m_ids[id];
        if (e < 0xc0000000) {
            setAttributeState(e, 1);
            id2 = e;
        }
        break;
    }
    }
    dispatch(id2, id, type, m.m_seq);
}

extern EventMap0906f180 eventMap09082040 __asm__("d_09d7e474");
struct X09082040 { X09082040 &operator=(const X09082040 &o) __asm__("FUN_085f8558"); char m[20]; };
struct Y09082040 { Y09082040 &operator=(const Y09082040 &o) __asm__("FUN_085f862c"); char m[20]; };
struct A09082040 { A09082040 &operator=(const A09082040 &o) __asm__("FUN_085f7238"); char m[36]; };
struct B09082040 { B09082040 &operator=(const B09082040 &o) __asm__("FUN_085f72e4"); char m[60]; };
struct C09082040 { C09082040 &operator=(const C09082040 &o) __asm__("FUN_085f749c"); char m[24]; };
struct E09082040 { E09082040 &operator=(const E09082040 &o) __asm__("FUN_085f7528"); char m[24]; };
struct D09082040 {
    char m_pad[76];
    B09082040 b;
};
class N09082040 {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    char m_pad0[32];
    unsigned int m_type;
    unsigned int m_id;
    int m_seq;
    int m_44;
    char m_pad48[56 - 48];
    const D09082040 &d() const { return *(const D09082040 *)&x; }
    X09082040 x;
    Y09082040 y;
    A09082040 a;
    char m_pad132[0xc0 - 132];
    C09082040 c;
    E09082040 e;
};
class P09082040 {
public:
    void setAttributeState(unsigned int id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned int id, unsigned int id2, unsigned int type, int seq) __asm__("FUN_08093a20");
    void handleMessage(const N09082040 &m) __asm__("FUN_09082040");
    void *m_vptr;
    char m_pad4[32];
    CInterfaceVersion m_version;
    char m_pad42[100 - 42];
    X09082040 m_100;
    Y09082040 m_120;
    char m_pad140[0xa4 - 140];
    A09082040 m_a4;
    B09082040 m_c8;
    C09082040 m_104;
    E09082040 m_11c;
    char m_pad134[0x148 - 0x134];
    int m_148;
};

void P09082040::handleMessage(const N09082040 &m)
{
    unsigned int id = m.m_id;
    unsigned int type = m.m_type;
    unsigned int id2 = id;
    int valid = 0;
    switch (type) {
    case 0x202:
        valid = 1;
    case 0x203:
        setAttributeState(id, valid ? 2 : 1);
        if (!valid)
            m_148 = m.m_44;
        else {
            switch (id) {
            case 0xfffffffe:
                m_version = m.interfaceVersion();
                break;
            case 0xc0000000:
                m_100 = m.x;
                break;
            case 0xc0000001:
                m_120 = m.y;
                break;
            }
        }
        break;
    case 0x200:
        valid = 1;
    case 0x201:
        setAttributeState(id, valid ? 2 : 1);
        if (!valid)
            m_148 = m.m_44;
        else {
            switch (id) {
            case 0x80000000:
                m_a4 = m.a;
                break;
            case 0x80000001:
                m_c8 = m.d().b;
                break;
            case 0x80000002:
                m_104 = m.c;
                break;
            case 0x80000003:
                m_11c = m.e;
                break;
            }
        }
        break;
    case 0x204:
        m_148 = m.m_44;
    case 0x205: {
        unsigned int e = eventMap09082040.m_ids[id];
        if (e < 0xc0000000) {
            setAttributeState(e, 1);
            id2 = e;
        }
        break;
    }
    }
    dispatch(id2, id, type, m.m_seq);
}

extern EventMap0906f180 eventMap090805a0 __asm__("d_09d7e41c");
class N090805a0 {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const int &f64() const { return m_64; }
    const int &f68() const { return m_68; }
    const int &f76() const { return m_76; }
    const int &f84() const { return m_84; }
    char m_pad0[32];
    unsigned int m_type;
    unsigned int m_id;
    int m_seq;
    char m_pad44[56 - 44];
    short m_56;
    char m_pad58[2];
    int m_60;
    int m_64;
    int m_68;
    short m_72;
    short m_74;
    int m_76;
    short m_80;
    char m_pad82[2];
    int m_84;
};
class P090805a0 {
public:
    void setAttributeState(unsigned int id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned int id, unsigned int id2, unsigned int type, int seq) __asm__("FUN_08093a20");
    void handleMessage(const N090805a0 &m) __asm__("FUN_090805a0");
    void *m_vptr;
    char m_pad4[32];
    CInterfaceVersion m_version;
    char m_pad42[100 - 42];
    short m_100;
    char m_pad102[2];
    int m_104;
    int m_108;
    int m_112;
    short m_116;
    short m_118;
    int m_120;
    short m_124;
    char m_pad126[164 - 126];
    int m_164;
};

void P090805a0::handleMessage(const N090805a0 &m)
{
    unsigned int id = m.m_id;
    unsigned int type = m.m_type;
    unsigned int id2 = id;
    int valid = 0;
    switch (type) {
    case 0x202:
        valid = 1;
    case 0x203:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0xfffffffe:
                m_version = m.interfaceVersion();
                break;
            case 0xc0000000:
                m_100 = m.m_56;
                break;
            case 0xc0000001:
                m_104 = m.m_60;
                break;
            case 0xc0000002:
                m_108 = m.f64();
                break;
            case 0xc0000003:
                m_112 = m.f68();
                break;
            case 0xc0000004:
                m_116 = m.m_72;
                break;
            case 0xc0000005:
                m_118 = m.m_74;
                break;
            case 0xc0000006:
                m_120 = m.f76();
                break;
            case 0xc0000007:
                m_124 = m.m_80;
                break;
            }
        }
        break;
    case 0x200:
        valid = 1;
    case 0x201:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            if (id == 0x80000000)
                m_164 = m.f84();
        }
        break;
    case 0x204:
    case 0x205: {
        unsigned int e = eventMap090805a0.m_ids[id];
        if (e < 0xc0000000) {
            setAttributeState(e, 1);
            id2 = e;
        }
        break;
    }
    }
    dispatch(id2, id, type, m.m_seq);
}

extern EventMap0906f180 eventMap0906ba1c __asm__("d_09d7e108");
struct S0906ba1c {
    int a, b;
};
struct D0906ba1c {
    char m_pad[56];
    A0906f180 a;
    S0906ba1c s;
};
class N0906ba1c {
public:
    CInterfaceVersion interfaceVersion() const __asm__("FUN_0806e928");
    const D0906ba1c &d() const { return *(const D0906ba1c *)&m_56; }
    const int &f64() const { return m_64; }
    const int &f68() const { return m_68; }
    const int &f72() const { return m_72; }
    const int &f76() const { return m_76; }
    const int &f84() const { return m_84; }
    const int &f88() const { return m_88; }
    char m_pad0[32];
    unsigned int m_type;
    unsigned int m_id;
    int m_seq;
    char m_pad44[56 - 44];
    int m_56;
    int m_60;
    int m_64;
    int m_68;
    int m_72;
    int m_76;
    StrA m_80;
    int m_84;
    int m_88;
    StrA m_92;
    StrA m_96;
    StrA m_100;
    StrA m_104;
    StrA m_108;
};
class P0906ba1c {
public:
    void setAttributeState(unsigned int id, int state) __asm__("FUN_08093098");
    void dispatch(unsigned int id, unsigned int id2, unsigned int type, int seq) __asm__("FUN_08093a20");
    void handleMessage(const N0906ba1c &m) __asm__("FUN_0906ba1c");
    void *m_vptr;
    char m_pad4[32];
    CInterfaceVersion m_version;
    char m_pad42[100 - 42];
    int m_100;
    int m_104;
    int m_108;
    int m_112;
    int m_116;
    int m_120;
    StrA m_124;
    int m_128;
    char m_pad132[200 - 132];
    int m_200;
    StrA m_204;
    StrA m_208;
    StrA m_212;
    StrA m_216;
    StrA m_220;
    A0906f180 m_224;
    S0906ba1c m_420;
};

void P0906ba1c::handleMessage(const N0906ba1c &m)
{
    unsigned int id = m.m_id;
    unsigned int type = m.m_type;
    unsigned int id2 = id;
    int valid = 0;
    switch (type) {
    case 0x202:
        valid = 1;
    case 0x203:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0xfffffffe:
                m_version = m.interfaceVersion();
                break;
            case 0xc0000000:
                m_100 = m.m_56;
                break;
            case 0xc0000001:
                m_104 = m.m_60;
                break;
            case 0xc0000002:
                m_108 = m.f64();
                break;
            case 0xc0000003:
                m_112 = m.f68();
                break;
            case 0xc0000004:
                m_116 = m.f72();
                break;
            case 0xc0000005:
                m_120 = m.f76();
                break;
            case 0xc0000006:
                m_124 = m.m_80;
                break;
            case 0xc0000007:
                m_128 = m.f84();
                break;
            }
        }
        break;
    case 0x200:
        valid = 1;
    case 0x201:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0x80000000:
                m_200 = m.f88();
                break;
            case 0x80000001:
                m_204 = m.m_92;
                m_208 = m.m_96;
                m_212 = m.m_100;
                m_216 = m.m_104;
                m_220 = m.m_108;
                break;
            case 0x80000002:
                {
                const char *d = (const char *)&m.d();
                m_224 = m.d().a;
                register unsigned int off __asm__("r0") = 0xfc;
                m_420.a = *(const int *)(d + off);
                off += 4;
                m_420.b = *(const int *)(d + off);
                }
                break;
            case 0x80000003:
                {
                const char *d = (const char *)&m.d();
                m_224 = m.d().a;
                register unsigned int off __asm__("r0") = 0xfc;
                m_420.a = *(const int *)(d + off);
                off += 4;
                m_420.b = *(const int *)(d + off);
                }
                break;
            case 0x80000004:
                {
                const char *d = (const char *)&m.d();
                m_224 = m.d().a;
                register unsigned int off __asm__("r0") = 0xfc;
                m_420.a = *(const int *)(d + off);
                off += 4;
                m_420.b = *(const int *)(d + off);
                }
                break;
            }
        }
        break;
    case 0x204:
    case 0x205: {
        unsigned int e = eventMap0906ba1c.m_ids[id];
        if (e < 0xc0000000) {
            setAttributeState(e, 1);
            id2 = e;
        }
        break;
    }
    }
    dispatch(id2, id, type, m.m_seq);
}

extern EventMap eventMap09072230 __asm__("d_09d7e248");
struct A09072230 {
    A09072230 &operator=(const A09072230 &o) __asm__("FUN_080ec240");
    char m[196];
};
struct S09072230 {
    int w, x, y, z;
};
struct D09072230 {
    A09072230 a;
    S09072230 s;
};
class N09072230 {
public:
    char m_pad0[32];
    unsigned int m_type;
    unsigned int m_id;
    int m_seq;
    char m_pad44[56 - 44];
    D09072230 d;
};
class P09072230 : public ProxyBase {
public:
    void handleMessage(const N09072230 &m) __asm__("FUN_09072230");
    char m_pad108[12];
    D09072230 m_120;
};
void P09072230::handleMessage(const N09072230 &m)
{
    unsigned int id = m.m_id;
    unsigned int type = m.m_type;
    unsigned int id2 = id;
    int valid = 0;
    switch (type) {
    case 0x200:
        valid = 1;
    case 0x201:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0x80000000: {
                const D09072230 &d = m.d;
                m_120.a = d.a;
                register unsigned int off __asm__("r0") = 0xc4;
                m_120.s.w = *(const int *)((const char *)&d + off);
                off += 4;
                m_120.s.x = *(const int *)((const char *)&d + off);
                off += 4;
                m_120.s.y = *(const int *)((const char *)&d + off);
                off += 4;
                m_120.s.z = *(const int *)((const char *)&d + off);
                break;
            }
            case 0x80000001:
                m_120.s.y = m.d.s.y;
                break;
            case 0x80000002:
                m_120.s.z = m.d.s.z;
                break;
            }
        }
        break;
    case 0x204:
    case 0x205: {
        unsigned int e = eventMap09072230.m_ids[id];
        if (e < 0xc0000000) {
            setAttributeState(e, 1);
            id2 = e;
        }
        break;
    }
    }
    dispatch(id2, id, type, m.m_seq);
}
