/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN24CGMapStyleResourceParser4findEjP18CGMapStyleResource=0x08d1d9a4 _ZN24CGMapStyleResourceParser6selectEii=0x08d1d76c _ZN24CGMapStyleResourceParserC1EPK16SGMapStyleHeader=0x08d1d624 _ZNK24CGMapStyleResourceParser4readEPK15SGMapStyleTablejP18CGMapStyleResource=0x08d1d89c _ZNK24CGMapStyleResourceParser9findIndexEPK15SGMapStyleTablej=0x08d1d830 _ZN15CGMapStyleMutexC1Eii=0x080847d8 */
#include "CGMapStyleResourceParser.h"

extern const char s_09831d90[] __asm__("s_09831d90");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

static inline int isAnyMissing(const void *first, const void *second)
{
    return !first || !second;
}

template <class T>
static inline const T *at(const void *base, unsigned word)
{
    return (const T *)((const unsigned *)base + word);
}

CGMapStyleResourceParser::CGMapStyleResourceParser(const SGMapStyleHeader *header)
    : m_header(header), m_group(0), m_variant(1), m_groupData(0), m_globalTable(0), m_groupTable(0),
      m_variantTable(0), m_mutex(1, 0), m_version(0)
{
    if (m_header) {
        m_version = m_header->m_version;
        if (m_header->m_globals)
            m_globalTable = at<SGMapStyleTable>(m_header, m_header->m_globals);
    }
}

void CGMapStyleResourceParser::select(int group, int variant)
{
    CGMapStyleLock lock(&m_mutex);
    if (!group) {
        m_groupTable = 0;
        m_variantTable = 0;
        m_groupData = 0;
        m_group = 0;
        m_variant = 1;
    } else if (group != m_group) {
        m_groupTable = 0;
        m_variantTable = 0;
        m_groupData = 0;
        if (!m_header) {
            hbAssertFailed(99, s_09831d90);
        } else {
            m_groupData = findGroup(group);
            if (m_groupData) {
                if (m_groupData->m_table)
                    m_groupTable = at<SGMapStyleTable>(m_header, m_groupData->m_table);
                m_variantTable = findTable(m_groupData, variant);
            }
        }
        m_variant = variant;
        m_group = group;
    } else if (variant != m_variant) {
        m_variantTable = 0;
        m_variantTable = findTable(m_groupData, variant);
        m_variant = variant;
    }
}

const SGMapStyleGroup *CGMapStyleResourceParser::findGroup(unsigned group) const
{
    const SGMapStyleGroup *result = 0;
    if (!m_header) {
        hbAssertFailed(310, s_09831d90);
    } else {
        unsigned count = m_header->m_groupCount;
        for (unsigned i = 0; i < count; i++) {
            if (at<SGMapStyleHeader>(m_header, i)->m_groups[0] == group) {
                unsigned offset = at<SGMapStyleHeader>(m_header, count)->m_groups[i];
                if (offset) {
                    result = at<SGMapStyleGroup>(m_header, offset);
                    i = count;
                }
            }
        }
    }
    return result;
}

const SGMapStyleTable *CGMapStyleResourceParser::findTable(const SGMapStyleGroup *group, unsigned variant) const
{
    const SGMapStyleTable *result = 0;
    if (!m_header) {
        hbAssertFailed(350, s_09831d90);
    } else if (variant != 1) {
        if (group) {
            unsigned count = group->m_tableCount;
            for (unsigned i = 0; i < count; i++) {
                const SGMapStyleGroup *cur = at<SGMapStyleGroup>(group, i);
                if (cur->m_tables[0] == variant) {
                    unsigned offset = at<SGMapStyleGroup>(cur, count)->m_tables[0];
                    if (offset)
                        result = at<SGMapStyleTable>(m_header, offset);
                }
            }
        }
    }
    return result;
}

int CGMapStyleResourceParser::findIndex(const SGMapStyleTable *table, unsigned key) const
{
    int index = 0;
    if (table) {
        int first = 0;
        int last = table->m_count - 1;
        key &= 0x0fffffff;
        while (first <= last) {
            int middle = (first + last) / 2;
            unsigned candidate = table->m_keys[middle] & 0x0fffffff;
            if (candidate == key) {
                index = middle + 1;
                first = last + 1;
            } else if (candidate < key) {
                first = middle + 1;
            } else {
                last = middle - 1;
            }
        }
    }
    return index;
}

void CGMapStyleResourceParser::read(const SGMapStyleTable *table, unsigned index, CGMapStyleResource *resource) const
{
    if (!table || isAnyMissing(m_header, resource)) {
        hbAssertFailed(194, s_09831d90);
        return;
    }
    unsigned key = ((const unsigned *)table)[index];
    index = ((const unsigned *)table)[table->m_count + index];
    unsigned type = key & 0xf0000000;
    switch (type) {
    case 0x20000000:
        if (index)
            *resource = CGMapStyleResource((const char *)m_header + index, key & type);
        break;
    case 0x10000000:
        if (index)
            *resource = CGMapStyleResource((const short *)m_header + index, key & type);
        break;
    case 0x40000000:
        if (index)
            *resource = CGMapStyleResource((const char *)m_header + index, key & type);
        break;
    case 0:
        if (index)
            *resource = CGMapStyleResource((const int *)m_header + index, key & type);
        break;
    case 0x30000000:
        if (index)
            *resource = CGMapStyleResource((const int *)m_header + index, key & type);
        break;
    default:
        resource->m_data = 0;
        resource->m_type = -1;
        break;
    }
}

void CGMapStyleResourceParser::find(unsigned key, CGMapStyleResource *resource)
{
    if (!resource)
        return;
    resource->m_data = 0;
    resource->m_type = -1;
    if (!(key & 0x0fffffff))
        return;
    CGMapStyleLock lock(&m_mutex);
    int index = findIndex(m_variantTable, key);
    if (index) {
        read(m_variantTable, index, resource);
    } else {
        index = findIndex(m_groupTable, key);
        if (index) {
            read(m_groupTable, index, resource);
        } else {
            index = findIndex(m_globalTable, key);
            if (index)
                read(m_globalTable, index, resource);
        }
    }
}
