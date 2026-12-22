/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CPIPodPlayerPresCtrl.h"

extern const CHBTraceInfo traceDeviceReady __asm__("d_09cf87e8");
extern const CHBString sRootPath __asm__("d_09a6b4c0");
extern const char sPathPart[] __asm__("s_095f1de8");
extern const char sPlaybackFolder[] __asm__("s_095f1df4");
extern const char sEmptyFolder[] __asm__("s_095f1e60");
extern const char sReadyFirstTrack[] __asm__("s_095f1e9c");
extern const char sReadyLastMode[] __asm__("s_095f1ee4");

enum { START_FIRST_TRACK = 1 };
enum { MODEL_TITLE_INFO = 0xc0000006 };

void CPIPodPlayerPresCtrl::setDeviceReady(const long long &entryID, int, const CHBString &fileName, const CPFolderPath &path,
                                          const long long &entryCount)
{
    CHBTrace trace(&traceDeviceReady);
    if (path.count() > 0) {
        CHBString pathName(sRootPath);
        CHBString part;
        for (int i = 0; i < path.count(); i++) {
            const long long &id = const_cast<CPFolderPath &>(path)[i].m_id;
            part.format(sPathPart, id);
            pathName.append(part + const_cast<CPFolderPath &>(path)[i].m_name);
        }
        if (trace.isEnabled(64))
            trace.debug(sPlaybackFolder, pathName.c_str(), path.count(), entryCount, entryID, m_iPod.deviceName().c_str());
    } else {
        trace.error(sEmptyFolder);
        return;
    }
    m_entryID = entryID;
    m_folderName = m_iPod.deviceName();
    m_model->notifyChanged(MODEL_TITLE_INFO);
    setPlaybackFolder(path, entryCount);
    m_fileName = fileName;
    if (m_iPod.startMode() == START_FIRST_TRACK) {
        if (trace.isEnabled(64))
            trace.debug(sReadyFirstTrack, m_fileName.c_str(), m_folderName.c_str(), m_entryID);
        m_position = 0;
        m_tracksessions->setDeviceIsReadyForPlayback(entryID, 0, m_iPod.query(), m_fileName);
    } else {
        if (trace.isEnabled(64))
            trace.debug(sReadyLastMode, m_fileName.c_str(), m_folderName.c_str(), m_entryID);
        m_isSkipping = 2;
        m_tracksessions->setDeviceIsReadyForPlayback(entryID, 1, m_iPod.query(), m_fileName);
    }
    updatePlaybackMode();
}
