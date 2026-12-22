/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1ERKS_=0x08609b84 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN18CAGetFFSDataTargetC1Ev=0x086e6200 _ZN18CAGetFFSDataTargetD1Ev=0x086e6554 _ZN20CAWriteFFSDataTargetC1Ev=0x086e4808 _ZN20CAWriteFFSDataTargetD1Ev=0x086e5bfc _ZN26CASWDLFileCopyEventCreatorC1Ei=0x0864c374 _ZN26CASWDLFileCopyEventCreatorD1Ev=0x0864c33c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CASWDLFileCopyThread.h"
#include "CASWDLFileCopyEvent.h"

extern const CHBTraceInfo traceFileCopyThread __asm__("d_09ce3610");
extern const char sDIOCopyFinished[] __asm__("s_095b0784");
extern const char sDIOPostCheckFinished[] __asm__("s_095b0798");
extern const char sSourceFileDoesnTExist[] __asm__("s_095b0518");
extern const char sSourceFile[] __asm__("s_095afd3c");
extern const char sSWDLTmp[] __asm__("s_095b0390");
extern const char sEmpty[] __asm__("s_095b07b0");
extern const char sShortcutForEmptyFileCloseFilesAnd[] __asm__("s_095b07b4");

int closeFile(int file) __asm__("FUN_086e8aac");

int CASWDLFileCopyThread::execute()
{
    CHBTrace trace(&traceFileCopyThread);
    if (m_copy->m_finished) {
        if (!m_copy->m_doneRaised)
            m_copy->m_done.raise();
        return 500;
    }
    if (*m_failed) {
        m_started = 0;
        m_checking = 0;
        m_copying = 0;
        m_copy->stop(0);
        return 200;
    }
    if (*m_stopped) {
        m_copy->stop(0);
        return 500;
    }
    if (m_copying) {
        if (m_copy->m_pending <= 0 && m_copy->m_targetFile == -1) {
            trace.info(sDIOCopyFinished);
            m_copying = 0;
            if (m_infos[m_index].m_checkMode == 3) {
                m_checking = 1;
                m_copy->startPostCheck();
            } else {
                fileCopied();
            }
        } else {
            m_copy->copyBlocks();
        }
        return 0;
    }
    if (m_checking) {
        if (m_copy->m_pending <= 0 && m_copy->m_sourceFile == -1) {
            trace.info(sDIOPostCheckFinished);
            m_copy->m_fileFinished = 1;
            fileCopied();
            m_checking = 0;
        } else {
            m_copy->copyBlocks();
        }
        return 0;
    }
    if (nextFile()) {
        m_copy->m_resumeOffset = 0;
        if (m_resumed)
            m_copy->m_resumeOffset = m_copy->m_offset;
        else
            m_copy->m_offset = 0;
        CAGetFFSDataTarget source;
        if (!source.exists(m_source, 1)) {
            trace.error(sSourceFileDoesnTExist, m_source.c_str());
            reportError(142, m_infos[m_index], m_source);
            return 0;
        }
        CSwdlString path = m_source.substr(m_sourceRoot.length());
        if (path.at(0) != '/')
            hbAssertFailed(218, sSourceFile);
        CSwdlString target = m_targetRoot + CSwdlString(sSWDLTmp) + (m_isSingleFile ? CSwdlString(sEmpty) : path);
        CAWriteFFSDataTarget file;
        file.makeDirectories(target);
        m_copy->m_source = m_source.toHBString();
        m_copy->m_target = target.toHBString();
        m_copy->openFiles();
        if (m_copy->m_size == 0) {
            trace.info(sShortcutForEmptyFileCloseFilesAnd);
            closeFile(m_copy->m_sourceFile);
            m_copy->m_sourceFile = -1;
            closeFile(m_copy->m_targetFile);
            m_copy->m_targetFile = -1;
            fileCopied();
        } else {
            if (!m_started) {
                m_copy->m_start.raise();
                m_started = 1;
            }
            m_copying = 1;
        }
        return 0;
    }
    if (!*m_failed) {
        if (!m_copy->m_doneRaised) {
            m_copy->m_finished = 1;
            m_copy->stop(0);
            m_copy->m_done.raise();
            m_copy->m_doneRaised = 1;
            CASWDLFileCopyEventCreator(CASWDLFileCopyEvent::Finished).event()->send();
        }
        return 500;
    }
    return 200;
}
