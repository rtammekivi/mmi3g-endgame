#ifndef CLWTGETPOIDETAILS_H
#define CLWTGETPOIDETAILS_H

#pragma interface

#include "CLwtJobBase.h"
#include "lwtPosition.h"

class CLwtGetPoiDetails : public CLwtJobBase {
public:
    CLwtGetPoiDetails(CISLitColumns *columns) __asm__("FUN_08f0729c");
    virtual ~CLwtGetPoiDetails();
    virtual int handleRequest(CNavDataQueue *queue) __asm__("FUN_08f0d084");

    int getCarPosition(SLwtPosition *position) __asm__("FUN_08f0d03c");

private:
    CISLitColumns *m_columns;
};

#endif
