/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1ERK9CHBString=0x08609b1c _ZN11CSwdlStringC1ERKS_=0x08609b84 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN18CAGetFFSDataTargetC1Ev=0x086e6200 _ZN18CAGetFFSDataTargetD1Ev=0x086e6554 _ZN20CAWriteFFSDataTargetC1Ev=0x086e4808 _ZN20CAWriteFFSDataTargetD1Ev=0x086e5bfc _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZNK7CHBListI9CHBStringEixEi=0x0806c590 __udivsi3_i4=0x0804a33c */
#include "CASWDLFileCopyThread.h"

extern const CHBTraceInfo traceFileCopyThread __asm__("d_09ce3610");
extern const char sSlash[] __asm__("s_095afd58");
extern const char sDoubleSlash[] __asm__("s_095afd5c");
extern const char sNewline[] __asm__("s_095afd60");
extern const char sWriteToCompatibilityFileFailed[] __asm__("s_095afd64");
extern const char sSourceFile[] __asm__("s_095afd3c");
extern const char sVersionFile[] __asm__("s_095b0128");
extern const char sCompatibilityFile[] __asm__("s_095b013c");
extern const char sBackslash[] __asm__("s_095b0210");
extern const char sDeleteFileFailed[] __asm__("s_095b0214");
extern const char sDeleteFailed[] __asm__("s_095b022c");
extern const char sDeleteFileCopyInfoEntryFailed[] __asm__("s_095b0240");
extern const char sRemoveFiles[] __asm__("s_095b026c");
extern const char sDeleteFilesFailed[] __asm__("s_095b0280");
extern const char sAndRemovedFiles[] __asm__("s_095b0298");
extern const char sRemoveModule[] __asm__("s_095b02b4");
extern const char sDeleteModuleFailed[] __asm__("s_095b02cc");
extern const char sAndRemovedModule[] __asm__("s_095b02e4");

struct CSwdlFileStatus {
    int m_0[5];
    int m_size;
    int m_24[7];
    int m_blockSize;
    int m_56[4];
};

int openFile(const char *name, int mode, int flags) __asm__("FUN_086e86f4");
int closeFile(int file) __asm__("FUN_086e8aac");
int fileStatus(int file, CSwdlFileStatus *status) __asm__("FUN_086e80f8");
int isDirectIoPossible(int file, int write, int blockSize) __asm__("FUN_0864ce68");
int compareText(const char *a, const char *b) __asm__("FUN_0804c7c4");

CSwdlString CASWDLFileCopyThread::parentDirectory(const CSwdlString &path)
{
    int pos = path.lastIndexOf(CSwdlString(sSlash));
    if (pos == 0)
        return CSwdlString(sSlash);
    return path.substr(0, pos);
}

int CASWDLFileCopyThread::isInDirectory(const CSwdlString &directory)
{
    return m_source.startsWith(directory)
        && m_source.substr(directory.length() + 1).indexOf(CSwdlString(sSlash)) == -1;
}

int CASWDLFileCopyThread::isLaterDirectory(const CSwdlString &directory)
{
    return compareText(directory.c_str(), parentDirectory(m_source).c_str()) > 0;
}

CSwdlString CASWDLFileCopyThread::withoutDoubleSlashes(const CSwdlString &path)
{
    CSwdlString result(path);
    do {
        result = result.replaced(CSwdlString(sDoubleSlash), CSwdlString(sSlash));
    } while (result.indexOf(CSwdlString(sDoubleSlash)) != -1);
    return result;
}

int CASWDLFileCopyThread::writeLine(const CSwdlString &key, const CSwdlString &value, CSwdlTextCrc &crc, CADataTarget &file)
{
    CHBTrace trace(&traceFileCopyThread);
    CSwdlString line = key + value;
    crc.update(line);
    int failed = file.writeText(line + CSwdlString(sNewline)) ^ 1;
    if (failed) {
        trace.error(sWriteToCompatibilityFileFailed);
        return 0;
    }
    return 1;
}

int CASWDLFileCopyThread::isBlockAligned(const CSwdlString &source, const CSwdlString &target, int offset)
{
    int in = openFile(source.c_str(), 0, 0);
    if (in == -1)
        return 0;
    int out = openFile(target.c_str(), 2, 0);
    if (out == -1) {
        closeFile(in);
        return 0;
    }
    CSwdlFileStatus inStatus;
    CSwdlFileStatus outStatus;
    if (fileStatus(in, &inStatus) == -1 || fileStatus(out, &outStatus) == -1) {
        closeFile(in);
        closeFile(out);
        return 0;
    }
    int blockSize = inStatus.m_blockSize;
    int outBlockSize = outStatus.m_blockSize;
    int direct = isDirectIoPossible(in, 0, blockSize) && isDirectIoPossible(out, 1, outBlockSize);
    closeFile(in);
    closeFile(out);
    if (!direct)
        return 1;
    if (blockSize == 0)
        hbAssertFailed(1321, sSourceFile);
    return offset % (unsigned)blockSize == 0;
}

int CASWDLFileCopyThread::isInfoFile(const CSwdlString &name)
{
    return (unsigned)name.length() > 5 && name.at(2) == '_'
        && (name.endsWith(CSwdlString(sVersionFile)) || name.endsWith(CSwdlString(sCompatibilityFile)));
}

int CASWDLFileCopyThread::removeModule(const CSwdlString &name, const CHBString &device)
{
    CHBTrace trace(&traceFileCopyThread);
    CASWDLFileCopyInfoContainer *infos = CASWDownloadCtrlDataContainer::instance()->fileCopyInfos();
    const CASWDLInstalledModuleVector &modules = infos->modules();
    for (int i = 0; i < modules.count(); i++) {
        const CASWDLInstalledModule &installed = modules[i];
        int pos = name.indexOf(CSwdlString(sBackslash));
        CHBString moduleDevice;
        CHBString module;
        if (pos != -1) {
            moduleDevice = name.substr(0, pos).toHBString();
            module = name.substr(pos + 1).toHBString();
        } else {
            moduleDevice = device;
            module = name.c_str();
        }
        int found;
        if ((found = (installed.m_device == CSwdlString(moduleDevice) && installed.m_module == CSwdlString(module)))) {
            CAWriteFFSDataTarget file;
            CAGetFFSDataTarget source;
            CSwdlString path = installed.m_path + CSwdlString(sVersionFile);
            if (source.exists(path, 0) && !file.remove(path)) {
                trace.error(sDeleteFileFailed, path.c_str());
                return 0;
            }
            path = installed.m_path + CSwdlString(sCompatibilityFile);
            if (source.exists(path, 0) && !file.remove(path)) {
                trace.error(sDeleteFileFailed, path.c_str());
                return 0;
            }
            path = installed.m_path;
            if ((!installed.m_isDirectory && source.exists(path, 0) && !file.remove(path))
                || (installed.m_isDirectory && source.isDirectory(path, 0) && !file.removeDirectory(path))) {
                trace.error(sDeleteFailed, path.c_str());
                return 0;
            }
            if (!infos->remove(moduleDevice, module)) {
                trace.error(sDeleteFileCopyInfoEntryFailed, moduleDevice.c_str(), module.c_str());
                return 0;
            }
            return 1;
        }
    }
    return 1;
}

int CASWDLFileCopyThread::removeObsolete(const CASWDLFileCopyInfo &info, int before)
{
    CHBTrace trace(&traceFileCopyThread);
    CAWriteFFSDataTarget file;
    for (int i = 0; i < info.m_removeFiles.count(); i++) {
        CSwdlString name(info.m_removeFiles[i]);
        if (!name.isEmpty()) {
            if (trace.isEnabled(64))
                trace.debug(sRemoveFiles, name.c_str());
            if (!file.removeFiles(name)) {
                trace.error(sDeleteFilesFailed, name.c_str());
                reportError(before ? 159 : 161, info, name);
                return 0;
            }
            if (trace.isEnabled(64))
                trace.debug(sAndRemovedFiles, name.c_str());
        }
    }
    for (int i = 0; i < info.m_removeModules.count(); i++) {
        CSwdlString name(info.m_removeModules[i]);
        if (!name.isEmpty()) {
            if (trace.isEnabled(64))
                trace.debug(sRemoveModule, name.c_str());
            if (!removeModule(name, info.m_device)) {
                trace.error(sDeleteModuleFailed, name.c_str());
                reportError(165, info, name);
                return 0;
            }
            if (trace.isEnabled(64))
                trace.debug(sAndRemovedModule, name.c_str());
        }
    }
    return 1;
}

int CASWDLFileCopyThread::nextFile()
{
    CHBTrace trace(&traceFileCopyThread);
    if (m_copy->m_restart) {
        m_copy->m_checkedTotal = 0;
        m_copy->m_bytesCopied = 0;
        m_copy->m_checksumIndex = 0;
        m_copy->m_checkedBytes = 0;
        m_copy->m_progress = 200;
        m_copy->m_sourceClosed = 0;
        m_copy->m_fileFinished = 0;
        m_copy->m_isPostCheck = 0;
        m_copy->m_finished = 0;
        m_copy->m_doneRaised = 0;
        m_copy->m_position = 0;
        m_copy->m_checkCrc = 0;
        m_copy->m_checkpointDue = 0;
        m_todoFiles.clear();
        m_todoDirectories.clear();
    }
    if (m_todoFiles.count() == 0) {
        if (nextModule())
            return nextFile();
        return 0;
    }
    if (m_copy->m_restart)
        hbAssertFailed(349, sSourceFile);
    m_copy->m_checkedTotal = 0;
    CSwdlString source = withoutDoubleSlashes(m_todoFiles[0]);
    m_source = source;
    return 1;
}
