/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN13CStyleArchiveC1ERK9CHBStringiii=0x08d1f198 _ZN13CStyleArchiveD1Ev=0x08d1de78 _ZZN13CStyleArchive8instanceEvE7archive=0x09ce0198 _ZGVZN13CStyleArchive8instanceEvE7archive=0x09ce0190 __tcf_0=0x08557238 memcpy=0x08049910 lstat=0x0804add8 __get_errno_ptr=0x0804acc0 readlink=0x08049a44 strstr=0x0804ae2c strlen=0x0804cc08 sscanf=0x0804b4d8 fopen=0x0804b778 fwrite=0x0804c5e8 fclose=0x0804b98c atexit=0x0804bfac .LC0=0x0955b9d4 .LC1=0x0955b9f4 .LC2=0x0955ba14 */
#include "CIconrendererImpl.h"
#include "CHBString.h"
#include "CHBTrace.h"

struct FILE;

struct SFileStatus {
    int m_0[11];
    int m_mode;
    int m_48[6];
};

class CHBMutex {
public:
    void lock() __asm__("FUN_0807c6b4");
    void unlock() __asm__("FUN_0807c6cc");

private:
    int m_0[2];
};

enum { FILE_TYPE_MASK = 0xf000, FILE_TYPE_LINK = 0xa000 };
enum { REQUIRED_VERSION = 4, MAX_PATH_LENGTH = 1024, TRACE_DEBUG = 64 };

extern "C" int lstat(const char *path, SFileStatus *status);
extern "C" int readlink(const char *path, char *buffer, unsigned size);
extern "C" char *strstr(const char *s, const char *part);
extern "C" unsigned strlen(const char *s);
extern "C" int sscanf(const char *s, const char *format, ...);
extern "C" FILE *fopen(const char *path, const char *mode);
extern "C" unsigned fwrite(const void *data, unsigned size, unsigned count, FILE *file);
extern "C" int fclose(FILE *file);
extern "C" int *__get_errno_ptr() __attribute__((const));

extern CHBMutex styleArchiveMutex __asm__("d_09ce017c");
extern const CHBTraceInfo traceStyleArchive __asm__("d_09ce0184");
extern int isInitialized __asm__("d_09a37a58");
extern const char undefinedPath[] __asm__("s_0955ba28");
extern const char statFailed[] __asm__("s_0955ba34");
extern const char readLinkFailed[] __asm__("s_0955ba54");
extern const char archiveMarker[] __asm__("s_0955ba80");
extern const char numberFormat[] __asm__("s_0955ba90");
extern const char linkTarget[] __asm__("s_0955ba94");
extern const char archiveVersion[] __asm__("s_0955bab8");
extern const char versionMatches[] __asm__("s_0955baf0");
extern const char linkedStyleUsed[] __asm__("s_0955bb10");
extern const char linkedStyleMissing[] __asm__("s_0955bb34");
extern const char writeMode[] __asm__("s_0955bb64");
extern const char styleUsed[] __asm__("s_0955bb68");
extern const char alreadyInitialized[] __asm__("s_0955bb94");

CStyleArchive *CStyleArchive::instance()
{
    CHBTrace trace(&traceStyleArchive);
    const char archivePath[] = "/database/MMI3G_MapArchive.xar";
    const char usrPath[] = "/usr/apps/MMI3G_MapArchive.xar";
    const char logPath[] = "/tmp/mapstyle.log";
    CHBString path(undefinedPath);
    styleArchiveMutex.lock();
    if (!isInitialized) {
        path = CHBString(usrPath);
        SFileStatus status;
        if (lstat(archivePath, &status) == -1) {
            if (trace.isEnabled(TRACE_DEBUG))
                trace.debug(statFailed, *__get_errno_ptr());
        } else if ((status.m_mode & FILE_TYPE_MASK) == FILE_TYPE_LINK) {
            char target[MAX_PATH_LENGTH + 1];
            int length = readlink(archivePath, target, MAX_PATH_LENGTH);
            if (length == -1) {
                if (trace.isEnabled(TRACE_DEBUG))
                    trace.debug(readLinkFailed, *__get_errno_ptr());
            } else {
                target[length] = 0;
                int version = 0;
                int region = 0;
                const char *name = strstr(target, archiveMarker);
                if (name && strlen(name) > 19) {
                    sscanf(name + 14, numberFormat, &version);
                    sscanf(name + 17, numberFormat, &region);
                }
                if (trace.isEnabled(TRACE_DEBUG))
                    trace.debug(linkTarget, target);
                if (trace.isEnabled(TRACE_DEBUG))
                    trace.debug(archiveVersion, version, REQUIRED_VERSION, region);
                if (version == REQUIRED_VERSION) {
                    if (trace.isEnabled(TRACE_DEBUG))
                        trace.debug(versionMatches);
                    if (lstat(target, &status) != -1) {
                        if (trace.isEnabled(TRACE_DEBUG))
                            trace.debug(linkedStyleUsed);
                        path = CHBString(target);
                    } else {
                        if (trace.isEnabled(TRACE_DEBUG))
                            trace.debug(linkedStyleMissing, *__get_errno_ptr());
                    }
                }
            }
        }
        FILE *file = fopen(logPath, writeMode);
        if (file) {
            fwrite(path.c_str(), 1, path.length(), file);
            fclose(file);
        }
        trace.info(styleUsed, path.c_str());
    } else {
        trace.info(alreadyInitialized);
    }
    static CStyleArchive archive(path, 1, 1, 0);
    isInitialized = 1;
    styleArchiveMutex.unlock();
    return &archive;
}
