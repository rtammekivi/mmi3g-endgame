#ifndef CHMILOCATIONDETAILS_H
#define CHMILOCATIONDETAILS_H

#pragma interface
#include "CNavRoute.h"

class CHmiLocation {
private:
    int m_data[8];
};

void convertLocation(const CNavLocation &from, CHmiLocation &to) __asm__("FUN_085ce040");

class CHmiLocationDetails {
public:
    CHmiLocationDetails();
    ~CHmiLocationDetails();
    void operator=(const CNavLocationDetails &details) __asm__("FUN_085d0308");

    int m_0[2];
    CHmiLocation m_location;
    CHmiLocation m_details;

private:
    int m_72[8];
};

#endif
