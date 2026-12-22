/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znaj=0x0807e760 _ZTV20CVCardCommandHandler=0x09692080 _ZN24CVCardCommandHandlerBaseD2Ev=0x088833b0 _ZN20CVCardCommandHandlerD0Ev=0x088a9790 _ZN20CVCardCommandHandlerD1Ev=0x088a96e4 _ZN7CHBListIP17CAddressbookEntryEixEi=0x088a2400 _ZN7CHBListIP17CAddressbookEntryE6resizeEiRKS1_=0x088a9e10 _ZN7CHBListIP17CAddressbookEntryE7squeezeEv=0x088a9d38 _Z10hbListCopyIP17CAddressbookEntryEvPT_PKS2_i=0x088a8630 _ZN20CVCardCommandHandler18ansSetUSBFileNamesEi=0x088a9978 _ZN20CVCardCommandHandler25ansSetSdCardLeftFileNamesEi=0x088a99fc _ZN20CVCardCommandHandler26ansSetSdCardRightFileNamesEi=0x088a9a80 */

#include "CVCardExchangePresCtrl.h"

extern const CHBTraceInfo traceSetUSBFileNames __asm__("d_09d00304");
extern const char usbRemovedText[] __asm__("s_0969209c");
extern const char usbFailedText[] __asm__("s_096920d0");
extern const CHBTraceInfo traceSetSdCardLeftFileNames __asm__("d_09d002f8");
extern const char sdCardLeftRemovedText[] __asm__("s_096920fc");
extern const char sdCardLeftFailedText[] __asm__("s_09692134");
extern const CHBTraceInfo traceSetSdCardRightFileNames __asm__("d_09d002ec");
extern const char sdCardRightRemovedText[] __asm__("s_09692164");
extern const char sdCardRightFailedText[] __asm__("s_0969219c");
extern const CHBTraceInfo traceGetEntry __asm__("d_09d002e0");
extern const char writtenText[] __asm__("s_096921cc");
extern const char writeFailedText[] __asm__("s_096921f0");
extern const char getFailedText[] __asm__("s_09692210");

template <> CAddressbookEntry *&CHBList<CAddressbookEntry *>::operator[](int i);
template <> void CHBList<CAddressbookEntry *>::resize(int n, CAddressbookEntry *const &fill);
template <> void hbListCopy(CAddressbookEntry **dst, CAddressbookEntry *const *src, int n);

extern "C" {
int *__get_errno_ptr() __asm__("FUN_0804acc0");
int hbUnlink(const char *path) __asm__("FUN_0804b1e4");
}

#define errno (*__get_errno_ptr())

enum {
    ENOSPC = 28
};

int closeFile(int file) __asm__("FUN_088a1ae8");
unsigned writeFile(int file, const char *data, unsigned size) __asm__("FUN_088a1d10");
void writeVCard(const CAddressbookEntry &entry, CHBString &text) __asm__("FUN_088a75f0");

void CVCardCommandHandler::ansImportEntriesFromOadb(int ok)
{
    if (ok)
        m_presCtrl->responseImportVCardResult(0, 0, 0, 0);
    else
        m_presCtrl->responseImportVCardResult(1, 0, 0, 0);
}

CVCardCommandHandler::~CVCardCommandHandler()
{
    delete m_deleteFileNames;
    m_deleteFileNames = 0;
    delete m_setUSBFileNames;
    m_setUSBFileNames = 0;
    delete m_setSdCardLeftFileNames;
    m_setSdCardLeftFileNames = 0;
    delete m_setSdCardRightFileNames;
    m_setSdCardRightFileNames = 0;
    delete m_importFromOadb;
    m_importFromOadb = 0;
    delete m_moveFromBtInbox;
    m_moveFromBtInbox = 0;
    delete m_importFromVector;
    m_importFromVector = 0;
    delete m_getEntry;
    m_getEntry = 0;
}

void CVCardCommandHandler::ansSetUSBFileNames(int ok)
{
    CHBTrace trace(&traceSetUSBFileNames);
    m_presCtrl->m_usbState = 3;
    m_presCtrl->refresh(STORAGE_USB);
    if (ok) {
        if (m_presCtrl->m_usbPath.length() == 0)
            trace.info(usbRemovedText);
    } else {
        trace.error(usbFailedText);
    }
}

void CVCardCommandHandler::ansSetSdCardLeftFileNames(int ok)
{
    CHBTrace trace(&traceSetSdCardLeftFileNames);
    m_presCtrl->m_sdCardLeftState = 3;
    m_presCtrl->refresh(STORAGE_SD_CARD_LEFT);
    if (ok) {
        if (m_presCtrl->m_sdCardLeftPath.length() == 0)
            trace.info(sdCardLeftRemovedText);
    } else {
        trace.error(sdCardLeftFailedText);
    }
}

void CVCardCommandHandler::ansSetSdCardRightFileNames(int ok)
{
    CHBTrace trace(&traceSetSdCardRightFileNames);
    m_presCtrl->m_sdCardRightState = 3;
    m_presCtrl->refresh(STORAGE_SD_CARD_RIGHT);
    if (ok) {
        if (m_presCtrl->m_sdCardRightPath.length() == 0)
            trace.info(sdCardRightRemovedText);
    } else {
        trace.error(sdCardRightFailedText);
    }
}

void CVCardCommandHandler::ansGetEntry(int error)
{
    CHBTrace trace(&traceGetEntry);
    if (error == 0) {
        int ok = 1;
        if (m_presCtrl->m_format == 0) {
            ok = ok && m_presCtrl->openExportFile(m_presCtrl->fileNameOf(m_presCtrl->m_entry),
                                                  m_presCtrl->fileSuffixOf(m_presCtrl->m_entry));
        }
        if (ok) {
            CHBString text;
            writeVCard(m_presCtrl->m_entry, text);
            int length = text.size();
            int written = writeFile(m_presCtrl->m_file, text.c_str(), length);
            int writeError = errno;
            trace.info(writtenText, length, written);
            if (length != written) {
                trace.error(writeFailedText, writeError);
                ok = 0;
                if (writeError == ENOSPC)
                    m_presCtrl->m_exportStatus |= 1 << STATUS_ADB_FULL;
                else
                    m_presCtrl->m_exportStatus |= 1 << STATUS_MEDIA_REMOVED;
            }
        }
        if (ok)
            m_presCtrl->m_exportCount++;
        if (m_presCtrl->m_file != -1 && m_presCtrl->m_format == 0) {
            closeFile(m_presCtrl->m_file);
            if (hasStatus(m_presCtrl->m_exportStatus, STATUS_ADB_FULL))
                hbUnlink(m_presCtrl->m_fileName.c_str());
        }
    } else {
        trace.error(getFailedText);
    }
    m_presCtrl->exportNextEntry();
}

void CVCardCommandHandler::ansImportEntriesFromVector(int ok, int imported)
{
    for (int i = 0; i < m_presCtrl->m_entries.count(); i++)
        delete m_presCtrl->m_entries[i];
    m_presCtrl->m_entries.resize(0, 0);
    m_presCtrl->m_entries.squeeze();
    if (ok) {
        int failed = m_presCtrl->m_importTotal - imported;
        failed = failed >= 0 ? failed : 0;
        m_presCtrl->responseImportVCardResult(imported == 0, imported, failed,
                                              m_presCtrl->m_importStatus);
    } else {
        m_presCtrl->responseImportVCardResult(1, 0, 0, 0);
    }
}
