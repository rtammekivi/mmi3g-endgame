/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: strcmp=0x0804bcd4 */
#include "navDatabase.h"

extern "C" int strcmp(const char *left, const char *right);
extern const CNavTraceChannel xacTraceChannel __asm__("d_09a5b6a4");
const char *getExternalPoiData(const SExternalPoi *poi, unsigned int offset, unsigned int end) __asm__("FUN_08ea4b34");

extern const char acdbmExtPoiDatenExtText[] __asm__("s_09880288");

const char *getExternalPoiData(const SExternalPoi *poi, unsigned int offset, unsigned int end)
{
    if (!navDatabase)
        return 0;
    if (!poi) {
        navTrace(xacTraceChannel, acdbmExtPoiDatenExtText, -1, 0x72a);
        return 0;
    }
    if (strcmp(navDatabase->m_poi.m_id, poi->m_id) != 0)
        return 0;
    const char *data = navDatabase->m_poi.m_block.m_data;
    if (!data)
        return 0;
    if (offset >= navDatabase->m_poi.m_offset && end <= navDatabase->m_poi.m_offset + navDatabase->m_poi.m_size)
        return data + offset - navDatabase->m_poi.m_offset;
    return 0;
}
