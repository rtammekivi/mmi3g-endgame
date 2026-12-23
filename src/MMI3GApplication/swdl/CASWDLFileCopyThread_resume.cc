/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN18CAGetFFSDataTargetC1Ev=0x086e6200 _ZN18CAGetFFSDataTargetD1Ev=0x086e6554 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CASWDLFileCopyThread.h"

extern const CHBTraceInfo traceFileCopyThread __asm__("d_09ce3610");
extern const char sSlash[] __asm__("s_095afd58");
extern const char sNotADirectory[] __asm__("s_095b03c8");
extern const char sFillTodoFiles[] __asm__("s_095b03f8");
extern const char sEntry[] __asm__("s_095b0428");
extern const char sUnknown[] __asm__("s_095b0458");
extern const char sUnknownEntry[] __asm__("s_095b045c");
extern const char sFile[] __asm__("s_095b0474");
extern const char sTodoFile[] __asm__("s_095b047c");
extern const char sDirectory[] __asm__("s_095b0498");
extern const char sTodoDirectory[] __asm__("s_095b049c");

int CASWDLFileCopyThread::fillTodoFilesForResume(const CSwdlString &directory, const CASWDLFileCopyInfo &info)
{
    CHBTrace trace(&traceFileCopyThread);
    CAGetFFSDataTarget source;
    if (!source.isDirectory(directory, 0)) {
        trace.error(sNotADirectory, directory.c_str());
        reportError(167, info, directory);
        return 0;
    }
    source.openDirectory(directory);
    int isCurrent = isInDirectory(directory);
    CSwdlString name;
    CSwdlString type;
    CSwdlString parent = parentDirectory(m_source);
    if (trace.isEnabled(64))
        trace.debug(sFillTodoFiles, directory.c_str(), isCurrent, m_source.c_str(), parent.c_str());
    while (source.readDirectory(name, type)) {
        CSwdlString path = directory + CSwdlString(sSlash) + name;
        path = withoutDoubleSlashes(path);
        if (trace.isEnabled(64))
            trace.debug(sEntry, path.c_str(), type.c_str());
        if (type == sUnknown) {
            trace.error(sUnknownEntry, name.c_str());
        } else if (isCurrent && type == sFile && isLaterFile(path)) {
            if (trace.isEnabled(64))
                trace.debug(sTodoFile, path.c_str());
            m_todoFiles.append(path);
        } else if (type == sDirectory) {
            if (isLaterDirectory(path) || (path.startsWith(parent, 0) && path != parent)) {
                if (trace.isEnabled(64))
                    trace.debug(sTodoDirectory, path.c_str());
                m_todoDirectories.append(path);
            } else if (!fillTodoFilesForResume(path, info)) {
                return 0;
            }
        }
    }
    return 1;
}
