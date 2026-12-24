/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN19CLwtPoiResultHandleC1ENS_5StateE=0x08f1c19a _ZN19CLwtPoiResultHandleC1EP17CLwtPoiResultListNS_5StateEit=0x08f1c1b4 */
#pragma interface

#include "CLwtPoiResultHandlers.h"

CLwtPoiResultHandle::CLwtPoiResultHandle(CLwtPoiResultList *list, State state, int isMore, unsigned short amount)
    : m_list(list)
    , m_state(state)
    , m_isMore(isMore)
    , m_amount(amount)
{
}

int CLwtPoiResultHandlers::finish(const SLwtPoiRequest &request, CLwtPoiResultList *list)
{
    int result = 0;
    CLwtPoiSearchResultBase *handler = getHandler(request.m_1204);
    if (handler) {
        handler->setRequest(request);
        result = handler->handleResult(CLwtPoiResultHandle(list, CLwtPoiResultHandle::StateFinished, 0, (short)(list->getAmount() + 0)));
    }
    return result;
}

int CLwtPoiResultHandlers::add(const SLwtPoiRequest &request, int isActive)
{
    int result = 0;
    CLwtPoiSearchResultBase *handler = getHandler(request.m_1204);
    if (handler) {
        int isKnown = 0;
        for (unsigned i = 0; i < m_active.getAmount(); i++) {
            if (*m_active.getHandler(i) == handler) {
                isKnown = 1;
                break;
            }
        }
        if (isKnown) {
            result = handler->isFinished(request, isActive);
        } else {
            m_active.add(handler);
            result = 1;
            handler->setRequest(request);
        }
    }
    return result;
}

void CLwtPoiResultHandlers::clear()
{
    m_active.clear();
}

int failLwtPoiRequest(const SLwtPoiRequest &request)
{
    int result = 0;
    unsigned kind = request.m_1204;
    CLwtPoiSearchResultBase *handler = getLwtPoiResultHandlers()->getHandler(kind);
    if (handler) {
        handler->setRequest(request);
        result = handler->handleResult(CLwtPoiResultHandle(CLwtPoiResultHandle::StateFailed));
    }
    return result;
}
