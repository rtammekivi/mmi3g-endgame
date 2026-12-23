/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN14SLwtPoiRequestC1Ev=0x08f1e0b4 _ZN13SLwtPoiFilterC1Ev=0x08efcea8 memset=0x0804b7cc */
#include "CLwtPoiSearchResultBase.h"

extern "C" void *memset(void *target, int value, unsigned size);

SLwtPoiRequest::SLwtPoiRequest()
    : m_handle(0)
    , m_job(0)
    , m_queue(0)
    , m_search(0)
    , m_x(0)
    , m_y(0)
    , m_width(0)
    , m_length(0)
    , m_flags(0)
    , m_mode(0)
    , m_country(0)
    , m_language(0)
    , m_1192(0)
    , m_1196(0)
    , m_1200(0)
    , m_1204(-1)
    , m_isWide(0)
    , m_hasPosition(0)
{
    m_name[0] = 0;
    m_street[0] = 0;
    m_city[0] = 0;
    memset(m_names, 0, sizeof m_columns);
}
