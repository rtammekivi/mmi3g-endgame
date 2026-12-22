#ifndef CHBLOGFUNCDATACHANNELLIST_H
#define CHBLOGFUNCDATACHANNELLIST_H

#pragma interface
#include "CHBLogFuncPropDynamicArrayOfRecord.h"

class CHBLogFuncDataChannelList : public CHBLogFuncPropDynamicArrayOfRecord {
public:
    CHBLogFuncDataChannelList();
    virtual ~CHBLogFuncDataChannelList();
    virtual CHBParameterArray createParameters(unsigned short tag);

    int setActive(unsigned short tag, int active) __asm__("FUN_08c6bf90");
};

#endif
