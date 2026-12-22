/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c memset=0x0804b7cc _ZN9CDSIValueC1Ev=0x086f1758 _ZN9CDSIEntryC1ERKiRK9CDSIValue=0x086f1f38 _ZN9CDSIEntryD1Ev=0x086f1f52 _ZN11CDSIRequestC1ERKiRK14CDSIAttributes=0x086fd768 _ZN11CDSIRequestD1Ev=0x086fd788 _ZN14CDSIDeviceInfoC1ERKS_=0x086ef56c _ZTV14CDSIDeviceInfo=0x095d005c _ZN12CDSIDocumentC1Ev=0x086efb60 _ZTV12CDSIDocument=0x093cb0e8 _ZN8CDSITimeC1Eihhiiiiiiii=0x086ef65c _ZN8CDSIDateC1Ehhhiiiiiiiii=0x086ef5fc */
#include "CHBString.h"
#include "libcImports.h"

#pragma interface

struct CDSIValue {
    CDSIValue();
    int m_0;
    int m_4;
};

struct CDSIEntry {
    CDSIEntry(const int &key, const CDSIValue &value);
    ~CDSIEntry();
    int m_key;
    CDSIValue m_value;
};

CDSIEntry::CDSIEntry(const int &key, const CDSIValue &value) : m_key(key), m_value(value)
{
}

struct CDSIEntryKey {
    CDSIEntryKey &operator=(const CDSIEntryKey &key) __asm__("FUN_086f3110");
    int m_key;
    struct {
        int m_0;
        int m_4;
    } m_value;
};

CDSIEntryKey &CDSIEntryKey::operator=(const CDSIEntryKey &key)
{
    if (this != &key) {
        m_key = key.m_key;
        m_value = key.m_value;
    }
    return *this;
}

struct CDSIEntryMap {
    int add(const int &key) __asm__("FUN_086f30bc");
    int insert(const CDSIEntry &entry) __asm__("FUN_086f3064");
};

int CDSIEntryMap::add(const int &key)
{
    return insert(CDSIEntry(key, CDSIValue()));
}

struct CDSIAttributes {
    int m_0[5];
};

class CDSIRequest {
public:
    CDSIRequest(const int &id, const CDSIAttributes &attributes);
    ~CDSIRequest();
    int m_0[6];
};

struct CDSIRequestMap {
    int add(const int &id) __asm__("FUN_086fe1c0");
    int insert(const CDSIRequest &request) __asm__("FUN_086fe168");
};

int CDSIRequestMap::add(const int &id)
{
    return insert(CDSIRequest(id, CDSIAttributes()));
}

class CDSIDeviceInfo {
public:
    CDSIDeviceInfo(const CDSIDeviceInfo &info);
    virtual void describe();
    int m_4;
};

CDSIDeviceInfo::CDSIDeviceInfo(const CDSIDeviceInfo &info) : m_4(info.m_4)
{
}

extern const char s_none[] __asm__("d_095d0370");

class CDSIDocument {
public:
    CDSIDocument();
    virtual void describe();
    CDSIDocument &operator=(const CDSIDocument &document) __asm__("FUN_086efbcc");

    CHBString m_name;
    CHBString m_title;
    char m_isValid;
    char m_isOpen;
    int m_10;
    int m_14;
    int m_18;
    char m_kind;
    int m_20;
    short m_first;
    short m_last;
};

CDSIDocument::CDSIDocument()
    : m_name(s_none), m_title(s_none), m_isValid(0), m_isOpen(0), m_10(0), m_14(0), m_18(10000), m_kind(2), m_20(0),
      m_first(-1), m_last(-1)
{
}

CDSIDocument &CDSIDocument::operator=(const CDSIDocument &document)
{
    if (this != &document) {
        m_name = document.m_name;
        m_title = document.m_title;
        m_isValid = document.m_isValid;
        m_isOpen = document.m_isOpen;
        m_10 = document.m_10;
        m_14 = document.m_14;
        m_18 = document.m_18;
        m_kind = document.m_kind;
        m_20 = document.m_20;
        m_first = document.m_first;
        m_last = document.m_last;
    }
    return *this;
}

struct CDSITime {
    CDSITime(int time, unsigned char a, unsigned char b, int c, int d, int e, int f, int g, int h, int i, int j);
    int m_time;
    unsigned char m_4;
    unsigned char m_5;
    unsigned char m_6;
    unsigned char m_7;
    unsigned char m_8;
    unsigned char m_9;
    unsigned char m_a;
    unsigned char m_b;
    unsigned char m_c;
    unsigned char m_d;
};

CDSITime::CDSITime(int time, unsigned char a, unsigned char b, int c, int d, int e, int f, int g, int h, int i, int j)
    : m_time(time), m_4(a), m_5(b), m_6(c), m_7(d), m_8(e), m_9(f), m_a(g), m_b(h), m_c(i), m_d(j)
{
}

struct CDSIDate {
    CDSIDate(unsigned char a, unsigned char b, unsigned char c, int d, int e, int f, int g, int h, int i, int j, int k,
             int l);
    unsigned char m_0;
    unsigned char m_1;
    unsigned char m_2;
    unsigned char m_3;
    unsigned char m_4;
    unsigned char m_5;
    unsigned char m_6;
    unsigned char m_7;
    unsigned char m_8;
    unsigned char m_9;
    unsigned char m_a;
    unsigned char m_b;
};

CDSIDate::CDSIDate(unsigned char a, unsigned char b, unsigned char c, int d, int e, int f, int g, int h, int i, int j,
                   int k, int l)
    : m_0(a), m_1(b), m_2(c), m_3(d), m_4(e), m_5(f), m_6(g), m_7(h), m_8(i), m_9(j), m_a(k), m_b(l)
{
}

struct CSharedText {
    int m_references;
    int m_capacity;
    unsigned m_size;
};

struct CSharedTextPointer {
    void shrink() __asm__("FUN_086ff8b4");
    void release() __asm__("FUN_0807770c");
    CSharedText *m_text;
};

void *allocateText(unsigned size) __asm__("FUN_0807e348");

void CSharedTextPointer::shrink()
{
    if ((unsigned)m_text->m_capacity > m_text->m_size) {
        CSharedText *text = (CSharedText *)allocateText(m_text->m_size + 20);
        memcpy(text, m_text, m_text->m_size + 20);
        release();
        m_text = text;
        text->m_references = 1;
        m_text->m_capacity = m_text->m_size;
    }
}
