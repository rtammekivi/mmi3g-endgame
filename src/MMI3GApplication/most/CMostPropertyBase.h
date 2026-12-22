#ifndef CMOSTPROPERTYBASE_H
#define CMOSTPROPERTYBASE_H

class CMostFblock;

class CMostPropertyBase {
public:
    void setFblock(CMostFblock *fblock) __asm__("FUN_08186e9c");
    unsigned short functionId() const __asm__("FUN_08186e88");
};

#endif
