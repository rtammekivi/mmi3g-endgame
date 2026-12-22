#ifndef CNAVTITLEDVALUE_H
#define CNAVTITLEDVALUE_H

#pragma interface
#include "CHBString.h"

class CNavTitledValue {
public:
    CHBString toString() const __asm__("FUN_08127134");

private:
    CHBString m_title;
    CHBString m_value;
};

#endif
