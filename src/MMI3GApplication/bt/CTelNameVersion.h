#ifndef CTELNAMEVERSION_H
#define CTELNAMEVERSION_H

#include "CHBString.h"

struct CTelNameVersion {
    CTelNameVersion();
    ~CTelNameVersion();
    CHBString m_name;
    CHBString m_version;
};

#endif
