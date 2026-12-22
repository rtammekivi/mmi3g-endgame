/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringC1EPKc=0x08078040 __get_errno_ptr=0x0804acc0 */
#include "CReMoveHelper.h"

extern const CHBTraceInfo traceRemoveFile __asm__("d_09cdab40");
extern const CHBTraceInfo traceDirectory __asm__("d_09cdab58");
extern const CHBTraceInfo traceRename __asm__("d_09cdab4c");
extern const char sRemoveFailed[] __asm__("s_09500520");
extern const char sDirectoryExists[] __asm__("s_0950059c");
extern const char sCreateFailed[] __asm__("s_095005c8");
extern const char sDirectoryCreated[] __asm__("s_095005f4");
extern const char sSlash[] __asm__("s_09500620");
extern const char sDirectoryTree[] __asm__("s_09500624");
extern const char sRenameFailed[] __asm__("s_0950066c");
extern const char sTargetExists[] __asm__("s_0950069c");

int CReMoveHelper::removeFile(const CHBString &path)
{
    int error = 0;
    CHBTrace trace(&traceRemoveFile);
    CHBString file = m_basePath + path;
    if (::removeFile(file.c_str())) {
        error = errno;
        trace.info(sRemoveFailed, file.c_str(), error);
    }
    return error;
}

int CReMoveHelper::createDirectory(const CHBString &path)
{
    int error = 0;
    CHBTrace trace(&traceDirectory);
    CHBString directory = m_basePath + path;
    if (makeDirectory(directory.c_str(), 0777)) {
        error = errno;
        if (error == 17)
            trace.info(sDirectoryExists, directory.c_str(), error);
        else
            trace.info(sCreateFailed, directory.c_str(), error);
    } else {
        trace.info(sDirectoryCreated, directory.c_str());
    }
    return error;
}

int CReMoveHelper::ensureDirectory(const CHBString &path)
{
    int error = 0;
    CHBString directory = m_basePath + path;
    CFileStatus status;
    if (fileStatus(directory.c_str(), &status) == -1)
        error = createDirectory(path);
    return error;
}

int CReMoveHelper::checkAndCreateDirectoryTree(const CHBString &tree)
{
    int error = 0;
    int result = -1;
    CHBTrace trace(&traceDirectory);
    CHBString directory;
    CHBString slash(sSlash);
    if (tree.length()) {
        CHBStringIterator at = tree.find(slash);
        CHBStringIterator last = tree.findLast(slash);
        while (at != last && !error) {
            ++at;
            at = tree.find(slash, at);
            directory = tree.left(at);
            error = ensureDirectory(directory);
            trace.info(sDirectoryTree, tree.c_str(), directory.c_str(), error);
        }
        result = error;
    }
    return result;
}

int CReMoveHelper::renameFile(const CHBString &from, const CHBString &to)
{
    CHBTrace trace(&traceRename);
    CHBString source = m_basePath + from;
    CHBString target = m_basePath + to;
    CFileStatus status;
    int error;
    if (fileStatus(to.c_str(), &status) == -1) {
        error = checkAndCreateDirectoryTree(target);
        if (!error && ::renameFile(source.c_str(), target.c_str())) {
            error = errno;
            trace.info(sRenameFailed, source.c_str(), target.c_str(), error);
        }
    } else {
        error = 17;
        trace.info(sTargetExists, target.c_str(), error);
    }
    return error;
}
