#ifndef CLWTPOISPELLRESULT_H
#define CLWTPOISPELLRESULT_H

#pragma interface

#include "CLwtPoiSearchResult.h"
#include "CLwtPoiSearchResultBase.h"

class CLwtPoiSpellResult : public CLwtPoiSearchResultBase {
public:
    CLwtPoiSpellResult(CNavDataQueue *queue);
    virtual ~CLwtPoiSpellResult();
    virtual int handleResult(const CLwtPoiResultHandle &handle) __asm__("FUN_08f2577c");
};

class CLwtPoiAmountResult : public CLwtPoiSearchResultBase {
public:
    CLwtPoiAmountResult(CNavDataQueue *queue);
    virtual ~CLwtPoiAmountResult();
    virtual int handleResult(const CLwtPoiResultHandle &handle) __asm__("FUN_08f25518");
};

#endif
