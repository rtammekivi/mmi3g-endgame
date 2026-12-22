/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN15CSwdlJobRequestC1EijjiPvi=0x086eb7cc _ZN15CSwdlJobRequestD1Ev=0x086eb58c _ZN13CSwdlFileListC1Ev=0x08073e7c _ZN13CSwdlFileListD1Ev=0x0804d504 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo s_eraseTrace __asm__("d_09ce5764");
extern const char s_eraseFailed[] __asm__("s_095cc77c");
extern const char s_noText[] __asm__("d_095cc778");

class CSwdlFileList {
public:
    CSwdlFileList();
    ~CSwdlFileList();
    int m_0[4];
};

class CSwdlJobRequest {
public:
    CSwdlJobRequest(int kind, unsigned start, unsigned size, int, void *files, int option);
    ~CSwdlJobRequest();
    short start(const char *name) __asm__("FUN_086dbd24");
    int m_0[10];
};

struct CSwdlImageInfo {
    const char *c_str() const __asm__("FUN_08609c86");
    int m_0[3];
    unsigned m_start;
    unsigned m_size;
};

struct CSwdlImage {
    int load() __asm__("FUN_086abed0");
    CSwdlImageInfo *info() __asm__("FUN_086ac094");
};

struct CSwdlJobListener {
    void reportState(int state, const CHBString &text) __asm__("FUN_086b1a6c");
    void reportProgress(unsigned done) __asm__("FUN_086b19c4");
};

struct CSwdlDeviceJob {
    void transferBlock() __asm__("FUN_086dbe94");
    void eraseDevice() __asm__("FUN_086dbf50");
    void checkFiles() __asm__("FUN_086dcd54");
    void startImage() __asm__("FUN_086dcf4c");
    void fail(int line) __asm__("FUN_086db2a8");
    void setRange(unsigned start, unsigned size) __asm__("FUN_086dba74");
    int collectFiles(unsigned *start, CSwdlFileList *files) __asm__("FUN_086dcaf8");
    void openImage(const CHBString &name) __asm__("FUN_086dce60");

    int m_0[11];
    CSwdlImage *m_image;
    int m_30;
    short m_process;
    int m_38[4];
    CHBString m_name;
    CSwdlJobListener *m_listener;
    int m_50;
    unsigned m_start;
    int m_state;
    int m_option;
    int m_60[2];
    unsigned m_size;
    unsigned m_remaining;
    int m_done;
    int m_total;
    int m_78[2];
    int m_isRunning;
    int m_84;
    int m_isErasing;
};

void CSwdlDeviceJob::transferBlock()
{
    m_state = 1;
    CSwdlJobRequest request(0, m_start + m_size - m_remaining, m_remaining > 0x80000 ? 0x80000 : m_remaining, 0, 0, 0);
    if ((m_process = request.start(m_name.c_str())) == 32767) {
        fail(128);
        return;
    }
    m_isRunning = 1;
    m_done = 0;
    m_total = 0;
    m_listener->reportProgress(m_size - m_remaining);
}


void CSwdlDeviceJob::eraseDevice()
{
    CHBTrace trace(&s_eraseTrace);
    m_image->load();
    CSwdlImageInfo *info = m_image->info();
    setRange(info->m_start, info->m_size);
    m_state = 1;
    m_isErasing = 1;
    CSwdlJobRequest request(0, info->m_start, info->m_size >> 18, 0, 0, 0);
    if ((m_process = request.start(m_name.c_str())) == 32767) {
        trace.error(s_eraseFailed);
        fail(147);
        return;
    }
    m_isRunning = 1;
    m_listener->reportState(1, CHBString(s_noText));
}

void CSwdlDeviceJob::checkFiles()
{
    m_listener->reportState(3, CHBString(s_noText));
    CSwdlFileList files;
    collectFiles(&m_start, &files);
    CSwdlJobRequest request(2, m_start, m_size, 0, &files, m_option);
    if ((m_process = request.start(m_name.c_str())) == 32767) {
        fail(130);
        return;
    }
    m_isRunning = 1;
    m_listener->reportState(1, CHBString(s_noText));
}

void CSwdlDeviceJob::startImage()
{
    m_isErasing = 0;
    openImage(CHBString(m_image->info()->c_str()));
}
