#ifndef CHBEZPLUSFILE_H
#define CHBEZPLUSFILE_H

#pragma interface

class CHBEZPlusFile {
public:
    enum { Read = 1, Write = 2, Create = 4, Truncate = 8, Exclusive = 16 };

    int open(const char *name, int flags) __asm__("FUN_083c63e4");
    int remove(const char *name) __asm__("FUN_083c6684");
};

#endif
