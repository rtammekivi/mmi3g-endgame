#ifndef CNAVFILENAME_H
#define CNAVFILENAME_H

#include "CHBString.h"

class CNavFileName : public CHBString {
public:
    int exists() const __asm__("FUN_08589d00");
};

#endif
