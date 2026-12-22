/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c */
#include "CASWDLString.h"
#include "CHBTrace.h"
#include "libcImports.h"

extern const CHBTraceInfo s_blockTrace __asm__("d_09ce56ac");
extern const CHBTraceInfo s_indexTrace __asm__("d_09ce5664");
extern const char s_gotBlock[] __asm__("s_095cb618");
extern const char s_clientFile[] __asm__("s_095cb47c");
extern const char s_front[] __asm__("s_095cb6e8");
extern const char s_frontIndex[] __asm__("s_095cb6f0");
extern const char s_left[] __asm__("s_095cb704");
extern const char s_leftIndex[] __asm__("s_095cb70c");
extern const char s_right[] __asm__("s_095cb720");
extern const char s_rightIndex[] __asm__("s_095cb728");

class CSwdlFileOut {
public:
    int setName(const CASWDLString &name, int create) __asm__("FUN_086e5588");
    int writeAll(const void *data, int size) __asm__("FUN_086e4a60");
    int close() __asm__("FUN_086e5ac0");
    int m_0[40];
};

class CSwdlMostClient {
public:
    void acknowledge() __asm__("FUN_086aa018");
    int m_0[5];
};

struct CTextList {
    CHBString &operator[](int index) __asm__("FUN_08644dcc");
    int m_count;
    int m_4[3];
};

struct CDisplayUnit {
    CASWDLString text() const __asm__("FUN_08609e88");
    int m_0[5];
    int m_isRunning;
    int m_isReady;
};

struct CDisplayUnits {
    CDisplayUnit *at(int index) __asm__("FUN_08644dcc");
    int m_count;
};

class CSWDLDisplayClient {
public:
    void gotBlock(const void *data, unsigned size, int position) __asm__("FUN_086d6764");
    int activeIndex() __asm__("FUN_086d6d24");
    int isReady(CDisplayUnits *units, const CHBString &name) __asm__("FUN_086d6ed4");
    CHBString fileName() __asm__("FUN_086d60e0");
    int indexOf(const CHBString &name) __asm__("FUN_086d6c34");
    void updateFailed(int reason) __asm__("FUN_086b1870");
    void flashBlock() __asm__("FUN_086d6584");

    int m_0[74];
    CSwdlMostClient m_client;
    CSwdlFileOut m_file;
    int m_1dc[3];
    int m_hasFront;
    int m_isFrontDone;
    int m_hasLeft;
    int m_isLeftDone;
    int m_hasRight;
    int m_isRightDone;
};

void CSWDLDisplayClient::gotBlock(const void *data, unsigned size, int position)
{
    CHBTrace trace(&s_blockTrace);
    trace.info(s_gotBlock, size, position);
    if (size > 0x7ffff)
        hbAssertFailed(182, s_clientFile);
    CASWDLString name(fileName().c_str());
    if (!m_file.setName(name, 1)) {
        updateFailed(129);
    } else if (!m_file.writeAll(data, size)) {
        updateFailed(130);
    } else if (!m_file.close()) {
        updateFailed(131);
    } else {
        m_client.acknowledge();
        flashBlock();
    }
}

int CSWDLDisplayClient::activeIndex()
{
    int index = -1;
    CHBTrace trace(&s_indexTrace);
    if (m_hasFront && !m_isFrontDone) {
        index = indexOf(CHBString(s_front));
        trace.info(s_frontIndex, index);
    } else if (m_hasLeft && !m_isLeftDone) {
        index = indexOf(CHBString(s_left));
        trace.info(s_leftIndex, index);
    } else if (m_hasRight && !m_isRightDone) {
        index = indexOf(CHBString(s_right));
        trace.info(s_rightIndex, index);
    }
    return index;
}

int CSWDLDisplayClient::isReady(CDisplayUnits *units, const CHBString &name)
{
    for (signed char i = 0; i < units->m_count; i++) {
        int isFound = name == CHBString(units->at(i)->text().c_str()) && units->at(i)->m_isReady;
        if (isFound)
            return 1;
    }
    return 0;
}
