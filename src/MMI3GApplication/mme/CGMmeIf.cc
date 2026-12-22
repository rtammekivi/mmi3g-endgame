/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGMmeIf.h"

extern const CHBTraceInfo traceRequest __asm__("d_09cdaaac");
extern const CHBTraceInfo traceSyncState __asm__("d_09cdaa94");
extern const CHBTraceInfo traceError __asm__("d_09cdaa88");
extern const CHBTraceInfo traceEvent __asm__("d_09cdaa7c");
extern const char sResyncMediaStore[] __asm__("s_094fe250");
extern const char sCreateUserPlayList[] __asm__("s_094fe348");
extern const char sSyncDirected[] __asm__("s_094fe410");
extern const char sTrue[] __asm__("s_094fe484");
extern const char sFalse[] __asm__("s_094fe48c");
extern const char sShutdown[] __asm__("s_094fe494");
extern const char sSyncFile[] __asm__("s_094fe4e4");
extern const char sError[] __asm__("s_094fe5ec");
extern const char sMediaStoreEvent[] __asm__("s_094fe61c");
extern const char sSyncFolderData[] __asm__("s_094fe6b4");
extern const char sSyncStateSize[] __asm__("s_094fe71c");
extern const char sSyncStateEntry[] __asm__("s_094fe738");

void CGMmeIf::resyncMediaStore(const unsigned long long &mediaId, const int &options,
                               const unsigned long long &folderId)
{
    CHBTrace trace(&traceRequest);
    trace.info(sResyncMediaStore, mediaId, options, folderId);
    m_impl->resyncMediaStore(mediaId, options, folderId);
}

void CGMmeIf::createUserPlayList(const CHBString &name, const unsigned long long &mediaId)
{
    CHBTrace trace(&traceRequest);
    trace.info(sCreateUserPlayList, name.c_str(), mediaId);
    m_impl->createUserPlayList(name, mediaId);
}

void CGMmeIf::syncDirected(const unsigned long long &mediaId, const CHBString &path, const int &options)
{
    CHBTrace trace(&traceRequest);
    trace.info(sSyncDirected, mediaId, path.c_str(), options);
    m_impl->syncDirected(mediaId, path, options);
}

void CGMmeIf::shutdown(const int &restart)
{
    CHBTrace trace(&traceRequest);
    trace.info(sShutdown, restart ? sTrue : sFalse);
    m_impl->shutdown(restart);
}

void CGMmeIf::syncFile(const unsigned long long &oldFileId, const unsigned long long &mediaId,
                       const CHBString &filename)
{
    CHBTrace trace(&traceRequest);
    trace.info(sSyncFile, oldFileId, mediaId, filename.c_str());
    m_impl->syncFile(oldFileId, mediaId, filename);
}

void CGMmeIf::notifyError(const int &type, const int &reason, const unsigned long long &data)
{
    CHBTrace trace(&traceError);
    trace.warning(sError, errorTypeName(type), errorReasonName(reason), data);
    onError(type, reason, data);
}

void CGMmeIf::notifyMediaStoreEvent(const int &event, const unsigned long long &mediaId, const int &syncId,
                                    const int &slotType, const int &storageType, const CMediaStoreChange &change)
{
    CHBTrace trace(&traceEvent);
    trace.info(sMediaStoreEvent, mediaStoreEventName(event), mediaId, syncId, slotTypeName(slotType),
               storageTypeName(storageType), change.m_fileId, change.m_addedFiles, change.m_addedFolders,
               change.m_flags, change.m_timestamp);
    onMediaStoreEvent(event, mediaId, syncId, slotType, storageType, change);
}

void CGMmeIf::notifySyncFolderData(const int &event, const unsigned long long &mediaId,
                                   const unsigned long long &folderId, const int &pass, const int &files,
                                   const int &folders)
{
    CHBTrace trace(&traceEvent);
    trace.info(sSyncFolderData, syncFolderDataEventName(event), mediaId, folderId, pass, files, folders);
    onSyncFolderData(event, mediaId, folderId, pass, files, folders);
}

void CGMmeIf::setSyncState(const CSyncStateList &states)
{
    CHBTrace trace(&traceSyncState);
    trace.info(sSyncStateSize, states.count());
    if (trace.isEnabled(8)) {
        for (int i = 0; i < states.count(); i++) {
            const CSyncStateEntry &entry = states[i];
            trace.info(sSyncStateEntry, i, entry.m_mediaId, entry.m_passesDone, entry.m_currentPass,
                       entry.m_passesToDo, entry.m_syncId);
        }
    }
    onSyncState(states);
}
