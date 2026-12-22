#ifndef CATLASSURFACECONTAINER_H
#define CATLASSURFACECONTAINER_H

#pragma interface

#include "CGnTrace.h"

class COrionContainer {
public:
    virtual ~COrionContainer();
};

class CAtlasBaseContainer : public COrionContainer {
public:
    virtual ~CAtlasBaseContainer();
};

class CAtlasSurfaceContainer : public CAtlasBaseContainer {
public:
    virtual ~CAtlasSurfaceContainer();
};

#endif
