/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: _ZN13CSectionTypesC1EPKii=0x08207834 */
#include "CGrmCommunication.h"

extern const char s_sectionsFailed[] __asm__("s_0941c7f8");

struct SPackedSegmentId {
    int m_part[4];
};

struct SGrmSectionsRequest {
    int m_orderNumber;
    int m_orderType;
    int m_route;
    SGrmSender m_sender;
    int m_20;
    int m_count;
    int m_level;
    int m_getOption;
    SPackedSegmentId m_segment;
    int m_types[40];
    int m_typeCount;
    SPackedSegmentId m_scope;
};

class CSectionTypes {
public:
    CSectionTypes(const int *types, int count);

private:
    const int *m_types;
    int m_count;
};

class CRouteManager {
public:
    int getHierarchicalRouteSections(int orderNumber, int orderType, const SGrmSender &sender, int route,
                                     const SPackedSegmentId *segment, char level, int getOption, int count, int skip,
                                     const CSectionTypes &types, const SPackedSegmentId *scope, int isMapDisplay)
        __asm__("FUN_082011b8");
};

void CGrmCommunication::getHierarchicalRouteSections(CRouteManager *manager, const SGrmSectionsRequest *request)
{
    int isSent = 0;
    CSectionTypes types(request->m_types, request->m_typeCount);
    isSent = manager->getHierarchicalRouteSections(
        request->m_orderNumber, request->m_orderType, request->m_sender, request->m_route, &request->m_segment,
        request->m_level, request->m_getOption, request->m_count, 0, types, &request->m_scope, 0);
    if (!isSent)
        sendResultError((const SGrmRequest *)request, s_sectionsFailed);
}
