#ifndef CHBPARASTREAM_H
#define CHBPARASTREAM_H

#pragma interface
#include "CHBLogFuncBase.h"

class CHBParaStream : public CHBParameter {
public:
    CHBParaStream();
    virtual ~CHBParaStream();
    virtual void vf24();
    virtual void vf28();
    virtual int setValue(const CHBMessageStream &stream);

    int m_12[14];
};

#endif
