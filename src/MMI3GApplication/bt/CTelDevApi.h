#ifndef CTELDEVAPI_H
#define CTELDEVAPI_H

#pragma interface

class CHBString;

struct CBSSMessageId {
    int id;
    int sub;
};

class CBSSHandleT {
public:
    virtual ~CBSSHandleT();
    int checkStr(const char *name, const CHBString &a) __asm__("FUN_08f71680");
    int checkInt(const char *name, const int &a) __asm__("FUN_08f716c8");
};

class CBSSArgs {
public:
    int getInt(const char *name, int *value) __asm__("FUN_08f71190");
    int getArg(const char *name, void *arg) __asm__("FUN_08f71230");
    int getString(const char *name, CHBString *value) __asm__("FUN_08f711dc");
};

#endif
