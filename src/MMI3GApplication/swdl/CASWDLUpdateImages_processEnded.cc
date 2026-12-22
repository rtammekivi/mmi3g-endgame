/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN12CSwdlFileOutC1Ev=0x086e4808 _ZN12CSwdlFileOutD1Ev=0x086e5bfc */
#include "CASWDLString.h"
#include "CHBTrace.h"
#include "libcImports.h"

extern const CHBTraceInfo s_endedTrace __asm__("d_09ce57a0");
extern const char s_flashResult[] __asm__("s_095ccb50");
extern const char s_pausedDownloading[] __asm__("s_095ccb84");
extern const char s_paused[] __asm__("s_095ccbc0");
extern const char s_failure[] __asm__("s_095ccbfc");
extern const char s_backupsKey[] __asm__("s_095ccc28");
extern const char s_backupFlag[] __asm__("s_095ccc38");
extern const char s_modeFailed[] __asm__("s_095ccc5c");

int waitForProcess(unsigned short process) __asm__("FUN_080836a4");
int changeMode(const char *name, int mode) __asm__("FUN_0804a320");

class CSwdlFileOut {
public:
    CSwdlFileOut();
    ~CSwdlFileOut();
    int open(const CASWDLString &name, int isNew) __asm__("FUN_086e5588");
    int close() __asm__("FUN_086e5ac0");
    int m_0[40];
};

struct CSwdlPersistence {
    int hasKey(const CASWDLString &key) __asm__("FUN_086e19e4");
};

struct CSwdlConfiguration {
    CSwdlPersistence *persistence() __asm__("FUN_08677a48");
};

CSwdlConfiguration *swdlConfiguration() __asm__("FUN_08681224");

class CSwdlUpdateClient {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void updateFinished();
    void verifyImage() __asm__("FUN_086b1a1c");
    int m_4[50];
    int m_isDownloading;
};

struct CASWDLUpdateImages {
    void processEnded() __asm__("FUN_086dd508");
    int processResult() __asm__("FUN_086dddfe");
    int errorOf(unsigned short result) __asm__("FUN_086daf6c");
    void fail(int error) __asm__("FUN_086db2a8");
    void saveToFpga() __asm__("FUN_086dd10c");
    void startImage() __asm__("FUN_086dcf4c");
    void eraseImage() __asm__("FUN_086dbd4c");
    void transferBlock() __asm__("FUN_086dbe94");
    void removeName(const CHBString &name) __asm__("FUN_086dc21c");
    int start() __asm__("FUN_086dcfdc");
    void restartDriver(int isMounting) __asm__("FUN_086db0dc");
    int m_0[8];
    int m_step;
    int m_24;
    int m_position;
    int m_source;
    int m_isFpgaDone;
    short m_process;
    int m_38[5];
    CSwdlUpdateClient *m_client;
    CHBString m_name;
    int m_54;
    int m_phase;
    int m_5c[2];
    int m_block;
    int m_written;
    int m_left;
    int m_isErased;
    int m_74[3];
    int m_hasResult;
    int m_isSaving;
    int m_isStarting;
};

void CASWDLUpdateImages::processEnded()
{
    CHBTrace trace(&s_endedTrace);
    waitForProcess(m_process);
    m_process = 32767;
    if (m_hasResult)
        trace.info(s_flashResult);
    m_hasResult = 0;
    if (m_step == 7) {
        if (m_client->m_isDownloading) {
            trace.info(s_pausedDownloading);
            start();
        } else {
            trace.info(s_paused);
        }
        return;
    }
    if (processResult() > 0) {
        trace.error(s_failure);
        fail(errorOf(processResult()));
    } else if (m_phase == 1) {
        if (m_isSaving) {
            saveToFpga();
        } else if (m_isStarting) {
            startImage();
        } else {
            m_phase = 2;
            m_isErased = 1;
            eraseImage();
        }
    } else if (m_phase == 2) {
        int left = m_left - m_block;
        m_left = left;
        if (left) {
            transferBlock();
        } else {
            m_phase = 3;
            m_client->verifyImage();
            m_position = 0;
        }
    } else if (m_phase == 3) {
        removeName(m_name);
        m_written = 0;
        m_left = 0;
        m_phase = 0;
        if (m_step == 4)
            m_isFpgaDone = 1;
        if (!start()) {
            restartDriver(1);
            if (swdlConfiguration()->persistence()->hasKey(CASWDLString(s_backupsKey))) {
                CSwdlFileOut file;
                file.open(CASWDLString(s_backupFlag), 1);
                file.close();
                if (changeMode(s_backupFlag, 438) == -1)
                    trace.error(s_modeFailed);
            }
            m_client->updateFinished();
        }
    }
}
