/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls -fcheck-new */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN14CSwdlIocUploadC1ERK9CHBStringS2_S2_S2_iS2_=0x08f9d02c _ZN13CSwdlIocEraseC1EP11CSwdlWorker=0x08fa3868 _ZN15CSwdlIocProgramC1EP11CSwdlWorker=0x08fa3584 _ZN14CSwdlIocVerifyC1EP11CSwdlWorker=0x08fa3288 */
#include "CSwdlIocTarget.h"
#include "CHBTrace.h"

typedef __SIZE_TYPE__ size_t;
void *operator new(size_t size);
int printf(const char *format, ...) __asm__("FUN_08048fc4");

extern const char s_noName[] __asm__("d_095caeac");
extern const char s_erasing[] __asm__("s_095caf0c");
extern const char s_programming[] __asm__("s_095caf48");
extern const char s_verifying[] __asm__("s_095caf88");
extern const char s_done[] __asm__("s_095cafc4");
extern const char s_iocDirectory[] __asm__("s_095cae50");

CASWDLString flashDirectory() __asm__("FUN_086ec264");
class CSwdlMessageText {
public:
    CSwdlMessageText(const char *text) : m_text(text) {}
    CHBString m_text;
    int m_4[2];
};

void reportStep(CSwdlIocTarget *target, int kind, const CSwdlMessageText &text) __asm__("FUN_086b1a6c");
void finishUpdate(CSwdlIocTarget *target) __asm__("FUN_086b194c");
int removeFile(CSwdlDeviceVersion *version, const CASWDLString &name) __asm__("FUN_086e4ed8");

class CSwdlIocUpload : public CSwdlWorker {
public:
    CSwdlIocUpload(const CHBString &directory, const CHBString &file, const CHBString &path, const CHBString &type, int address, const CHBString &unit);
    int m_4[11];
};

class CSwdlIocTransfer {
public:
    virtual void transfer0();
    int m_4[76];
};

class CSwdlIocErase : public CSwdlIocTransfer, public CSwdlWorker {
public:
    CSwdlIocErase(CSwdlWorker *upload);
    int m_138[9];
};

class CSwdlIocProgram : public CSwdlIocTransfer, public CSwdlWorker {
public:
    CSwdlIocProgram(CSwdlWorker *upload);
    int m_138[9];
};

class CSwdlIocVerify : public CSwdlIocTransfer, public CSwdlWorker {
public:
    CSwdlIocVerify(CSwdlWorker *upload);
    int m_138[9];
};

void CSwdlIocTarget::startTransfer()
{
    if (m_reader) {
        delete m_reader;
        m_reader = 0;
    }
    if (m_writer) {
        delete m_writer;
        m_writer = 0;
    }
    if (m_154 == 0) {
        reportStep(this, 1, CSwdlMessageText(s_noName));
        printf(s_erasing);
        m_154 = 1;
        m_writer = new CSwdlIocUpload(flashDirectory().text(), persistentName(), CHBString(s_noName), CHBString(s_noName), m_address, m_name);
        m_reader = new CSwdlIocErase(m_writer);
        runJob(m_reader);
    } else if (m_154 == 1) {
        reportStep(this, 2, CSwdlMessageText(s_noName));
        printf(s_programming);
        m_154 = 2;
        m_writer = new CSwdlIocUpload(flashDirectory().text(), persistentName(), CHBString(s_noName), CHBString(s_noName), m_address, m_name);
        m_reader = new CSwdlIocProgram(m_writer);
        runJob(m_reader);
    } else if (m_154 == 2) {
        reportStep(this, 3, CSwdlMessageText(s_noName));
        printf(s_verifying);
        m_154 = 3;
        m_writer = new CSwdlIocUpload(flashDirectory().text(), persistentName(), CHBString(s_noName), CHBString(s_noName), m_address, m_name);
        m_reader = new CSwdlIocVerify(m_writer);
        runJob(m_reader);
    } else if (m_154 == 3) {
        stop();
        printf(s_done);
        m_154 = 0;
        if (m_isApplicationForced) {
            writeVersion();
            finishUpdate(this);
        } else {
            removeFile(&m_version, CASWDLString(s_iocDirectory));
            updateFinished();
        }
    }
}
