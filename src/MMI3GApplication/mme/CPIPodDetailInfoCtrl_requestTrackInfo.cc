/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CPFolderPathC1Ev=0x08774414 _ZN12CPFolderPathD1Ev=0x08776d68 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CPIPodPlayerPresCtrl.h"

extern const CHBTraceInfo traceRequestTrackInfo __asm__("d_09cf89e0");
extern const char msgNotInFolder[] __asm__("s_095f4800");
extern const char pathSeparator[] __asm__("s_095f485c");
extern const char playbackSongQuery[] __asm__("s_095f4860");
extern const char msgNoPath[] __asm__("s_095f487c");

void CPIPodDetailInfoCtrl::requestTrackInfo(const unsigned long long &id)
{
    CHBTrace trace(&traceRequestTrackInfo);
    CPFolderPath path;
    CHBString folderName;
    CHBString title;
    CHBString fileName;
    CHBString query;
    int index;
    int kind;
    int folder;
    int pathFolder;
    m_data.mapper().split((const long long &)id, kind, folder, index);
    bool found = false;
    if (m_list.browsePath().count() > 0) {
        m_data.mapper().split(m_list.browsePath().last().m_id, kind, index, pathFolder);
        if (folder == pathFolder) {
            path = m_list.browsePath();
            found = true;
        }
    }
    if (!found && m_list.playbackPath().count() > 0) {
        m_data.mapper().split(m_list.playbackPath().last().m_id, kind, index, pathFolder);
        if (folder == pathFolder) {
            path = m_list.playbackPath();
            found = true;
        }
    }
    if (!found) {
        trace.error(msgNotInFolder, id);
        return;
    }
    m_list.getFileNames((const long long &)id, fileName, title);
    getFolderPathName(path, folderName);
    query = folderName + CHBString(pathSeparator) + fileName;
    if (path.count() > 0) {
        if (m_list.playbackPath().count() > 0) {
            if (((const CPFolderPath &)path).last().m_id == m_list.playbackPath().last().m_id)
                query.format(playbackSongQuery, entryOffset(id));
        }
        unsigned long long mediumID = m_data.mediumID();
        m_detailInfo.requestDetailInfo(id, path.m_count, query, mediumID, 1);
    } else {
        trace.error(msgNoPath, id);
        m_data.m_responses->responseError(0x80000001);
    }
}
