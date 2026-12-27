#ifndef CTEXTPARSER_H
#define CTEXTPARSER_H

#include <stdio.h>

class CParser {
public:
    CParser();
    virtual ~CParser();
    virtual int init() = 0;
    virtual int next(int *t) = 0;
};

class CPreParser {
public:
    CPreParser();
    virtual ~CPreParser();
    int process(char *dst, char *src) __asm__("FUN_0806cf90");
    char *token(char *s, const char *delim, int flags) __asm__("FUN_0806d010");
    char *quoted(char *s, const char *delim) __asm__("FUN_0806d2c4");
    int escape(char *dst, char *src) __asm__("FUN_0806d108");
    int hash(const char *s, int n) __asm__("FUN_0806d390");

    int m4;
    int m8;
    int mC;
};

class CTextParser : public CParser {
public:
    CTextParser(int fd, int size, const char *file, const char *bin);
    virtual ~CTextParser();
    virtual int init() __asm__("FUN_0806b9b0");
    virtual int next(int *t) __asm__("FUN_0806cd88");

    int readParams(int *t, char *s) __asm__("FUN_0806c48c");
    int processToken(int *t, char *s) __asm__("FUN_0806c81c");
    int insertIncludedConfig(int len, const char *text) __asm__("FUN_0806c3b4");
    int includeConfig(const char *file, char **out) __asm__("FUN_0806c24c");

    int parse2(int *t, char *s) __asm__("FUN_0806baac");
    int parseList(int *t, char *s) __asm__("FUN_0806bb28");
    int parse7(int *t, char *s) __asm__("FUN_0806bbf4");
    int parsePair(int *t, char *s) __asm__("FUN_0806bcf4");
    int parseIdList(int *t, char *s) __asm__("FUN_0806bd70");
    int parsePair2(int *t, char *s) __asm__("FUN_0806be34");
    int parseMonitor(int *t, char *s) __asm__("FUN_0806beb0");
    int parseCreate(int *t, char *s) __asm__("FUN_0806c04c");

    FILE *mOut;
    int mFd;
    int mSize;
    char *mBuf;
    char *mCur;
    char *mEnd;
    const char *mFile;
    int mLine;
    CPreParser mPre;
};

#endif
