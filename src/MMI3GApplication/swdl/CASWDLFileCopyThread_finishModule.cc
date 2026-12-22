/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN12CSwdlTextCrcC1Ei=0x086c4c4c _ZN12CSwdlTextCrcD1Ev=0x086c4c74 _ZN18CAGetFFSDataTargetC1Ev=0x086e6200 _ZN18CAGetFFSDataTargetD1Ev=0x086e6554 _ZN20CAWriteFFSDataTargetC1Ev=0x086e4808 _ZN20CAWriteFFSDataTargetD1Ev=0x086e5bfc _ZN26CASWDLFileCopyEventCreatorC1Ei=0x0864c374 _ZN26CASWDLFileCopyEventCreatorD1Ev=0x0864c33c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CASWDLFileCopyThread.h"
#include "CASWDLFileCopyEvent.h"

extern const CHBTraceInfo traceFileCopyThread __asm__("d_09ce3610");
extern const char sSWDLVersionTxt[] __asm__("s_095b0128");
extern const char sOpenVersionFile[] __asm__("s_095b0300");
extern const char sNewline[] __asm__("s_095afd60");
extern const char sWritingVersionFileFailed[] __asm__("s_095b0318");
extern const char sWritingCompatibilityFileFailed[] __asm__("s_095b0338");
extern const char sEmptyDir2[] __asm__("s_095b0360");
extern const char sAndRemovedDir2[] __asm__("s_095b0374");
extern const char sTemporary[] __asm__("s_095b0390");
extern const char sRemoveFile[] __asm__("s_095b039c");
extern const char sAndRemovedFile[] __asm__("s_095b03b0");
extern const char sSWDLCheckPointTxtZ[] __asm__("s_095afda0");
extern const char sSWDLCheckPointCrcTxtZ[] __asm__("s_095afdd4");

int CASWDLFileCopyThread::finishModule()
{
    CHBTrace trace(&traceFileCopyThread);
    CAWriteFFSDataTarget file;
    CASWDLFileCopyInfo &info = m_infos[m_index - 1];
    CSwdlString version;
    version += info.m_version;
    CSwdlTextCrc crc(1);
    crc.update(info.m_version);
    CSwdlString crcText;
    crcText.setDecimal(0) += crc.value();
    CSwdlString name = m_targetRoot + CSwdlString(sSWDLVersionTxt);
    if (trace.isEnabled(64))
        trace.debug(sOpenVersionFile, name.c_str());
    file.makeDirectories(name);
    int failed;
    if ((failed = (!file.open(name, 1) || !file.write(version + CSwdlString(sNewline)) || !file.write(crcText)
                   || !file.close()))) {

        trace.error(sWritingVersionFileFailed, name.c_str());
        reportError(133, info, name);
        return 0;
    }
    if (!writeCompatibilityFile(info)) {
        trace.error(sWritingCompatibilityFileFailed, name.c_str());
        reportError(143, info, name);
        return 0;
    }
    CAGetFFSDataTarget source;
    if (info.m_isDirectory) {
        if (source.isDirectory(m_targetRoot, 0)) {
            if (trace.isEnabled(64))
                trace.debug(sEmptyDir2, m_targetRoot.c_str());
            file.emptyDirectory(m_targetRoot);
            file.removeDirectory(m_targetRoot);
            if (trace.isEnabled(64))
                trace.debug(sAndRemovedDir2, m_targetRoot.c_str());
        }
        int failed = file.renameDirectory(m_targetRoot + CSwdlString(sTemporary), m_targetRoot) ^ 1;
        if (failed) {
            reportError(134, info, m_targetRoot);
            return 0;
        }
    } else {
        if (trace.isEnabled(64))
            trace.debug(sRemoveFile, m_targetRoot.c_str());
        file.remove(m_targetRoot);
        if (trace.isEnabled(64))
            trace.debug(sAndRemovedFile, m_targetRoot.c_str());
        int failed = file.rename(m_targetRoot + CSwdlString(sTemporary), m_targetRoot) ^ 1;
        if (failed) {
            reportError(135, info, m_targetRoot);
            return 0;
        }
    }
    CSwdlString checkpoint = m_targetRoot + CSwdlString(sSWDLCheckPointTxtZ);
    if (source.exists(checkpoint, 0) && !file.remove(checkpoint)) {
        reportError(147, info, checkpoint);
        return 0;
    }
    checkpoint = m_targetRoot + CSwdlString(sSWDLCheckPointCrcTxtZ);
    if (source.exists(checkpoint, 0) && !file.remove(checkpoint)) {
        reportError(154, info, checkpoint);
        return 0;
    }
    if (!CASWDownloadCtrlDataContainer::instance()->fileCopyInfos()->add(info)) {
        reportError(163, info, checkpoint);
        return 0;
    }
    CASWDLFileCopyEvent *event = CASWDLFileCopyEventCreator(CASWDLFileCopyEvent::ModuleFinished).event();
    event->m_data.m_info = info;
    event->send();
    return 1;
}
