/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CGMmeRipRequestnwEj=0x0807e738 _ZN15CGMmeRipRequestC1EiRK9CHBStringyy=0x083e81a4 _ZN15CGMmeRipRequestC1Eyi=0x083e81ec _ZN15CGMmeRipRequestC1EiRK9CHBStringS2_yy=0x083e821c _ZN15CGMmeRipRequestC1ERK9CHBStringyi=0x083e8270 _ZN15CGMmeRipRequestC1EiRK9CHBStringiyy=0x083e8304 _ZN15CGMmeRipRequestC1Eyii=0x083e8388 */
#include "CGMmeRipImpl.h"
#include "CGMmeRipIf.h"

extern const CHBTraceInfo traceRequest __asm__("d_09cda754");
extern const CHBTraceInfo traceDestination __asm__("d_09cda748");
extern const CHBTraceInfo traceProgress __asm__("d_09cda73c");
extern const CHBTraceInfo traceError __asm__("d_09cda730");
extern const CHBTraceInfo traceEvent __asm__("d_09cda724");
extern const char sSetDestinationById[] __asm__("s_094fc548");
extern const char sSetDestinationByName[] __asm__("s_094fc590");
extern const char sRipSingleFile[] __asm__("s_094fc61c");
extern const char sRipTrackSession[] __asm__("s_094fc6b0");
extern const char sAbortRipMultipleFiles[] __asm__("s_094fc74c");
extern const char sSetFileNameTemplate[] __asm__("s_094fc7c8");
extern const char sMoveFile[] __asm__("s_094fc7fc");
extern const char sDeleteMultipleFiles[] __asm__("s_094fc850");
extern const char sTrue[] __asm__("s_094fc884");
extern const char sFalse[] __asm__("s_094fc88c");
extern const char sDeleteFolder[] __asm__("s_094fc894");
extern const char sProgress[] __asm__("s_094fc958");
extern const char sDestination[] __asm__("s_094fc9f0");
extern const char sError[] __asm__("s_094fcab4");
extern const char sRipEvent[] __asm__("s_094fcaf0");

void CGMmeRipIf::setDestinationById(const unsigned long long &folderId, const int &folderMode)
{
    CHBTrace trace(&traceRequest);
    trace.info(sSetDestinationById, folderId, ripFolderModeName(folderMode));
    m_impl->addRequest(new CGMmeRipRequest(folderId, folderMode));
}

void CGMmeRipIf::setDestinationByName(const unsigned long long &mediaId, const CHBString &folderName,
                                      const int &folderMode)
{
    CHBTrace trace(&traceRequest);
    trace.info(sSetDestinationByName, mediaId, folderName.c_str(), ripFolderModeName(folderMode));
    m_impl->addRequest(new CGMmeRipRequest(RIPREQUESTTYPE_SET_DEST_BY_NAME, folderName, mediaId, (unsigned)folderMode));
}

void CGMmeRipIf::ripSingleFile(const unsigned long long &fileId, const CHBString &filename, const int &startMode)
{
    CHBTrace trace(&traceRequest);
    trace.info(sRipSingleFile, fileId, filename.c_str(), ripStartModeName(startMode));
    m_impl->addRequest(new CGMmeRipRequest(filename, fileId, startMode));
}

void CGMmeRipIf::ripTrackSession(const unsigned long long &sessionId, const int &startMode)
{
    CHBTrace trace(&traceRequest);
    trace.info(sRipTrackSession, sessionId, ripStartModeName(startMode));
}

void CGMmeRipIf::abortRipMultipleFiles(const CHBString &files)
{
    CHBTrace trace(&traceRequest);
    trace.info(sAbortRipMultipleFiles, files.c_str());
    m_impl->addRequest(new CGMmeRipRequest(RIPREQUESTTYPE_ABORT_MULTIPLE, files, 0, 0));
}

void CGMmeRipIf::setFileNameTemplate(const CHBString &nameTemplate, const CHBString &replacement)
{
    CHBTrace trace(&traceRequest);
    trace.info(sSetFileNameTemplate, nameTemplate.c_str(), replacement.c_str());
    m_impl->addRequest(new CGMmeRipRequest(RIPREQUESTTYPE_SET_TEMPLATE, nameTemplate, replacement, 0, 0));
}

void CGMmeRipIf::moveFile(const unsigned long long &fileId, const CHBString &destination)
{
    CHBTrace trace(&traceRequest);
    trace.info(sMoveFile, fileId, destination.c_str());
    m_impl->addRequest(new CGMmeRipRequest(RIPREQUESTTYPE_MOVE_FILE, destination, fileId, 0));
}

void CGMmeRipIf::deleteMultipleFiles(const CHBString &files, const int &deleteMode)
{
    CHBTrace trace(&traceRequest);
    trace.info(sDeleteMultipleFiles, files.c_str(), ripDeleteModeName(deleteMode));
    m_impl->addRequest(new CGMmeRipRequest(RIPREQUESTTYPE_DELETE_MULTIPLE_FILES, files, deleteMode, 0, 0));
}

void CGMmeRipIf::deleteFolder(const unsigned long long &folderId, const int &recursive, const int &recursiveMode,
                              const int &deleteMode)
{
    CHBTrace trace(&traceRequest);
    trace.info(sDeleteFolder, folderId, recursive == 1 ? sTrue : sFalse, ripRecursiveModeName(recursiveMode),
               ripDeleteModeName(deleteMode));
    int mode = 0;
    if (recursive)
        mode = recursiveMode;
    m_impl->addRequest(new CGMmeRipRequest(folderId, mode, deleteMode));
}

void CGMmeRipIf::updateProgress(const CRipProgress &progress)
{
    CHBTrace trace(&traceProgress);
    trace.info(sProgress, progress.m_copyId, progress.m_sourceFileId, progress.m_destinationFileId,
               progress.m_timePos, progress.m_duration, progress.m_bytePos, progress.m_totalBytes,
               progress.m_percent);
    onProgress(progress);
}

void CGMmeRipIf::updateDestination(const CRipDestination &destination)
{
    CHBTrace trace(&traceDestination);
    trace.info(sDestination, destination.m_mediaId, destination.m_folderId, destination.m_folderName.c_str(),
               ripFolderModeName(destination.m_folderMode));
    onDestination(destination);
}

void CGMmeRipIf::notifyError(const int &type, const int &reason, const CRipError &error)
{
    CHBTrace trace(&traceError);
    trace.warning(sError, errorTypeName(type), errorReasonName(reason), error.m_copyId, error.m_mediaId);
    onError(type, reason, error);
}

void CGMmeRipIf::notifyRipEvent(const int &type, const CRipEvent &event)
{
    CHBTrace trace(&traceEvent);
    trace.info(sRipEvent, ripEventName(type), event.m_sourceFileId, event.m_destinationFileId, event.m_copyId);
    onRipEvent(type, event);
}
