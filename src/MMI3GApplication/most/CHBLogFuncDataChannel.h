#ifndef CHBLOGFUNCDATACHANNEL_H
#define CHBLOGFUNCDATACHANNEL_H

#pragma interface
#include "CHBLogFuncPropUnclassified.h"
#include "CHBParaStream.h"

class CHBLogFuncDataChannel : public CHBLogFuncPropUnclassified {
public:
    CHBLogFuncDataChannel(unsigned short functionId);
    virtual ~CHBLogFuncDataChannel();
    virtual void reset();

    CHBParaStream m_data;
};

#endif
