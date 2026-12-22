/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo dataInfo __asm__("d_09cf6d38");
extern const char foundText[] __asm__("d_095e0a34");
extern const char queryText[] __asm__("d_095e0a94");
extern const char invalidText[] __asm__("d_095e0b0c");
extern const char usingText[] __asm__("d_095e0b60");
extern const char unknownText[] __asm__("d_095e0bc8");
extern const char severalText[] __asm__("d_095e0c1c");
extern const char sourceFile[] __asm__("d_095e072c");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

class CHBDCStaticFBlockList {
public:
    int nameCount(int id) __asm__("FUN_08748c14");
    bool getFBlockName(int id, const char *&name) __asm__("FUN_08748c64");
};

class CAllocateLogDevCtrl {
public:
    void queryNext() __asm__("FUN_0903d000");

protected:
    int m_0[5];
    int m_20;
    int m_24;
    unsigned short m_28;
};

class CPAudi3GAllocateLogDevCtrl : public CAllocateLogDevCtrl {
public:
    void getSinkAndSourceDataInfo() __asm__("FUN_0874c3c4");

private:
    bool searchName(const char *name) __asm__("FUN_0874c0f4");

    int m_32[39];
    CHBDCStaticFBlockList *m_188;
};

void CPAudi3GAllocateLogDevCtrl::getSinkAndSourceDataInfo()
{
    CHBTrace trace(&dataInfo);
    int id = m_28 >> 8;
    int count = m_188->nameCount(id);
    trace.info(foundText, count, id);
    if (count == 0) {
        if (m_20 == 1) {
            trace.info(queryText, m_28);
            m_20 = 2;
        } else {
            hbAssertFailed(71, sourceFile);
            trace.error(invalidText);
        }
        queryNext();
    } else if (count == 1) {
        const char *name = 0;
        if (m_188->getFBlockName(id, name)) {
            trace.info(usingText, name);
            if (searchName(name)) {
                if (m_20 == 1) {
                    trace.info(queryText, m_28);
                    m_20 = 2;
                } else {
                    hbAssertFailed(94, sourceFile);
                    trace.error(invalidText);
                }
                queryNext();
            }
        } else {
            trace.warning(unknownText, id);
        }
    } else {
        trace.error(severalText, m_28);
    }
}
