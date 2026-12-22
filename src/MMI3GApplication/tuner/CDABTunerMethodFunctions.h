#ifndef CDABTUNERMETHODFUNCTIONS_H
#define CDABTUNERMETHODFUNCTIONS_H

#pragma interface
#include "CHBLogFuncMethodUnclassified.h"

class CDABTunerMethod221 : public CHBLogFuncMethodUnclassified {
public:
    CDABTunerMethod221();
    virtual ~CDABTunerMethod221();
    virtual void createParams(CHBMethodSession *session);
    virtual void initParams(CHBMethodSession *session);
};

class CDABTunerMethod222 : public CHBLogFuncMethodUnclassified {
public:
    CDABTunerMethod222();
    virtual ~CDABTunerMethod222();
    virtual void createParams(CHBMethodSession *session);
    virtual void initParams(CHBMethodSession *session);
};

class CDABTunerMethodf02 : public CHBLogFuncMethodUnclassified {
public:
    CDABTunerMethodf02();
    virtual ~CDABTunerMethodf02();
    virtual void createParams(CHBMethodSession *session);
    virtual void initParams(CHBMethodSession *session);
};

class CDABTunerMethodf15 : public CHBLogFuncMethodUnclassified {
public:
    CDABTunerMethodf15();
    virtual ~CDABTunerMethodf15();
    virtual void createParams(CHBMethodSession *session);
    virtual void initParams(CHBMethodSession *session);
};

#endif
