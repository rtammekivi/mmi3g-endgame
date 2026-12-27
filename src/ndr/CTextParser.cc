/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop -fweb -funswitch-loops */
/* asmtree-syms: _ZTV7CParser=0x080934dc _ZN7CParserC2Ev=0x0806ced8 _ZN7CParserD2Ev=0x0806cef0 _ZN7CParserD1Ev=0x0806cf08 _ZN7CParserD0Ev=0x0806cf20 _ZTV10CPreParser=0x080934f4 _ZN10CPreParserC1Ev=0x0806cf3c _ZN10CPreParserD1Ev=0x0806cf5c _ZN10CPreParserD0Ev=0x0806cf74 _ZTV11CTextParser=0x08092eb0 _ZN11CTextParserC1EiiPKcS1_=0x0806b814 _ZN11CTextParserD1Ev=0x0806b8b4 _ZN11CTextParserD0Ev=0x0806b92c */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/stat.h>
#include "CTextParser.h"
#include "CTrace.h"

class CConfigLogger {
public:
    static void print(const char *fmt, ...) __asm__("FUN_0806b034");
};

struct CTokenName {
    const char *name;
    int type;
};

extern const CTokenName tokenNames[18] __asm__("d_08093444");

extern const int binMagic __asm__("d_08092fd0");

CParser::CParser()
{
}

CParser::~CParser()
{
}

CPreParser::CPreParser()
{
    m4 = 0;
    m8 = 0;
    mC = 0;
}

CPreParser::~CPreParser()
{
}

CTextParser::CTextParser(int fd, int size, const char *file, const char *bin)
    : mOut(0), mFd(fd), mSize(size), mBuf(0), mCur(0), mEnd(0), mFile(file), mLine(1)
{
    if (bin != 0) {
        mOut = fopen(bin, "wb");
        if (mOut != 0)
            fwrite(&binMagic, 4, 1, mOut);
    }
}

CTextParser::~CTextParser()
{
    if (mBuf != 0) {
        free(mBuf);
        mBuf = 0;
        mCur = 0;
        mEnd = 0;
    }
    if (mOut != 0)
        fclose(mOut);
}

int CTextParser::parse2(int *t, char *s)
{
    char *end;
    int r = -1;
    if (s == 0)
        return r;
    char *p = mPre.token(s, " ,{", 0);
    if (p == 0)
        return r;
    t[1] = strtol(p, &end, 0);
    p = mPre.token(0, " ,{", 0);
    if (p == 0)
        return r;
    t[2] = strtol(p, &end, 0);
    return 0;
}

int CTextParser::parse7(int *t, char *s)
{
    char *end;
    if (s == 0)
        return -1;
    char *p = mPre.token(s, " ,{", 0);
    if (p == 0)
        return -1;
    t[1] = strtol(p, &end, 0);
    p = mPre.token(0, " ,{", 0);
    if (p == 0)
        return -1;
    t[2] = strtol(p, &end, 0);
    p = mPre.token(0, " ,{", 0);
    if (p == 0)
        return -1;
    t[3] = strtol(p, &end, 0);
    p = mPre.token(0, " ,{", 0);
    if (p == 0)
        return -1;
    t[4] = strtol(p, &end, 0);
    p = mPre.token(0, " ,{", 0);
    if (p == 0)
        return -1;
    t[5] = strtol(p, &end, 0);
    p = mPre.token(0, " ,{", 0);
    if (p == 0)
        return -1;
    t[6] = strtol(p, &end, 0);
    p = mPre.token(0, " ,{", 0);
    if (p == 0)
        return -1;
    t[7] = strtol(p, &end, 0);
    return -1;
}

int CTextParser::parseList(int *t, char *s)
{
    char *end;
    int r = -1;

    if (s == 0)
        return r;
    char *p = mPre.token(s, " ,{", 0);
    if (p == 0)
        return r;
    t[1] = strtol(p, &end, 0);
    p = mPre.token(0, " ,{", 0);
    if (p == 0)
        return r;
    t[2] = strtol(p, &end, 0);
    int n = 0;
    p = mPre.token(0, " ,{", 0);
    int k = 3;
    while (p != 0) {
        r = 0;
        t[++k] = strtol(p, &end, 0);
        p = mPre.token(0, " \t{},", 0);
        if (++n > 0xfff)
            break;
    }
    t[3] = n;
    return r;
}

int CTextParser::parseIdList(int *t, char *s)
{
    char *end;
    int r = -1;

    if (s == 0)
        return r;
    char *p = mPre.token(s, " ,{", 0);
    if (p == 0)
        return r;
    t[1] = strtol(p, &end, 0);
    p = mPre.token(0, " ,{", 0);
    if (p == 0)
        return r;
    t[3] = strtol(p, &end, 0);
    int n = 0;
    p = mPre.token(0, " ,{", 0);
    int k = 3;
    while (p != 0) {
        t[++k] = strtol(p, &end, 0);
        p = mPre.token(0, " \t{},", 0);
        if (++n > 0xfff)
            break;
    }
    t[2] = n;
    return r;
}

int CTextParser::parsePair(int *t, char *s)
{
    char *end;
    int r = -1;
    if (s == 0)
        return r;
    char *p = mPre.token(s, " ,{", 0);
    if (p == 0)
        return r;
    t[1] = strtol(p, &end, 0);
    p = mPre.token(0, " ,{", 0);
    if (p == 0)
        return r;
    t[2] = strtol(p, &end, 0);
    return r;
}

int CTextParser::parsePair2(int *t, char *s)
{
    char *end;
    int r = -1;
    if (s == 0)
        return r;
    char *p = mPre.token(s, " ,{", 0);
    if (p == 0)
        return r;
    t[1] = strtol(p, &end, 0);
    p = mPre.token(0, " ,{", 0);
    if (p == 0)
        return r;
    t[2] = strtol(p, &end, 0);
    return r;
}

int CTextParser::insertIncludedConfig(int len, const char *text)
{
    if (mCur == 0 || mBuf == 0 || (mEnd == 0 || text == 0) != 0)
        return -1;
    int used = mCur - mBuf;
    int rest = mEnd - mCur + 1;
    int size = rest + len;
    if (len > used) {
        char *p = (char *)realloc(mBuf, size);
        if (p == 0) {
            debugErr("CTextParser::insertIncludedConfig: could not allocate the required amount of %ld bytes\n", size);
            return -1;
        }
        mBuf = p;
        __asm__ ("" : : "r" (len));
    }
    if (rest < 1)
        debugErr("CTextParser::insertIncludedConfig: wrong size of lRemainingBytes %ld bytes\n", rest);
    else
        memcpy(mBuf + len, mBuf + used, rest);
    memcpy(mBuf, text, len);
    mEnd = mBuf + size - 1;
    mCur = mBuf;
    return 0;
}

int CTextParser::init()
{
    int n;
    unsigned start;
    int r = -1;
    mBuf = (char *)malloc(mSize + 1);
    mCur = mBuf;
    if (mBuf != 0)
        goto allocated;
    debugErr("CTextParser::init: required memory(%ld bytes) not available\n", mSize);
    close(mFd);
    return r;

allocated:
    start = getTimeMs();
    n = read(mFd, mBuf, mSize);
    close(mFd);
    if (mSize != n) {
        debugErr("CTextParser::init: could not read the required amount of bytes\n");
    } else {
        mBuf[mSize] = 0;
        r = mPre.process(mBuf, mBuf);
        mEnd = mBuf + r;
        unsigned t = getTimeMs() - start;
        debugErr("CConfig::read and preprocess ConfigFile: required time %ld ms.\n", t);
        CTrace::instance()->point(0x578, 14);
        CTrace::log(5, "CTextParser::init: required time %ld ms\n", t);
    }
    return r;
}

int CTextParser::parseMonitor(int *t, char *s)
{
    char *end;
    int r = -1;
    if (s == 0)
        return r;
    char *p = mPre.token(s, " ,{", 0);
    if (p == 0)
        return r;
    t[1] = strtol(p, &end, 0);
    p = mPre.token(0, " ,{", 0);
    if (p == 0)
        return r;
    t[2] = strtol(p, &end, 0);
    char *q = (char *)&t[4];
    char *v = mPre.token(0, "}", 0);
    if (v == 0)
        return r;
    if (strchr(v, '{') != 0) {
        for (char *l = mPre.token(v, " \t{},", 1); l != 0; l = mPre.token(0, " \t{},", 0))
            q += mPre.escape(q, l);
        t[3] = q - (char *)t - 16;
    } else {
        t[3] = 0;
        mPre.token(v, " ,{", 0);
    }
    char *q2 = (char *)&t[69];
    char *v2 = mPre.token(0, "}", 0);
    if (v2 == 0)
        return r;
    if (strchr(v2, '{') != 0) {
        for (char *l = mPre.token(v2, " \t{},", 1); l != 0; l = mPre.token(0, " \t{},", 0))
            q2 += mPre.escape(q2, l);
        t[68] = q2 - (char *)t - 0x114;
    } else {
        t[68] = 0;
        mPre.token(v2, " ,{", 0);
    }
    p = mPre.token(0, " ,{", 0);
    if (p == 0)
        return r;
    t[133] = strtol(p, &end, 0);
    return r;
}

int CTextParser::parseCreate(int *t, char *s)
{
    char *end;
    char *save;
    int r = -1;
    if (s == 0)
        return r;
    char *p = mPre.token(s, " ,{", 0);
    if (p == 0)
        return r;
    t[1] = strtol(p, &end, 0);
    char *name = mPre.token(0, " ,{", 0);
    if (name == 0)
        return r;
    t[2] = mPre.hash(name, strlen(name));
    r = 0;
    p = mPre.token(0, " ,{", 0);
    if (p == 0)
        return r;
    ((short *)t)[8] = strtol(p, &end, 0);
    char *q = (char *)t + 0x11c;
    char *v = mPre.token(0, "}", 0);
    if (v == 0)
        return r;
    if (strchr(v, '{') != 0) {
        char *l = mPre.token(v, " \t{},", 1);
        while (l != 0) {
            q += mPre.escape(q, l);
            l = mPre.token(0, " \t{},", 0);
        }
        ((short *)t)[13] = q - (char *)t - 0x11c;
    } else {
        if (strchr(v, ',') == 0)
            return r;
        ((short *)t)[13] = 0;
        mPre.token(v, " ,{", 0);
    }
    p = mPre.token(0, " ,{", 0);
    if (p == 0)
        return r;
    ((short *)t)[9] = strtol(p, &end, 0);
    p = mPre.token(0, " ,{", 0);
    if (p == 0)
        return r;
    ((short *)t)[10] = strtol(p, &end, 0);
    p = mPre.token(0, " ,{", 0);
    if (p == 0)
        return r;
    ((short *)t)[11] = strtol(p, &end, 0);
    p = mPre.token(0, " ,{", 0);
    if (p == 0)
        return r;
    save = 0;
    char *n = strtok_r(p, "\",{", &save);
    if (n != 0)
        strcpy((char *)&t[7], n);
    p = mPre.token(0, " ,{", 0);
    if (p == 0)
        return r;
    t[3] = strtol(p, &end, 0);
    return r;
}

int CTextParser::next(int *t)
{
    char *save;
    int r = -1;
    if (mCur == 0 || mEnd == 0)
        return -1;
    if (mCur >= mEnd)
        return r;
    save = 0;
    char *line = strtok_r(mCur, ";", &save);
    if (line != 0) {
        mCur = line + strlen(line) + 1;
        char *name = strtok_r(line, " \t=", &save);
        if (name == 0)
            return r;
        int i = 0;
        int count = 18;
        const CTokenName *n = tokenNames;
        CConfigLogger::print("%s: ", name);
        memset(t, 0, 0x411c);
        t[0] = -1;
        for (; i < count; i++, n++) {
            if (strcmp(name, n->name) == 0) {
                t[0] = n->type;
                char *p = strtok_r(0, "=;", &save);
                if (p != 0) {
                    readParams(t, p);
                    processToken(t, p);
                } else {
                    CConfigLogger::print("CTextParser::nextToken: no parameters found");
                    debugErr("CTextParser::nextToken: no parameters found");
                }
                break;
            }
        }
        r = 0;
    }
    if (t[0] == -1)
        CConfigLogger::print("ERROR: not a valid token!\n");
    return r;
}
int CTextParser::includeConfig(const char *file, char **out)
{
    int r = -1;
    int size = -1;
    struct stat st;
    char hdr[2];
    if ((out == 0 || file == 0) != 0)
        return r;
    CConfigLogger::print(" %s -------------------------------------------\n", file);
    if (stat(file, &st) == 0)
        size = st.st_size;
    int fd = open(file, O_RDONLY);
    if (fd >= 0 && read(fd, hdr, 2) == 2) {
        int len = size -= 2;
        int need = len + 1;
        char *buf = (char *)malloc(need);
        if (buf == 0) {
            debugErr("CTextParser::includeConfig: required memory(%ld bytes) not available\n", need);
            close(fd);
            return 0;
        }
        int n = read(fd, buf, len);
        if (n != len) {
            debugErr("CTextParser::init: could not read the required amount of bytes\n");
            close(fd);
            free(buf);
            return r;
        }
        close(fd);
        buf[n] = 0;
        r = mPre.process(buf, buf);
        *out = buf;
    }
    return r;
}

int CTextParser::readParams(int *t, char *s)
{
    int r = -1;
    char path[256];
    char *end;
    char *end2;
    char *save;
    char *buf;
    if (s == 0)
        return r;
    if (strlen(s) <= 0x3fff) {
        switch (t[0]) {
        case 0x16:
        case 0x17:
        case 0x1c: {
            char *p = mPre.quoted(s, " \t\"");
            if (p == 0)
                return r;
            strncpy((char *)&t[1], p, 0x3fff);
            break;
        }
        case 0x10:
        case 0x11:
        case 0x1d:
            *(float *)&t[1] = atof(s);
            break;
        case 0x53:
            t[1] = strtol(s, &end2, 0);
            break;
        case 0x30:
            parseCreate(t, s);
            CConfigLogger::print("Id=0x%08x, %3d Bytes, Flags=%d, Prio=%2d, Sched=%d, Timeout=%5ld ms | ", t[1],
                                 ((short *)t)[13], ((short *)t)[8], ((short *)t)[9], ((short *)t)[10], t[3]);
            break;
        case 0x32:
            parseIdList(t, s);
            CConfigLogger::print("Id=0x%lx, %d elements | ", t[1], t[2]);
            break;
        case 0x31:
            parsePair2(t, s);
            CConfigLogger::print("Id=0x%lx, Ln=0x%lx | ", t[1], t[2]);
            break;
        case 0x33:
            parsePair(t, s);
            CConfigLogger::print("Id=0x%lx, Alias=0x%lx\n", t[1], t[2]);
            break;
        case 0x52:
            parse2(t, s);
            break;
        case 0x50:
            t[1] = strtol(s, &end, 0);
            CConfigLogger::print("Id=0x%lx | ", t[1]);
            break;
        case 0x34:
            parseMonitor(t, s);
            break;
        case 0x60: {
            buf = 0;
            save = 0;
            char *name = strtok_r(s, " \t=", &save);
            strcpy(path, mFile);
            char *q = strrchr(path, '/');
            if (q == 0 && (q = strrchr(path, '\\')) == 0) {
                debugErr("CTextParser::processToken: inclusion of config file(%s) failed because of invalid config path\n", s);
                return r;
            }
            q[1] = 0;
            strcat(path, name);
            int n = includeConfig(path, &buf);
            if (n > 0) {
                if (insertIncludedConfig(n, buf) == -1) {
                    debugErr("CTextParser::processToken: inclusion of config file(%s) failed \n", s);
                    CConfigLogger::print("   ERROR: CTextParser::processToken: inclusion of config file(%s) failed \n", s);
                }
                free(buf);
            }
            break;
        }
        case 0x37:
            parse7(t, s);
            CConfigLogger::print("Id=0x%lx, %s | ", t[1], t[7] != 0 ? "internal" : "external");
            break;
        case 0x35:
            parseList(t, s);
            break;
        }
    } else
        debugErr("CTextParser::processToken: parameter size exceeds max. size of %d bytes\n", 0x100);
    return r;
}
