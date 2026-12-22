/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN11CStringListC1Ev=0x080642b0 _ZN11CStringListD1Ev=0x0804d4b0 _ZN9CByteListC1Ev=0x08085636 _ZN9CByteListD1Ev=0x0808588c _ZN8CIntListC1Ev=0x08073e7c _ZN8CIntListD1Ev=0x0804d504 */
#include "CHBString.h"

extern const char s_front[] __asm__("s_095cb6e8");
extern const char s_left[] __asm__("s_095cb704");
extern const char s_right[] __asm__("s_095cb720");

class CStringList {
public:
    CStringList();
    ~CStringList();
    void append(const CHBString &item) __asm__("FUN_08064d54");
    int m_0[4];
};

class CByteList {
public:
    CByteList();
    ~CByteList();
    void append(const unsigned char &item) __asm__("FUN_08066ae0");
    void add(unsigned char item) { append(item); }
    int m_0[4];
};

class CIntList {
public:
    CIntList();
    ~CIntList();
    void append(const int &item) __asm__("FUN_0806bec8");
    void add(int item) { append(item); }
    int m_0[4];
};

struct CSwdlConfiguration {
    unsigned displays() __asm__("FUN_0867cbe8");
    int displayType(int display) __asm__("FUN_0867ce94");
    unsigned displayVersion(int display) __asm__("FUN_0867cd0c");
    int displayState(int display) __asm__("FUN_0867cf88");
};

CSwdlConfiguration *swdlConfiguration() __asm__("FUN_08681224");

struct CSwdlMostTarget {
    void reportDisplays() __asm__("FUN_086d71a0");
    void sendFiles(const CStringList &names, const CByteList &indices, const CIntList &versions, const CIntList &states)
        __asm__("FUN_086b2b4c");
    int m_0[121];
    int m_type;
};

void CSwdlMostTarget::reportDisplays()
{
    CSwdlConfiguration *configuration = swdlConfiguration();
    CStringList names;
    CByteList indices;
    CIntList states;
    CIntList versions;
    if (configuration->displays() & 1 && configuration->displayType(1) == m_type) {
        names.append(CHBString(s_front));
        unsigned version = configuration->displayVersion(1);
        indices.add((version >> 4) * 10 + (version & 15) - 90);
        states.add(configuration->displayState(1));
        versions.add(0);
    }
    if (configuration->displays() >> 1 & 1 && configuration->displayType(2) == m_type) {
        names.append(CHBString(s_left));
        unsigned version = configuration->displayVersion(2);
        indices.add((version >> 4) * 10 + (version & 15) - 90);
        states.add(configuration->displayState(2));
        versions.add(0);
    }
    if (configuration->displays() >> 2 & 1 && configuration->displayType(4) == m_type) {
        names.append(CHBString(s_right));
        unsigned version = configuration->displayVersion(4);
        indices.add((version >> 4) * 10 + (version & 15) - 90);
        states.add(configuration->displayState(4));
        versions.add(0);
    }
    sendFiles(names, indices, versions, states);
}
