/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls -fcheck-new */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN15CSwdlDeviceLockC1EPv=0x086eb0e4 _ZN15CSwdlDeviceLockD1Ev=0x086eb108 _ZN12CSwdlSectionC1Ev=0x086e1c18 _ZN10CSwdlEntryC1Ev=0x086e1d40 _ZN15CSwdlSectionRefC1EP12CSwdlSection=0x086e1c40 _ZN15CSwdlSectionRefD1Ev=0x086df74c _ZN13CSwdlEntryRefC1EP10CSwdlEntry=0x086df714 _ZN13CSwdlEntryRefD1Ev=0x086df858 _ZN10CTextPartsD1Ev=0x085569d4 */
#include "CASWDLString.h"
#include "libcImports.h"

class CSwdlDeviceLock {
public:
    CSwdlDeviceLock(void *mutex);
    ~CSwdlDeviceLock();
    void *m_vtable;
    void *m_mutex;
};

extern const char s_noKey[] __asm__("d_095cdd80");
extern const char s_keyFormat[] __asm__("s_095cdd84");
extern const char s_hexFormat[] __asm__("s_095cddc0");
int scan(const char *text, const char *format, ...) __asm__("FUN_0804b4d8");
CASWDLString &assignText(CASWDLString &to, const CASWDLString &from) __asm__("FUN_08609dd0");
int differs(const CASWDLString &a, const CASWDLString &b) __asm__("FUN_08609cf4");
CASWDLString lowerCase(const CASWDLString &text) __asm__("FUN_086e34c8");

struct CSwdlSection {
    CSwdlSection();
    CASWDLString m_name;
    CASWDLString m_value;
};

struct CSwdlEntry {
    CSwdlEntry();
    int m_0[11];
};

struct CSwdlEntryRef {
    CSwdlEntryRef(CSwdlEntry *entry);
    ~CSwdlEntryRef();
    int isValid() const __asm__("FUN_086e1b54");
    int m_0;
};

struct CSwdlSectionRef {
    CSwdlSectionRef(CSwdlSection *section);
    ~CSwdlSectionRef();
    int m_0;
};

char *entryOf(const CSwdlEntryRef &entry) __asm__("FUN_086df69c");
char *entryAt(void *reference) __asm__("FUN_086df69c");
char *sectionOf(const CSwdlSectionRef &section) __asm__("FUN_086df6c8");

struct CSwdlEntryList {
    int count() __asm__("FUN_086df6f4");
    void *at(int index) __asm__("FUN_086dfa90");
    void append(const CSwdlEntryRef &entry) __asm__("FUN_086e221c");
};

struct CSwdlSectionList {
    void append(const CSwdlSectionRef &section) __asm__("FUN_086e1f68");
};

void *referenceAt(CSwdlEntryList *list, int index) __asm__("FUN_086dfdb8");

struct CSwdlIniBuilder {
    void addSection(const char *name) __asm__("FUN_086e2234");
    void addValue(const char *key, const char *value) __asm__("FUN_086e1f80");
    CSwdlEntryList *m_entries;
};

void CSwdlIniBuilder::addSection(const char *name)
{
    CSwdlEntryRef entry(new CSwdlEntry);
    if (entry.isValid()) {
        assignText(*(CASWDLString *)(entryOf(entry) + 12), CASWDLString(name));
        assignText(*(CASWDLString *)entryOf(entry), lowerCase(*(CASWDLString *)(entryOf(entry) + 12)));
        if (m_entries)
            m_entries->append(entry);
    }
}

void CSwdlIniBuilder::addValue(const char *key, const char *value)
{
    if (!m_entries)
        return;
    void *last = referenceAt(m_entries, m_entries->count() - 1);
    CSwdlSectionRef section(new CSwdlSection);
    assignText(*(CASWDLString *)sectionOf(section), CASWDLString(key));
    assignText(*(CASWDLString *)sectionOf(section), lowerCase(*(CASWDLString *)sectionOf(section)));
    assignText(*(CASWDLString *)(sectionOf(section) + 12), CASWDLString(value));
    ((CSwdlSectionList *)(entryAt(last) + 24))->append(section);
}

struct CSwdlIniFile {
    int hasKey(const char *section, int a, int b, int c, int d) __asm__("FUN_086dfcac");
    void findSection(CASWDLString &result, const char *section, int a, int b, int c, int d) __asm__("FUN_086df554");
    CASWDLString lineAt(int index) __asm__("FUN_086dfb38");
    CASWDLString sectionName(int index) __asm__("FUN_086dfbc8");
    int isBlocked(const CASWDLString &text) __asm__("FUN_086e0168");

    int m_0;
    CSwdlEntryList m_entries;
    int m_8[4];
    void *m_mutex;
};

int CSwdlIniFile::hasKey(const char *section, int a, int b, int c, int d)
{
    CSwdlDeviceLock lock(m_mutex);
    CASWDLString name;
    findSection(name, section, a, b, c, d);
    int count = m_entries.count();
    if (count) {
        for (int i = 0; i < count; i++) {
            if (differs(name, *(CASWDLString *)entryAt(m_entries.at(i))))
                return 1;
        }
    }
    return 0;
}

CASWDLString CSwdlIniFile::sectionName(int index)
{
    CSwdlDeviceLock lock(m_mutex);
    CASWDLString line = lineAt(index);
    if (!line.isEmpty()) {
        char first[52];
        char second[52];
        char name[52];
        char end[100];
        if (scan(line.c_str(), s_keyFormat, first, second, name, end) == 4 && strlen(end) == 1 && end[0] == ']')
            return CASWDLString(name);
    }
    return CASWDLString(s_noKey);
}

class CTextParts {
public:
    int count() const __asm__("FUN_086562f0");
    ~CTextParts();
    int m_0[5];
};

CTextParts blockedIds() __asm__("FUN_085569f4");
unsigned *idAt(CTextParts &ids, int index) __asm__("FUN_086e0150");

int CSwdlIniFile::isBlocked(const CASWDLString &text)
{
    CSwdlDeviceLock lock(m_mutex);
    if (text.isEmpty())
        return 1;
    CTextParts ids = blockedIds();
    unsigned id = 0;
    scan(text.c_str(), s_hexFormat, &id);
    for (int i = 0; i < ids.count(); i++) {
        if (id == *idAt(ids, i))
            return 1;
    }
    return 0;
}
