/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-gcse -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN4ListD1Ev=0x0805f374 _ZN4BaseD2Ev=0x08c603d4 _ZdlPv=0x0807e414 _ZN1CD0Ev=0x0837544c _ZN1CD1Ev=0x08375570 _ZTV1C=0x0949890c */
#pragma interface

struct Elem {
    virtual ~Elem();
};
struct List {
    char pad[16];
    ~List();
    Elem **at(int i) __asm__("FUN_0805f3e4");
    void remove(int a, int b) __asm__("FUN_080772e0");
};
struct Mgr {
    void unreg(void *) __asm__("FUN_08c59a58");
};
Mgr *getMgr() __asm__("FUN_08c59114");
struct Base {
    char pad[0x88 - 4];
    void *m_88;
    char pad2[0x1aa - 0x8c];
    unsigned char m_1aa;
    char pad3[0x1b8 - 0x1ab];
    virtual ~Base();
};
struct C : Base {
    List m_1b8;
    List m_1c8;
    List m_1d8;
    virtual ~C();
};
C::~C() {
    int i = m_1aa - 1;
    if (i >= 0) {
        do {
            Elem *p = *m_1b8.at(i);
            m_1b8.remove(i, i);
            delete p;
        } while (--i >= 0);
        i = m_1aa - 1;
        if (i >= 0) {
            do {
                Elem *p = *m_1c8.at(i);
                m_1c8.remove(i, i);
                delete p;
            } while (--i >= 0);
            i = m_1aa - 1;
            if (i >= 0) {
                do {
                    Elem *p = *m_1d8.at(i);
                    m_1d8.remove(i, i);
                    delete p;
                } while (--i >= 0);
            }
        }
    }
    getMgr()->unreg(m_88);
}
