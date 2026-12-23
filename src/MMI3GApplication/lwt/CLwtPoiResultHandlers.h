#ifndef CLWTPOIRESULTHANDLERS_H
#define CLWTPOIRESULTHANDLERS_H

#pragma interface

#include "CLwtPoiSearchResult.h"
#include "CLwtPoiSearchResultBase.h"

class CLwtPoiActiveHandlers {
public:
    enum { HandlerAmount = 7 };

    void clear() __asm__("FUN_08f1c2fc");
    unsigned getAmount() const __asm__("FUN_08f1c328");
    CLwtPoiSearchResultBase **getHandler(unsigned index) __asm__("FUN_08f1c338");
    void add(CLwtPoiSearchResultBase *const &handler) __asm__("FUN_08f1c34e");
    int hasHandler(CLwtPoiSearchResultBase *const &handler)
    {
        for (unsigned i = 0; i < getAmount(); i++) {
            if (*getHandler(i) == handler)
                return 1;
        }
        return 0;
    }

private:
    int m_reserved;
    CLwtPoiSearchResultBase *m_handlers[HandlerAmount];
    unsigned m_amount;
};

class CLwtPoiResultHandlers {
public:
    CLwtPoiSearchResultBase *getHandler(unsigned kind) __asm__("FUN_08f1c17c");
    void setHandler(unsigned kind, CLwtPoiSearchResultBase *handler) __asm__("FUN_08f1c268");
    int add(const SLwtPoiRequest &request, int isActive) __asm__("FUN_08f1c374");
    int finish(const SLwtPoiRequest &request, CLwtPoiResultList *list) __asm__("FUN_08f1c284");
    void clear() __asm__("FUN_08f1c310");
    void notify(const CLwtPoiResultHandle &handle) __asm__("FUN_08f1c410");

private:
    CLwtPoiSearchResultBase *m_handlers[CLwtPoiActiveHandlers::HandlerAmount];
    CLwtPoiActiveHandlers m_active;
};

CLwtPoiResultHandlers *getLwtPoiResultHandlers() __asm__("FUN_08f1c4ec");
int failLwtPoiRequest(const SLwtPoiRequest &request) __asm__("FUN_08f1c530");

#endif
