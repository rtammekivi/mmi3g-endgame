/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-cse-skip-blocks -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN12CASWDLStringC1ERK9CHBString=0x08609b1c printf=0x08048fc4 _ZN15CSwdlMostUploadC1ERK9CHBStringS2_S2_S2_iS2_=0x08f9d02c _ZN17CSwdlMostDownloadC1EP15CSwdlMostUploadh=0x08f9fc58 */
#define CASWDLSTRING_FROM_TEXT
#include "CASWDLString.h"
#include "CHBTrace.h"

typedef __SIZE_TYPE__ size_t;
void *operator new(size_t size);
extern "C" int printf(const char *format, ...);

extern const CHBTraceInfo s_displayTrace __asm__("d_09ce567c");
extern const char s_updatingDisplay[] __asm__("s_095cb5a0");
extern const char s_done[] __asm__("s_095cb5e8");
extern const char s_noName[] __asm__("d_095cb554");
extern const char s_displayUnit[] __asm__("s_095cb5e4");

CASWDLString flashDirectory() __asm__("FUN_086ec264");

struct CSwdlMostTransfer {
    virtual void v0();
    virtual void release();
};

class CSwdlMostUpload : public CSwdlMostTransfer {
public:
    CSwdlMostUpload(const CHBString &directory, const CHBString &file, const CHBString &path, const CHBString &type, int index, const CHBString &unit);
    int m_4[11];
};

class CSwdlMostDownload : public CSwdlMostTransfer {
public:
    CSwdlMostDownload(CSwdlMostUpload *upload, unsigned char device);
    int m_4[104];
};

struct CSwdlFileOut {
    int removeExisting(const CASWDLString &name) __asm__("FUN_086e4b88");
    int m_0[32];
};

struct CSwdlMostTransfers {
    int m_0[8];
    CSwdlMostDownload *m_download;
    CSwdlMostUpload *m_upload;
};

struct CSwdlMostTarget {
    void updateDisplay() __asm__("FUN_086d6584");
    CHBString displayFile() __asm__("FUN_086d60e0");
    int displayDevice() __asm__("FUN_086d63f4");
    void startDisplay() __asm__("FUN_086d6498");
    void stopDisplay() __asm__("FUN_086d64fc");
    void updateFinished() __asm__("FUN_086b1a1c");
    int m_0[78];
    int m_isUpdating;
    CSwdlFileOut m_file;
    CSwdlMostTransfers m_transfers;
};

void CSwdlMostTarget::updateDisplay()
{
    CHBTrace trace(&s_displayTrace);
    if (m_transfers.m_download) {
        m_transfers.m_download->release();
        m_transfers.m_download = 0;
    }
    if (m_transfers.m_upload) {
        m_transfers.m_upload->release();
        m_transfers.m_upload = 0;
    }
    if (m_isUpdating == 0) {
        printf(s_updatingDisplay);
        m_isUpdating = 1;
        CSwdlMostTransfers &transfers = m_transfers;
        transfers.m_upload = new CSwdlMostUpload(flashDirectory().text(), displayFile(), CHBString(s_noName), CHBString(s_noName), 0, CHBString(s_displayUnit));
        int device = displayDevice();
        transfers.m_download = new CSwdlMostDownload(transfers.m_upload, device);
        startDisplay();
    } else if (m_isUpdating == 1) {
        printf(s_done);
        stopDisplay();
        m_isUpdating = 0;
        updateFinished();
        m_file.removeExisting(CASWDLString(displayFile()));
    }
}
