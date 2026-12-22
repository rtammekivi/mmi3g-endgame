/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN17CSwdlUpdateSourceC1Ev=0x086abc90 _ZN10CSwdlFlashC1Ev=0x086de010 _ZN10CSwdlFlashD1Ev=0x086de0a0 memset=0x0804b7cc _ZN13CSwdlEraseJobC1EijjPvii=0x086eb7cc _ZN13CSwdlEraseJobD1Ev=0x086eb58c _ZN16CSwdlFlashAccessC1Eiiii=0x086e2e40 _ZN16CSwdlFlashAccessD1Ev=0x086e3144 _ZN12CSwdlFileOutC1Ev=0x086e4808 _ZN12CSwdlFileOutD1Ev=0x086e5bfc _ZN15CSwdlFileOutZipC1Ev=0x086e6200 _ZN15CSwdlFileOutZipD1Ev=0x086e6554 */
#include "CASWDLString.h"
#include "CHBTrace.h"
#include "libcImports.h"

extern "C" void *memset(void *data, int value, unsigned size);
typedef __SIZE_TYPE__ size_t;
void *operator new(size_t size);
int runCommand(const char *command) __asm__("FUN_085d08d4");
void sleepMilliseconds(int time) __asm__("FUN_08080784");

extern const CHBTraceInfo s_nextTrace __asm__("d_09ce5728");
extern const CHBTraceInfo s_saveTrace __asm__("d_09ce5770");
extern const CHBTraceInfo s_driverTrace __asm__("d_09ce574c");
extern const char s_nextRestoreFpga[] __asm__("s_095cc800");
extern const char s_nextEmApp[] __asm__("s_095cc814");
extern const char s_nextDeleteFpga[] __asm__("s_095cc820");
extern const char s_nextApp[] __asm__("s_095cc830");
extern const char s_nextDeleteFpga2[] __asm__("s_095cc83c");
extern const char s_nextRestoreFpga2[] __asm__("s_095cc84c");
extern const char s_nextRestoreFpga3[] __asm__("s_095cc860");
extern const char s_nextMisc[] __asm__("s_095cc874");
extern const char s_nextRestoreFpga4[] __asm__("s_095cc880");
extern const char s_nextDone[] __asm__("s_095cc894");
extern const char s_saveInfoFailed[] __asm__("s_095cc9b4");
extern const char s_saveSwdlFailed[] __asm__("s_095cc9d0");
extern const char s_saveFscFailed[] __asm__("s_095cca0c");
extern const char s_flagFailed[] __asm__("s_095cca34");
extern const CHBTraceInfo s_checkTrace __asm__("d_09ce577c");
extern const char s_inconsistent[] __asm__("s_095ccaa4");
extern const char s_incomplete[] __asm__("s_095ccac0");
extern const char s_savePersistenceFailed[] __asm__("s_095ccadc");
extern const char s_killFailed[] __asm__("s_095ccb04");
extern const char s_eraseFpgaFailed[] __asm__("s_095ccb20");
extern const char s_complete[] __asm__("s_095ccb38");
extern const char s_noModule[] __asm__("d_095cc778");
extern const char s_eraseFailed[] __asm__("s_095cca58");
extern const char s_secondFlagFailed[] __asm__("s_095cca80");
extern const char s_swdlPath[] __asm__("s_095cc6f8");
extern const char s_fscPath[] __asm__("s_095cc9f8");
extern const char s_stoppingDriver[] __asm__("s_095cc674");
extern const char s_stopDriver[] __asm__("s_095cc68c");
extern const char s_startingDriver[] __asm__("s_095cc6a0");
extern const char s_startDriver[] __asm__("s_095cc6c4");
extern const char s_pathMissing[] __asm__("s_095cc6d8");
extern const char s_startingDriverOnly[] __asm__("s_095cc70c");
extern const char s_startDriverOnly[] __asm__("s_095cc730");
extern const char s_updateFile[] __asm__("s_095cc600");

struct CSwdlFpgaImage {
    int m_0[3];
    unsigned m_address;
    unsigned m_size;
};

struct CSwdlModuleNames {
    int m_0[4];
};

struct CSwdlUpdateClient {
    void setModule(int step, const CHBString &name) __asm__("FUN_086b1a6c");
};

class CSwdlEraseJob {
public:
    CSwdlEraseJob(int type, unsigned address, unsigned sectors, void *data, int, int);
    ~CSwdlEraseJob();
    short start(const char *name) __asm__("FUN_086dbd24");
    int m_0[10];
};

class CSwdlFlash {
public:
    CSwdlFlash();
    ~CSwdlFlash();
    int control(int command, unsigned address, unsigned size, void *data) __asm__("FUN_086ded08");
    int m_0[2];
};

class CSwdlUpdateSource {
public:
    CSwdlUpdateSource();
    int hasEmergency() __asm__("FUN_086ac0fc");
    int hasApplication() __asm__("FUN_086ac194");
    CSwdlFpgaImage *fpgaImage() __asm__("FUN_086ac094");
    int isConsistent(CSwdlModuleNames *modules) __asm__("FUN_086ac61c");
    int eraseOrphans() __asm__("FUN_086acdc0");
    int m_0[24];
};

class CASWDLUpdateImages {
public:
    void selectNext() __asm__("FUN_086dc758");
    void saveToFpga() __asm__("FUN_086dd10c");
    void restartDriver(int isMounting) __asm__("FUN_086db0dc");
    void setStep(int step) __asm__("FUN_086dafb4");
    int hasRelease() const __asm__("FUN_086dc4c0");
    int hasVariant() const __asm__("FUN_086dc6d4");
    int isEmergencyDone() __asm__("FUN_086dc38c");
    int hasFpga() __asm__("FUN_086dc15c");
    int hasMisc() __asm__("FUN_086dc124");
    int saveInfo(unsigned address) __asm__("FUN_086db2d8");
    int saveDirectory(const CASWDLString &name, unsigned address) __asm__("FUN_086db800");
    int writeFlag(unsigned address, unsigned flag) __asm__("FUN_086db084");
    void fail(int error) __asm__("FUN_086db2a8");
    void checkFpga() __asm__("FUN_086dd2dc");
    int isFpgaComplete(unsigned address) __asm__("FUN_086db9c0");
    int saveToPersistence() __asm__("FUN_086db9a0");
    int start() __asm__("FUN_086dcfdc");
    int m_0[8];
    unsigned m_step;
    int m_24[2];
    CSwdlUpdateSource *m_source;
    int m_isFpgaDone;
    short m_process;
    CSwdlModuleNames m_modules;
    CHBString m_name;
    CSwdlUpdateClient *m_client;
    int m_50[2];
    int m_phase;
    int m_5c[9];
    int m_isErasing;
    int m_saved;
};

void CASWDLUpdateImages::selectNext()
{
    CHBTrace trace(&s_nextTrace);
    if (!m_source)
        m_source = new CSwdlUpdateSource;
    if (hasRelease() && !isEmergencyDone() && m_source->hasEmergency()) {
        if (m_step == 3) {
            trace.info(s_nextRestoreFpga);
            setStep(4);
        } else {
            trace.info(s_nextEmApp);
            setStep(1);
        }
    } else if (hasVariant() && m_source->hasApplication()) {
        if (m_step <= 1) {
            trace.info(s_nextDeleteFpga);
            setStep(2);
        } else {
            trace.info(s_nextApp);
            setStep(3);
        }
    } else if (hasFpga() && !m_isFpgaDone && m_source->hasApplication()) {
        if (m_step != 2) {
            trace.info(s_nextDeleteFpga2);
            setStep(2);
        } else {
            trace.info(s_nextRestoreFpga2);
            setStep(4);
        }
    } else if (hasMisc()) {
        if (m_step == 3) {
            trace.info(s_nextRestoreFpga3);
            setStep(4);
        } else {
            trace.info(s_nextMisc);
            setStep(5);
        }
    } else {
        if (m_step == 3) {
            trace.info(s_nextRestoreFpga4);
            setStep(4);
        } else {
            trace.info(s_nextDone);
            setStep(6);
        }
    }
}

void CASWDLUpdateImages::saveToFpga()
{
    CHBTrace trace(&s_saveTrace);
    m_saved = 0;
    CSwdlFpgaImage *image = m_source->fpgaImage();
    unsigned address = image->m_address + 8;
    int size = saveInfo(address);
    if (!size) {
        trace.error(s_saveInfoFailed);
        fail(140);
        return;
    }
    address += size;
    size = saveDirectory(CASWDLString(s_swdlPath), address);
    if (size == -1) {
        trace.error(s_saveSwdlFailed);
        fail(141);
        return;
    }
    address += size;
    size = saveDirectory(CASWDLString(s_fscPath), address);
    if (size == -1) {
        trace.error(s_saveFscFailed);
        fail(142);
        return;
    }
    if (!writeFlag(image->m_address + 4, 0xaddaadda)) {
        trace.error(s_flagFailed);
        fail(143);
        return;
    }
    if (!m_source->eraseOrphans()) {
        trace.error(s_eraseFailed);
        fail(145);
        return;
    }
    if (!writeFlag(image->m_address + 4, 0x29922992)) {
        trace.error(s_secondFlagFailed);
        fail(146);
        return;
    }
    start();
}

class CSwdlFlashAccess {
public:
    CSwdlFlashAccess(int exclusive, int flash, int lock, int watch);
    ~CSwdlFlashAccess();
    int m_0[5];
};

class CSwdlFileOut {
public:
    CSwdlFileOut();
    ~CSwdlFileOut();
    int createDirectory(const CASWDLString &name) __asm__("FUN_086e5244");
    int m_0[40];
};

class CSwdlFileOutZip {
public:
    CSwdlFileOutZip();
    ~CSwdlFileOutZip();
    int isDirectory(const CASWDLString &name, int mode) __asm__("FUN_086e7424");
    int m_0[50];
};

void CASWDLUpdateImages::restartDriver(int isMounting)
{
    CHBTrace trace(&s_driverTrace);
    CSwdlFlashAccess access(0, 0, 1, 1);
    trace.info(s_stoppingDriver);
    runCommand(s_stopDriver);
    if (isMounting) {
        trace.info(s_startingDriver);
        runCommand(s_startDriver);
        CSwdlFileOut out;
        CSwdlFileOutZip in;
        unsigned char tries = 0;
        int isWaiting;
        while ((isWaiting = !in.isDirectory(CASWDLString(s_swdlPath), 0) && tries < 50)) {
            trace.info(s_pathMissing);
            out.createDirectory(CASWDLString(s_swdlPath));
            sleepMilliseconds(25);
            tries++;
        }
        int isMissing = in.isDirectory(CASWDLString(s_swdlPath), 0) ^ 1;
        if (isMissing)
            hbAssertFailed(1089, s_updateFile);
    } else {
        trace.info(s_startingDriverOnly);
        runCommand(s_startDriverOnly);
        sleepMilliseconds(500);
    }
}

void CASWDLUpdateImages::checkFpga()
{
    CHBTrace trace(&s_checkTrace);
    if (!m_source->isConsistent(&m_modules)) {
        trace.error(s_inconsistent);
        fail(137);
        return;
    }
    CSwdlFpgaImage *image = m_source->fpgaImage();
    if (!isFpgaComplete(image->m_address)) {
        trace.info(s_incomplete);
        restartDriver(1);
        if (!saveToPersistence()) {
            trace.error(s_savePersistenceFailed);
            fail(148);
            return;
        }
        char header[4];
        memset(header, 0, sizeof(header));
        CSwdlFlash flash;
        if (flash.control(12, image->m_address, sizeof(header), header)) {
            trace.error(s_killFailed);
            fail(138);
            return;
        }
        m_saved = 1;
        m_phase = 1;
        CSwdlEraseJob job(0, image->m_address, (image->m_size >> 16) >> 2, 0, 0, 0);
        m_process = job.start(m_name.c_str());
        if (m_process == 32767) {
            trace.error(s_eraseFpgaFailed);
            fail(139);
            return;
        }
        m_isErasing = 1;
        m_client->setModule(1, CHBString(s_noModule));
    } else {
        trace.info(s_complete);
        start();
    }
}
