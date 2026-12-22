/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN7CHBListIxE6resizeEiRKx=0x087d1cac _ZN7CHBListIxEaSERKS0_=0x0887d848 _ZN7CHBListIxEixEi=0x08788888 _ZN7CHBListIxE6removeEii=0x087889a4 */

#include "CVCardExchangePresCtrl.h"

extern const CHBTraceInfo traceExportNextEntry __asm__("d_09d001b0");
extern const char mountReadOnlyText[] __asm__("s_09690ae0");
extern const char remountReadOnlyText[] __asm__("s_09690af4");
extern const CHBTraceInfo traceOpenExportFile __asm__("d_09d001a4");
extern const char numberText[] __asm__("s_09690b3c");
extern const char vcardExtension[] __asm__("s_09690980");
extern const char tryFileNameText[] __asm__("s_09690b44");
extern const char fileExistsText[] __asm__("s_09690b60");
extern const char giveUpText[] __asm__("s_09690be4");
extern const char useFileNameText[] __asm__("s_09690b74");
extern const char openFileFailedText[] __asm__("s_09690b90");
extern const char addingAdbFullText[] __asm__("s_09690bb0");
extern const char addingMediaRemovedText[] __asm__("s_09690bc8");
extern const CHBTraceInfo traceStartExport __asm__("d_09d0018c");
extern const char mountReadWriteText[] __asm__("s_09690c08");
extern const char remountReadWriteText[] __asm__("s_09690c1c");
extern const char selectCandidatesText[] __asm__("s_09690c2c");

extern const CHBString emptyString __asm__("d_09a6b4c0");

template <> CHBList<long long> &CHBList<long long>::operator=(const CHBList<long long> &other);
template <> long long &CHBList<long long>::operator[](int i);
template <> void CHBList<long long>::resize(int n, const long long &fill);
template <> void CHBList<long long>::remove(int first, int last);

extern "C" {
int *__get_errno_ptr() __asm__("FUN_0804acc0");
int system(const char *command) __asm__("FUN_08049bcc");
int hbUnlink(const char *path) __asm__("FUN_0804b1e4");
int mkdir(const char *path, int mode) __asm__("FUN_0804d110");
char *hbStrncpy(char *target, const char *source, unsigned size) __asm__("FUN_0804b1ac");
}

#define errno (*__get_errno_ptr())

enum {
    ENOSPC = 28
};

int openFile(const char *path) __asm__("FUN_088a1aac");
int createFile(const char *path) __asm__("FUN_088a1a68");
int closeFile(int file) __asm__("FUN_088a1ae8");
int storageIndex(int storage) __asm__("FUN_088a14ec");

void CVCardExchangePresCtrl::exportNextEntry()
{
    CHBTrace trace(&traceExportNextEntry);
    if (m_exportIds.count() == 0 || hasStatus(m_exportStatus, STATUS_MEDIA_REMOVED) ||
        hasStatus(m_exportStatus, STATUS_ADB_FULL)) {
        if (m_format == 1) {
            closeFile(m_file);
            if (hasStatus(m_exportStatus, STATUS_ADB_FULL))
                hbUnlink(m_fileName.c_str());
        }
        CHBString command;
        int index = storageIndex(m_destination);
        command.format(mountReadOnlyText, m_deviceNames[index].c_str(), m_devicePaths[index].c_str());
        trace.info(remountReadOnlyText, command.c_str());
        system(command.c_str());
        unsigned failed = m_exportTotal - m_exportCount;
        failed = failed >= 0 ? failed : 0;
        responseExportVCardResult(0, m_exportCount, failed, m_exportStatus);
        if (m_exportCount != 0) {
            int &state = storageState(m_destination);
            if (state == 3)
                state = 1;
        }
    } else {
        m_entry.setId(m_exportIds[0]);
        m_exportIds.remove(0, 0);
        m_commandHandler->getEntry(m_entry);
    }
}

int CVCardExchangePresCtrl::openExportFile(const CHBString &name, const CHBString &suffix)
{
    CHBTrace trace(&traceOpenExportFile);
    CHBString path;
    joinPath(*m_mountPaths.valueAt(m_mountPaths.find(m_destination)), name, path);
    CHBString fileName;
    CHBString number;
    unsigned i = 1;
    char buffer[512];
    while (true) {
        fileName = path;
        if (i > 1) {
            number.format(numberText, i);
            fileName += number;
        }
        fileName += suffix;
        fileName += vcardExtension;
        hbStrncpy(buffer, fileName.c_str(), sizeof(buffer));
        replaceIllegalCharacters(buffer, '_');
        trace.info(tryFileNameText, buffer);
        int file = openFile(buffer);
        if (file == -1)
            break;
        closeFile(file);
        trace.info(fileExistsText);
        if (i > 999) {
            trace.error(giveUpText);
            m_exportStatus |= 1 << STATUS_NOT_POSSIBLE;
            m_file = -1;
            return false;
        }
        i++;
    }
    trace.info(useFileNameText, buffer);
    m_file = createFile(buffer);
    m_fileName = buffer;
    int error = errno;
    if (m_file == -1) {
        trace.error(openFileFailedText, buffer, error);
        if (error == ENOSPC) {
            trace.info(addingAdbFullText);
            m_exportStatus |= 1 << STATUS_ADB_FULL;
        } else {
            trace.info(addingMediaRemovedText);
            m_exportStatus |= 1 << STATUS_MEDIA_REMOVED;
        }
        return false;
    }
    return true;
}

void CVCardExchangePresCtrl::startExport()
{
    CHBTrace trace(&traceStartExport);
    CHBString command;
    int index = storageIndex(m_destination);
    command.format(mountReadWriteText, m_deviceNames[index].c_str(), m_devicePaths[index].c_str());
    trace.info(remountReadWriteText, command.c_str());
    system(command.c_str());
    m_exportCount = 0;
    m_exportTotal = m_exportIds.count();
    m_exportStatus = 0;
    mkdir(m_mountPaths.valueAt(m_mountPaths.find(m_destination))->c_str(), 0666);
    if (m_format == 1) {
        int opened = openExportFile(activeProfileName(), emptyString);
        if (!opened) {
            unsigned failed = m_exportTotal - m_exportCount;
            failed = failed >= 0 ? failed : 0;
            responseExportVCardResult(0, m_exportCount, failed, m_exportStatus);
            return;
        }
    }
    exportNextEntry();
}

void CVCardExchangePresCtrl::exportVCard(const int &destination, const CHBString &, const int &format,
                                         const int &listMode, const CHBList<long long> &ids)
{
    m_exportIds = ids;
    m_destination = destination;
    m_format = format;
    switch (destination) {
    case VIEW_BLUETOOTH:
        responseExportVCardResult(1, 0, 0, 1 << STATUS_NOT_POSSIBLE);
        break;
    case VIEW_USB:
    case VIEW_SD_CARD_LEFT:
    case VIEW_SD_CARD_RIGHT:
        switch (listMode) {
        case LIST_MODE_ALL:
            m_exportIds.resize(0, 0);
        case LIST_MODE_UNSELECTED:
            m_candidateView = m_dms->createView(this, selectCandidatesText, 0, -1, 0, 0, 0, -1);
            break;
        default:
            startExport();
            break;
        }
        break;
    }
}
