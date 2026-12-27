/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fweb */
/* asmtree-syms: _ZTV13CConfigLogger=0x08092d28 _ZN13CConfigLoggerC1EPKc=0x0806ad6c _ZN13CConfigLoggerD1Ev=0x0806adac _ZN13CConfigLoggerD0Ev=0x0806ade0 _ZZN13CConfigLogger8instanceEPKcE6logger=0x0809be50 _ZGVZN13CConfigLogger8instanceEPKcE6logger=0x0809be48 __tcf_0=0x0806adc4 _ZTV14CParserFactory=0x08092dd4 _ZN14CParserFactoryC1Ev=0x0806b124 _ZN14CParserFactoryD1Ev=0x0806b144 _ZN14CParserFactoryD0Ev=0x0806b17c _ZN13CBinaryParserC1Eii=0x0806b30c _ZN11CTextParserC1EiiPKcS1_=0x0806b814 */
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <process.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include "CTrace.h"

class CConfigLogger {
public:
    CConfigLogger(const char *name);
    virtual ~CConfigLogger();
    static CConfigLogger *instance(const char *name) __asm__("FUN_0806b0a4");
    static void init(const char *name) __asm__("FUN_0806b110");
    static int open(const char *name) __asm__("FUN_0806aee8");
    static void close() __asm__("FUN_0806adfc");
    static char *getDir(const char *path, char *buf, int size) __asm__("FUN_0806ae24");
    static int vprint(const char *fmt, va_list ap) __asm__("FUN_0806af90");
    static int print(const char *fmt, ...) __asm__("FUN_0806b034");
};

class CParser {
public:
    virtual ~CParser();
};

void *operator new(unsigned n) throw();

class CBinaryParser : public CParser {
public:
    CBinaryParser(int fd, int size);
    char m[20];
};

class CTextParser : public CParser {
public:
    CTextParser(int fd, int size, const char *file, const char *bin);
    char m[48];
};

class CParserFactory {
public:
    CParserFactory();
    virtual ~CParserFactory();
    CParser *create(const char *file, const char *bin) __asm__("FUN_0806b1c0");
    CParser *release(CParser *p) __asm__("FUN_0806b2c8");

    CParser *mParser;
    int mFd;
};

extern char logName[256] __asm__("d_0809bd48");
extern FILE *logFile __asm__("d_080997d4");
extern int logOpened __asm__("d_080997d8");

CConfigLogger::CConfigLogger(const char *name)
{
    if (name != 0) {
        strncpy(logName, name, 255);
        logName[255] = 0;
    }
}

CConfigLogger::~CConfigLogger()
{
}

CConfigLogger *CConfigLogger::instance(const char *name)
{
    static CConfigLogger logger(name);
    open(name);
    return &logger;
}

void CConfigLogger::close()
{
    if (__builtin_expect(logFile != 0, 1))
        fclose(logFile);
}

void CConfigLogger::init(const char *name)
{
    instance(name);
}

char *CConfigLogger::getDir(const char *path, char *buf, int size)
{
    if ((path == 0 || buf == 0) != 0)
        return 0;
    const char *s = strrchr(path, '/');
    const char *b = strrchr(path, '\\');
    int n = 0;
    int m = 0;
    if (s == 0 && b == 0) {
        debugErr("CConfigLogger::getDir(), could not detect any directory\n");
        return 0;
    }
    if (s != 0) {
        n = s - path;
        if (n + 1 > size) {
            debugErr("CConfigLogger::getDir(), directory size too large for buffer, need %d bytes\n", n + 1);
            return 0;
        }
    }
    if (b != 0) {
        m = b - path;
        if (m + 1 > size) {
            debugErr("CConfigLogger::getDir(), directory size too large for buffer, need %d bytes\n", m + 1);
            return 0;
        }
    }
    if (m > n)
        n = m;
    strncpy(buf, path, n);
    buf[n] = 0;
    return buf;
}

int CConfigLogger::open(const char *name)
{
    char dir[256];
    if (logOpened != 0)
        return 1;
    if (name != 0 && *name != 0) {
        char *d = getDir(name, dir, sizeof(dir));
        if (d != 0 && spawnlp(P_WAIT, "mkdir", "mkdir", "-p", d, (char *)0) == 1)
            return 0;
        logFile = fopen(name, "w");
        if (logFile != 0) {
            logOpened = 1;
            return 1;
        }
    }
    return 0;
}

int CConfigLogger::vprint(const char *fmt, va_list ap)
{
    char buf[512];
    unsigned n = vsnprintf(buf, 512, fmt, ap);
    if (n > 512)
        n = 512;
    else if (n == 0)
        return -1;
    if (logOpened == 1 || open(logName) == 1)
        fwrite(buf, 1, n, logFile);
    return 0;
}

int CConfigLogger::print(const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    return vprint(fmt, ap);
}

CParserFactory::CParserFactory()
{
    mParser = 0;
    mFd = -1;
}

CParserFactory::~CParserFactory()
{
    if (mParser != 0) {
        delete mParser;
        mParser = 0;
    }
}

CParser *CParserFactory::release(CParser *p)
{
    if (p != 0) {
        if (mParser != p)
            debugErr("CTextParser::deleteParser: instances of parsers are not identical, but why ???\n");
        delete p;
        mParser = 0;
    }
    return 0;
}

CParser *CParserFactory::create(const char *file, const char *bin)
{
    if (mParser != 0) {
        delete mParser;
        mParser = 0;
    }
    if (file != 0) {
        struct stat st;
        char hdr[2];
        int size = -1;
        if (stat(file, &st) == 0)
            size = st.st_size;
        mFd = ::open(file, O_RDONLY);
        if (mFd >= 0 && read(mFd, hdr, 2) == 2) {
            if (hdr[1] == 0)
                mParser = new CBinaryParser(mFd, size - 2);
            else
                mParser = new CTextParser(mFd, size - 2, file, bin);
        }
    }
    return mParser;
}
