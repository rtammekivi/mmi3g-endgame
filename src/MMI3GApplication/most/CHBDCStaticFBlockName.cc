/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo listInfo __asm__("d_09cf6cc8");
extern const char lookText[] __asm__("d_095df714");
extern const char foundText[] __asm__("d_095df760");
extern const char notFoundText[] __asm__("d_095df79c");
extern const char sourceFile[] __asm__("d_095df6fc");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

class CNameList {
public:
    const char *const &at(int index) const __asm__("FUN_08748798");

private:
    int m_0[5];
};

struct CNameEntry {
    int m_0;
    CNameList m_4;
};

class CNameMap {
public:
    int indexOf(const unsigned char &id) const __asm__("FUN_08745118");
    const CNameEntry &at(int index) const __asm__("FUN_08744b50");

private:
    int m_0[10];
};

class CHBDCStaticFBlockList {
public:
    bool getFBlockName(unsigned char id, const char *&name) __asm__("FUN_08748c64");

private:
    int nameCount(unsigned char id) __asm__("FUN_08748c14");

    int m_0;
    CNameMap m_4;
};

bool CHBDCStaticFBlockList::getFBlockName(unsigned char id, const char *&name)
{
    CHBTrace trace(&listInfo);
    trace.info(lookText, id);
    if (nameCount(id) == 1) {
        int index = m_4.indexOf(id);
        if (index == -1) {
            hbAssertFailed(70, sourceFile);
        } else {
            const char *found = m_4.at(index).m_4.at(0);
            name = found;
            trace.info(foundText, found);
            return true;
        }
    }
    trace.info(notFoundText);
    return false;
}
