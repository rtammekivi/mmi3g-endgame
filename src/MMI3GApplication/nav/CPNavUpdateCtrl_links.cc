/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CPNavUpdateCtrl.h"
#include "CNavFileName.h"

struct CFileStatus {
    int m_0[11];
    unsigned int m_mode;
    int m_48[6];
};

int readStatus(const char *path, CFileStatus *status) __asm__("FUN_0804add8");
int removeFile(const char *path) __asm__("FUN_0804b1e4");
int linkFile(const char *path, const char *link) __asm__("FUN_0804a3e4");
int linkSymbolic(const char *path, const char *link) __asm__("FUN_0804b708");
int readLink(const char *path, char *target, int size) __asm__("FUN_08049a44");
int mountImage(const char *image, const char *directory, int flags, const char *type, const void *data, int size)
    __asm__("FUN_0804bc48");
int unmountImage(const char *directory, int flags) __asm__("FUN_0804c070");
int *errorNumber() __asm__("FUN_0804acc0");
int readFile(void *data, int size, int count, int file) __asm__("FUN_0804b5d4");
int filePosition(int file) __asm__("FUN_0804b8ac");
int seekFile(int file, int position, int origin) __asm__("FUN_0804ab8c");

extern const CHBTraceInfo traceWorker __asm__("d_09ce0e08");
extern const CHBString databasePath __asm__("d_09ce0bfc");
extern const CHBString databaseLink __asm__("d_09ce0c10");
extern const CNavFileName sdsMountPoint __asm__("d_09ce0c28");
extern const CNavFileName sdsImage __asm__("d_09ce0c2c");
extern const CHBString mapstylesLink __asm__("d_09ce0c30");
extern const CHBString lvmTempFile __asm__("d_09ce0c38");
extern const CHBString aciosDbIni __asm__("d_09ce0c40");
extern const char sCPNavUpdateCtrlWorkerThreadFunctionSetLinkMapstylesDbSetLinkSS[] __asm__("s_0956f3fc");
extern const char sCPNavUpdateCtrlWorkerThreadFunctionSetLinkMapstylesDbCanTStatD[] __asm__("s_0956f444");
extern const char sCPNavUpdateCtrlWorkerThreadFunctionSetLinkMapstylesDbCanTGetLinkTargetD[] __asm__("s_0956f48c");
extern const char sCPNavUpdateCtrlWorkerThreadFunctionSetLinkMapstylesDbLinkPointsToS[] __asm__("s_0956f4e0");
extern const char sCPNavUpdateCtrlWorkerThreadFunctionSetLinkMapstylesDbNoNeedToChangeLink[] __asm__("s_0956f52c");
extern const char sCPNavUpdateCtrlWorkerThreadFunctionSetLinkMapstylesDbCanTUnlinkTargetD[] __asm__("s_0956f57c");
extern const char sCPNavUpdateCtrlWorkerThreadFunctionSetLinkMapstylesDbCanTCreateLinkD[] __asm__("s_0956f5cc");
extern const char sCPNavUpdateCtrlWorkerThreadFunctionSetLinkMapstylesDbFileSNotFoundLinkNotCreated[] __asm__("s_0956f61c");
extern const char sCPNavUpdateCtrlWorkerThreadFunctionChangeDatabaseLinkSS[] __asm__("s_0956f678");
extern const char sCPNavUpdateCtrlWorkerThreadFunctionChangeDatabaseLinkCanTStatD[] __asm__("s_0956f6b8");
extern const char sCPNavUpdateCtrlWorkerThreadFunctionChangeDatabaseLinkCanTUnlinkTargetD[] __asm__("s_0956f700");
extern const char sCPNavUpdateCtrlWorkerThreadFunctionChangeDatabaseLinkCanTCreateLinkD[] __asm__("s_0956f750");
extern const char sCPNavUpdateCtrlWorkerThreadFunctionChangeDatabaseLinkRedirectedSToS[] __asm__("s_0956f7a0");
extern const char sCPNavUpdateCtrlWorkerThreadFunctionLinkLvmTempFileSS[] __asm__("s_0956f7f0");
extern const char sCPNavUpdateCtrlWorkerThreadFunctionLinkLvmTempFileCanTStatD[] __asm__("s_0956f82c");
extern const char sCPNavUpdateCtrlWorkerThreadFunctionLinkLvmTempFileCanTUnlinkTargetD[] __asm__("s_0956f870");
extern const char sCPNavUpdateCtrlWorkerThreadFunctionLinkLvmTempFileCanTCreateLinkD[] __asm__("s_0956f8c0");
extern const char sMount[] __asm__("s_0956f90c");
extern const char sCPNavUpdateCtrlMountSDSImageMountSSMountReadonlyCdNull[] __asm__("s_0956f914");
extern const char sCPNavUpdateCtrlMountSDSImageMountPointAlreadyExists[] __asm__("s_0956f968");
extern const char sCPNavUpdateCtrlMountSDSImageIsoImageNotAccessible[] __asm__("s_0956f9a4");
extern const char sCd[] __asm__("d_0956f9e0");
extern const char sCPNavUpdateCtrlMountSDSImageFailedErrnoD[] __asm__("s_0956f9e4");
extern const char sCPNavUpdateCtrlUnmountSDSImageUmountSMountForce[] __asm__("s_0956fa18");
extern const char sCPNavUpdateCtrlUnmountSDSImageMountPointDoesNotExist[] __asm__("s_0956fa58");
extern const char sCPNavUpdateCtrlUnmountSDSImageFailedErrnoD[] __asm__("s_0956fa98");
extern const char sCPNavUpdateCtrlSLastFilePosDBufPosD[] __asm__("s_0956facc");

void CPNavUpdateCtrl::setLinkMapstylesDb(const CNavFileName &path)
{
    CHBTrace trace(&traceWorker);
    if (path.exists()) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlWorkerThreadFunctionSetLinkMapstylesDbSetLinkSS, mapstylesLink.c_str(), path.c_str());
        CFileStatus status;
        if (readStatus(mapstylesLink.c_str(), &status) == -1) {
            if (trace.isEnabled(64))
                trace.debug(sCPNavUpdateCtrlWorkerThreadFunctionSetLinkMapstylesDbCanTStatD, *errorNumber());
        } else {
            if ((status.m_mode & 0xf000) == 0xa000) {
                char target[1028];
                int length = readLink(mapstylesLink.c_str(), target, 1024);
                if (length == -1) {
                    if (trace.isEnabled(64))
                        trace.debug(sCPNavUpdateCtrlWorkerThreadFunctionSetLinkMapstylesDbCanTGetLinkTargetD, *errorNumber());
                } else {
                    target[length] = 0;
                    if (trace.isEnabled(64))
                        trace.debug(sCPNavUpdateCtrlWorkerThreadFunctionSetLinkMapstylesDbLinkPointsToS, target);
                    if (path == CHBString(target)) {
                        if (trace.isEnabled(64))
                            trace.debug(sCPNavUpdateCtrlWorkerThreadFunctionSetLinkMapstylesDbNoNeedToChangeLink);
                        return;
                    }
                }
            }
            if (removeFile(mapstylesLink.c_str()) != 0) {
                if (trace.isEnabled(64))
                    trace.debug(sCPNavUpdateCtrlWorkerThreadFunctionSetLinkMapstylesDbCanTUnlinkTargetD, *errorNumber());
            }
        }
        if (linkSymbolic(path.c_str(), mapstylesLink.c_str()) == -1) {
            if (trace.isEnabled(64))
                trace.debug(sCPNavUpdateCtrlWorkerThreadFunctionSetLinkMapstylesDbCanTCreateLinkD, *errorNumber());
        }
    } else {
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlWorkerThreadFunctionSetLinkMapstylesDbFileSNotFoundLinkNotCreated, path.c_str());
    }
}

void CPNavUpdateCtrl::changeDatabaseLink()
{
    CHBTrace trace(&traceWorker);
    if (trace.isEnabled(64))
        trace.debug(sCPNavUpdateCtrlWorkerThreadFunctionChangeDatabaseLinkSS, databaseLink.c_str(), databasePath.c_str());
    CFileStatus status;
    if (readStatus(databaseLink.c_str(), &status) == -1) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlWorkerThreadFunctionChangeDatabaseLinkCanTStatD, *errorNumber());
    } else if (removeFile(databaseLink.c_str()) != 0) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlWorkerThreadFunctionChangeDatabaseLinkCanTUnlinkTargetD, *errorNumber());
    }
    if (linkFile(databasePath.c_str(), databaseLink.c_str()) == -1) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlWorkerThreadFunctionChangeDatabaseLinkCanTCreateLinkD, *errorNumber());
    } else {
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlWorkerThreadFunctionChangeDatabaseLinkRedirectedSToS, databaseLink.c_str(), databasePath.c_str());
    }
}

void CPNavUpdateCtrl::linkLvmTempFile()
{
    CHBTrace trace(&traceWorker);
    if (trace.isEnabled(64))
        trace.debug(sCPNavUpdateCtrlWorkerThreadFunctionLinkLvmTempFileSS, aciosDbIni.c_str(), lvmTempFile.c_str());
    CFileStatus status;
    if (readStatus(aciosDbIni.c_str(), &status) == -1) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlWorkerThreadFunctionLinkLvmTempFileCanTStatD, *errorNumber());
    } else if (removeFile(aciosDbIni.c_str()) != 0) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlWorkerThreadFunctionLinkLvmTempFileCanTUnlinkTargetD, *errorNumber());
    }
    if (linkFile(lvmTempFile.c_str(), aciosDbIni.c_str()) == -1) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlWorkerThreadFunctionLinkLvmTempFileCanTCreateLinkD, *errorNumber());
    } else {
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlWorkerThreadFunctionChangeDatabaseLinkRedirectedSToS, databaseLink.c_str(), databasePath.c_str());
    }
}

static inline void mountSDSImage()
{
    CHBTrace trace(&traceWorker);
    if (trace.isEnabled(64))
        trace.debug(sCPNavUpdateCtrlMountSDSImageMountSSMountReadonlyCdNull, sdsImage.c_str(), sdsMountPoint.c_str());
    if (sdsMountPoint.exists()) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlMountSDSImageMountPointAlreadyExists);
        return;
    }
    if (!sdsImage.exists()) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlMountSDSImageIsoImageNotAccessible);
        return;
    }
    if (mountImage(sdsImage.c_str(), sdsMountPoint.c_str(), 1, sCd, 0, 0) == -1) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlMountSDSImageFailedErrnoD, *errorNumber());
    }
}

static inline void unmountSDSImage()
{
    CHBTrace trace(&traceWorker);
    if (trace.isEnabled(64))
        trace.debug(sCPNavUpdateCtrlUnmountSDSImageUmountSMountForce, sdsMountPoint.c_str());
    if (!sdsMountPoint.exists()) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlUnmountSDSImageMountPointDoesNotExist);
    }
    if (unmountImage(sdsMountPoint.c_str(), 16384) == -1) {
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlUnmountSDSImageFailedErrnoD, *errorNumber());
    }
}

void CPNavUpdateCtrl::changeSDSImage(const CHBString &command)
{
    if (command == CHBString(sMount))
        mountSDSImage();
    else
        unmountSDSImage();
}

int CPNavUpdateCtrl::readLine(CHBString &line, int file)
{
    CHBTrace trace(&traceWorker);
    if (file == 0)
        return 0;
    int position = filePosition(file);
    char buffer[256];
    char text[2];
    unsigned int size = 0;
    text[0] = 0;
    text[1] = 0;
    line.truncate(0);
    size = readFile(buffer, 1, 256, file);
    while (size != 0) {
        for (unsigned int i = 0; i < size; i++) {
            if (buffer[i] == 13)
                continue;
            if (buffer[i] == 10) {
                seekFile(file, position + i + 1, 0);
                if (trace.isEnabled(64))
                    trace.debug(sCPNavUpdateCtrlSLastFilePosDBufPosD, position, i);
                return 1;
            }
            text[0] = buffer[i];
            line += text;
        }
        size = readFile(buffer, 1, 256, file);
    }
    if (line.length() != 0)
        return 1;
    return 0;
}
