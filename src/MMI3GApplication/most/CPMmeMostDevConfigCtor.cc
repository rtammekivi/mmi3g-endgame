/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memcpy=0x08049910 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN17CInputManagerBaseC2Ev=0x08fe5f54 _ZN13CInputNameMapC1Ev=0x0873be58 _ZN18CPMmeMostDevConfigC1Ev=0x0873c2a8 _ZTV18CPMmeMostDevConfig=0x095db328 _ZN12CInputSourceC1ERK9CHBStringhS2_ihh=0x081c3bcc _ZN12CInputSourceD1Ev=0x081c3cc4 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo inputInfo __asm__("d_09cf6a48");
extern const char readMode[] __asm__("s_095db38c");
extern const char msgLowVariant[] __asm__("s_095db390");
extern const char msgBasicNav[] __asm__("s_095db3a8");
extern const char msgHighVariant[] __asm__("s_095db3bc");
extern const char nameIn1[] __asm__("s_095db3d4");
extern const char nameIn1D[] __asm__("s_095db3d8");
extern const char nameIn2[] __asm__("s_095db3e0");
extern const char nameIn2D[] __asm__("s_095db3e4");
extern const char *const lowVariantFile __asm__("d_09a39668");
extern const char *const basicNavFile __asm__("d_09a39664");
extern const unsigned char managerId __asm__("d_0998d8a4");

struct FILE;

extern "C" {
FILE *fopen(const char *name, const char *mode) __asm__("FUN_0804b778");
int fclose(FILE *file) __asm__("FUN_0804b98c");
}

class CInputEntry {
public:
    CInputEntry() {}

    unsigned char m_id;
    const char *m_name;
    unsigned char m_kind;
    const char *m_path;
    int m_16;
    unsigned char m_20;
    unsigned char m_21;
};

extern const CInputEntry lowVariantInputs[] __asm__("d_09cf6850");
extern const CInputEntry basicNavInputs[] __asm__("d_09cf68f8");
extern const CInputEntry highVariantInputs[] __asm__("d_09cf69a0");

class CInputSource {
public:
    CInputSource(const CHBString &name, unsigned char kind, const CHBString &path, int channel, unsigned char left, unsigned char right);
    ~CInputSource();

private:
    int m_0[5];
};

class CInputNameMap {
public:
    CInputNameMap();
    int insert(const unsigned char &id, const CHBString &name) __asm__("FUN_0873c26c");

private:
    int m_0[4];
};

class CInputManagerBase {
public:
    CInputManagerBase();
    virtual void v0();

protected:
    void setId(unsigned char id) __asm__("FUN_08fe5cf0");
    void setState(int state) __asm__("FUN_08fe5d02");
    void setInputCount(int count) __asm__("FUN_08fe5d6e");
    void addInput(unsigned char id, const CInputSource &source) __asm__("FUN_08fe5f9c");

private:
    int m_4[16];
};

class CPMmeMostDevConfig : public CInputManagerBase {
public:
    CPMmeMostDevConfig();
    virtual void v0();

private:
    CInputNameMap m_68;
};

CPMmeMostDevConfig::CPMmeMostDevConfig()
{
    CHBTrace trace(&inputInfo);
    setId(managerId);
    setState(1);
    const CInputEntry *entries = 0;
    int count = 0;
    FILE *file = fopen(lowVariantFile, readMode);
    if (file) {
        trace.info(msgLowVariant);
        entries = lowVariantInputs;
        count = 7;
        fclose(file);
    }
    file = fopen(basicNavFile, readMode);
    if (file) {
        trace.info(msgBasicNav);
        entries = basicNavInputs;
        count = 7;
        fclose(file);
    } else if (!entries) {
        trace.info(msgHighVariant);
        entries = highVariantInputs;
        count = 7;
    }
    for (int i = 0; i < count; i++) {
        CInputEntry entry;
        entry = entries[i];
        addInput(entry.m_id, CInputSource(entry.m_name, entry.m_kind, entry.m_path, entry.m_16, entry.m_20, entry.m_21));
    }
    m_68.insert(1, nameIn1);
    m_68.insert(2, nameIn1D);
    m_68.insert(3, nameIn2);
    m_68.insert(4, nameIn2D);
    setInputCount(4);
}
