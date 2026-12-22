#ifndef CRGXACMAP_H
#define CRGXACMAP_H

#pragma interface

class CRGXacMapBase {
public:
    virtual ~CRGXacMapBase();
};

class CRGXacMap : public CRGXacMapBase {
public:
    virtual ~CRGXacMap();
    int lacksFirstAttribute(unsigned segment) __asm__("FUN_082c2970");
    int lacksSecondAttribute(unsigned segment) __asm__("FUN_082c2998");
    int lacksThirdAttribute(unsigned segment) __asm__("FUN_082c29c0");
    int lacksFourthAttribute(unsigned segment) __asm__("FUN_082c29e8");
};

#endif
