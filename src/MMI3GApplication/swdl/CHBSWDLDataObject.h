#ifndef CHBSWDLDATAOBJECT_H
#define CHBSWDLDATAOBJECT_H

#include "CHBString.h"

#pragma interface

class CHBSWDLDataObject {
public:
    CHBSWDLDataObject();
    virtual ~CHBSWDLDataObject();
    virtual int readData(char *buffer, unsigned size);
    virtual unsigned length();
    virtual CHBString targetTag();
    virtual unsigned address();
    virtual CHBString name();
    virtual CHBString image();
    virtual CHBString vf20();
    virtual CHBString path();
    virtual int open();
    virtual void vf2c();
};

#endif
