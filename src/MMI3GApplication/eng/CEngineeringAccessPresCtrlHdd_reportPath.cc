/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 strcat=0x0804a8ec strcpy=0x08048cd0 strstr=0x0804ae2c memcpy=0x08049910 */
#include "CEngineeringAccessPresCtrlHdd.h"

extern const CHBTraceInfo traceIsListed __asm__("d_09d04688");
extern const CHBTraceInfo traceUnusedReportPath __asm__("d_09d04694");
extern const CHBTraceInfo traceSmartReportPath __asm__("d_09d046a0");
extern const char sNameToSearch[] __asm__("s_096d8704");
extern const char sNotEof[] __asm__("s_096d8718");
extern const char sNextLine[] __asm__("s_096d8720");
extern const char sFound[] __asm__("s_096d8730");
extern const char sNotFound[] __asm__("s_096d8738");
extern const char sLs1[] __asm__("s_096d8744");
extern const char sRt[] __asm__("s_096d874c");
extern const char sText[] __asm__("s_096d8750");
extern const char sPathName1[] __asm__("s_096d8754");
extern const char sFormat[] __asm__("s_096d8768");
extern const char sTxt[] __asm__("s_096d876c");
extern const char sNameToSearch2[] __asm__("s_096d8774");
extern const char sFound2[] __asm__("s_096d878c");
extern const char sPathName2[] __asm__("s_096d8798");
extern const char sAdd[] __asm__("s_096d87ac");
extern const char sFullPathToReturn[] __asm__("s_096d87b4");
extern const char sMedium[] __asm__("s_096d87d0");
extern const char sLsF[] __asm__("s_096d87dc");
extern const char sBeginPosEndPos[] __asm__("s_096d87e4");
extern const char sPath[] __asm__("s_096d87fc");

extern "C" char *strcpy(char *dst, const char *src) __asm__("FUN_08048cd0");
extern "C" char *strcat(char *dst, const char *src) __asm__("FUN_0804a8ec");
extern "C" char *strstr(const char *text, const char *part) __asm__("FUN_0804ae2c");
extern "C" void *memcpy(void *dst, const void *src, unsigned count) __asm__("FUN_08049910");
extern "C" char *fgets(char *line, int size, void *file) __asm__("FUN_080497a4");
extern "C" int feof(void *file) __asm__("FUN_08049be8");
extern "C" void *popen(const char *command, const char *mode) __asm__("FUN_093cac20");
extern "C" int pclose(void *file) __asm__("FUN_093caea0");

extern const char *const mountRoot __asm__("d_09a50378");
extern const char *const sdCardName __asm__("d_09a50374");
extern const char *const hddName __asm__("d_09a50370");
extern const char *const usbName __asm__("d_09a5036c");
extern const CHBString reportName __asm__("d_09d0466c");

bool isListed(void *listing, const CHBString &name) __asm__("FUN_08932ddc");
CHBString unusedReportPath(const CHBString &directory, const CHBString &name) __asm__("FUN_08932ec0");
CHBString smartReportPath(int medium) __asm__("FUN_089330b0");

bool isListed(void *listing, const CHBString &name)
{
    CHBTrace trace(&traceIsListed);
    if (trace.isEnabled(64))
        trace.debug(sNameToSearch, name.c_str());
    while (!feof(listing)) {
        trace.info(sNotEof);
        char line[256];
        if (fgets(line, 256, listing)) {
            trace.info(sNextLine, line);
            if (strstr(line, name.c_str())) {
                trace.info(sFound);
                return true;
            }
        }
    }
    trace.info(sNotFound);
    return false;
}

CHBString unusedReportPath(const CHBString &directory, const CHBString &name)
{
    CHBTrace trace(&traceUnusedReportPath);
    char path[256];
    strcpy(path, sLs1);
    strcat(path, directory.c_str());
    void *listing = popen(path, sRt);
    if (!listing) {
        strcpy(path, sText);
        strcat(path, name.c_str());
        return path;
    }
    unsigned char index = 0;
    trace.info(sPathName1, path);
    CHBString number;
    char fileName[256];
    bool found;
    do {
        number.format(sFormat, index);
        strcpy(fileName, name.c_str());
        strcat(fileName, number.c_str());
        strcat(fileName, sTxt);
        trace.info(sNameToSearch2, fileName);
        found = isListed(listing, fileName);
        trace.info(sFound2, found);
        ++index;
    } while (found);
    pclose(listing);
    strcpy(path, directory.c_str());
    trace.info(sPathName2, path);
    if (directory.at(directory.length() - 1) != '/') {
        trace.info(sAdd);
        strcat(path, sText);
    }
    strcat(path, fileName);
    trace.info(sFullPathToReturn, path);
    return path;
}

CHBString smartReportPath(int medium)
{
    CHBTrace trace(&traceSmartReportPath);
    trace.info(sMedium, medium);
    char line[256];
    char path[256];
    strcpy(path, sLsF);
    strcat(path, mountRoot);
    void *listing = popen(path, sRt);
    if (!listing)
        return unusedReportPath(sText, reportName);
    char mediumName[256];
    switch (medium) {
    case 1:
        strcpy(mediumName, sdCardName);
        break;
    case 2:
        strcpy(mediumName, hddName);
        break;
    case 3:
        strcpy(mediumName, usbName);
        break;
    default:
        return unusedReportPath(sText, reportName);
    }
    const char *match;
    bool found = false;
    while (!feof(listing)) {
        if (fgets(line, 256, listing)) {
            trace.info(sNextLine, line);
            match = strstr(line, mediumName);
            if (match) {
                found = true;
                break;
            }
        }
    }
    if (found) {
        int begin = match - line;
        int end = begin;
        while (line[end] != '/')
            ++end;
        trace.info(sBeginPosEndPos, begin, end);
        char directory[256];
        int length = end - begin;
        memcpy(directory, line + begin, length);
        directory[length] = 0;
        strcpy(path, mountRoot);
        strcat(path, sText);
        strcat(path, directory);
        trace.info(sPath, path);
        return unusedReportPath(path, reportName);
    }
    return unusedReportPath(sText, reportName);
}
