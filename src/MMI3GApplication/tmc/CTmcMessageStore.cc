/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memcpy=0x08049910 */
#include "CTmcMessageStore.h"

enum { eFieldCount = 12, eLayoutSize = 72, eFieldAlignment = 4, eExtensionHeader = 8 };
enum { eRecordLocations = 5 };
enum { eFieldRouteStart = 4, eFieldRouteEnd, eFieldRouteExit };

void *hbMemset(void *destination, int value, unsigned size) __asm__("FUN_0804b7cc");
extern "C" void *memcpy(void *destination, const void *source, unsigned size);

inline int isMissing(const void *a, const void *b)
{
    return a == 0 || b == 0;
}

inline void writeCode(unsigned char *bytes, const unsigned short &code)
{
    *bytes++ = code >> 8;
    *bytes = code;
}

inline int isUsable(const void *memory, unsigned offset)
{
    return (memory != 0) & (offset != 0);
}

void CTmcMessageStore::append(CTmcRecordList *list, unsigned offset)
{
    if (isUsable(m_base, offset)) {
        recordAt(offset)->m_next = 0;
        if (!list->m_last) {
            list->m_first = offset;
            list->m_last = offset;
        } else {
            recordAt(list->m_last)->m_next = offset;
            list->m_last = offset;
        }
    }
}

int CTmcMessageStore::buildFreeList(CTmcRecordLayout *layout)
{
    if (layout->m_active.m_first || layout->m_deleted.m_first || layout->m_hidden.m_first)
        return 0;
    clear(&layout->m_free);
    unsigned last = layout->m_size - layout->m_recordSize;
    unsigned count = 0;
    for (unsigned offset = 1; offset <= last; offset += layout->m_recordSize) {
        append(&layout->m_free, offset);
        count++;
    }
    m_recordCount = count;
    return layout->m_free.m_first != 0;
}

int CTmcMessageStore::buildFieldMap(char *memory, CTmcRecordLayout *layout)
{
    layout->m_fieldCount = eFieldCount;
    layout->m_mapOffset = 0;
    layout->m_fieldOffset = eLayoutSize;
    layout->m_fieldSize = eFieldCount * sizeof(int);
    unsigned last = 0;
    unsigned count = 0;
    unsigned i;
    for (i = 0; i < eFieldCount; i++) {
        if (!m_isFieldSkipped[i]) {
            if (i > last)
                last = i;
            count++;
        }
    }
    if (!count) {
        layout->m_fieldCount = 0;
        layout->m_mapOffset = 0;
        layout->m_fieldOffset = 0;
        layout->m_fieldSize = 0;
    } else if (count != eFieldCount) {
        unsigned used = last + 1;
        if (count == used) {
            layout->m_fieldCount = count;
            layout->m_fieldSize = count * sizeof(int);
        } else {
            unsigned size = (used + eFieldAlignment) & -eFieldAlignment;
            if (layout->m_size < size) {
                layout->m_fieldCount = used;
                layout->m_fieldSize = used * sizeof(int);
            } else {
                layout->m_mapOffset = layout->m_dataOffset + 1;
                layout->m_dataOffset += size;
                layout->m_size -= size;
                char *map = memory + layout->m_mapOffset;
                *map++ = used;
                count = 0;
                for (i = 0; i < eFieldCount; i++) {
                    if (!m_isFieldSkipped[i]) {
                        map[i] = count;
                        count++;
                    } else {
                        map[i] = -1;
                    }
                }
                layout->m_fieldCount = count;
                layout->m_fieldSize = count * sizeof(int);
            }
        }
    }
    return 1;
}

int CTmcMessageStore::initialize(CTmcRecordLayout *layout, unsigned length)
{
    m_recordCount = 0;
    m_layout = 0;
    m_length = 0;
    if (!layout)
        return 0;
    if (length < eLayoutSize)
        return 0;
    layout->m_major = 3;
    layout->m_minor = 2;
    layout->m_dataOffset = eLayoutSize - 1;
    layout->m_size = length - eLayoutSize;
    if (!buildFieldMap((char *)layout, layout))
        return 0;
    layout->m_recordSize = m_headerSize + layout->m_fieldSize + eLayoutSize;
    if (m_headerSize)
        m_headerOffset = layout->m_fieldSize + eLayoutSize;
    else
        m_headerOffset = 0;
    m_locationsPerExtension = (layout->m_recordSize - eExtensionHeader) / sizeof(CTmcLocationCode);
    clear(&layout->m_active);
    clear(&layout->m_new);
    clear(&layout->m_deleted);
    clear(&layout->m_hidden);
    if (!open(layout, length)) {
        m_layout = 0;
        return 0;
    }
    if (!buildFreeList(layout)) {
        m_layout = 0;
        return 0;
    }
    m_length = length;
    return 1;
}

unsigned CTmcMessageStore::countExtensions(unsigned offset) const
{
    unsigned count = 0;
    unsigned limit = m_recordCount;
    if (offset) {
        do {
            count++;
            if (!limit--)
                break;
            if (offset > m_size)
                break;
            const CTmcRecordExtension *extension = extensionAt(offset);
            if (!extension)
                break;
            offset = extension->m_next;
        } while (offset);
    }
    return count;
}

unsigned CTmcMessageStore::countRecords(const CTmcRecordList *list, int *extensions) const
{
    unsigned limit = m_recordCount;
    unsigned count = 0;
    unsigned offset = list->m_first;
    if (offset) {
        do {
            count++;
            if (!limit--)
                break;
            if (offset > m_size)
                break;
            const CTmcRecord *record = recordAt(offset);
            if (!record)
                break;
            if (extensions)
                *extensions += countExtensions(record->m_extension);
            offset = record->m_next;
        } while (offset);
    }
    return count;
}

int CTmcMessageStore::move(CTmcRecordList *from, CTmcRecordList *to, unsigned offset, const unsigned previous)
{
    if (isUsable(m_base, offset)) {
        unsigned first = from->m_first;
        if (!first)
            return 0;
        unsigned current = first;
        if (previous)
            current = previous;
        CTmcRecord *last = 0;
        unsigned lastOffset = 0;
        while (current) {
            CTmcRecord *record = recordAt(current);
            if (!record)
                break;
            unsigned next = record->m_next;
            if (current == offset) {
                if (!last)
                    from->m_first = next;
                else
                    last->m_next = next;
                if (!next) {
                    if (!from->m_first)
                        from->m_last = 0;
                    else
                        from->m_last = lastOffset;
                }
                append(to, current);
                return 1;
            }
            lastOffset = current;
            last = record;
            current = next;
        }
    }
    return 0;
}

CTmcRecordList *CTmcMessageStore::list(int list) const
{
    CTmcRecordLayout *layout = m_layout;
    if (!layout)
        return 0;
    switch (list) {
    case eFree:
        return &layout->m_free;
    case eDeleted:
        return &layout->m_deleted;
    case eNew:
        return &layout->m_new;
    case eActive:
        return &layout->m_active;
    case eHidden:
        return &layout->m_hidden;
    }
    return 0;
}

int CTmcMessageStore::setPosition(CTmcRecord *const record, unsigned index, const CTmcPosition &position)
{
    if (index > 1)
        return 0;
    record->m_x[index] = position.m_x;
    record->m_y[index] = position.m_y;
    record->m_positionCode = position.m_code;
    return 1;
}

void CTmcMessageStore::setUnmappedCodes(CTmcRecord *record, const unsigned short *codes)
{
    if (codes) {
        for (unsigned i = 0; i < 8; i++) {
            if (i & 1)
                record->m_codes[i / 2].m_secondCode = codes[i];
            else
                record->m_codes[i / 2].m_firstCode = codes[i];
        }
    }
}

int CTmcMessageStore::setRoutePosition(CTmcRecord *record, int start, int end, int exit)
{
    CTmcRecordLayout *layout = m_layout;
    if (!layout)
        return 0;
    int offset = layout->m_fieldOffset;
    if (!offset)
        return 0;
    unsigned startField = eFieldRouteStart;
    unsigned endField = eFieldRouteEnd;
    unsigned exitField = eFieldRouteExit;
    if (layout->m_mapOffset) {
        const unsigned char *map = (const unsigned char *)layout + layout->m_mapOffset;
        unsigned size = *map++;
        startField = startField < size ? map[startField] : -1;
        endField = endField < size ? map[endField] : -1;
        exitField = exitField < size ? map[exitField] : -1;
    }
    int *fields = (int *)((char *)record + offset);
    unsigned count = layout->m_fieldCount;
    if (startField < count)
        fields[startField] = start;
    if (endField < count)
        fields[endField] = end;
    if (exitField < count)
        fields[exitField] = exit;
    return 1;
}

void CTmcMessageStore::releaseExtensions(CTmcRecord *record)
{
    if (!record)
        return;
    unsigned offset = record->m_extension;
    if (!offset)
        return;
    CTmcRecordExtension *extension = extensionAt(offset);
    if (!extension)
        return;
    while (extension->m_next) {
        unsigned next = extension->m_next;
        CTmcRecordExtension *following = extensionAt(next);
        append(&m_layout->m_free, offset);
        offset = next;
        if (!following)
            return;
        extension = following;
    }
    append(&m_layout->m_free, offset);
}

unsigned CTmcMessageStore::allocate(int isNew)
{
    if (!m_layout)
        return 0;
    if (!m_layout->m_free.m_first)
        collect(0);
    unsigned offset = m_layout->m_free.m_first;
    if (offset) {
        CTmcRecord *record = recordAt(offset);
        m_layout->m_free.m_first = record->m_next;
        if (!record->m_next)
            m_layout->m_free.m_last = 0;
        hbMemset(record, 0, m_layout->m_recordSize);
        if (isNew)
            append(&m_layout->m_new, offset);
    }
    return offset;
}

int CTmcMessageStore::setLocations(CTmcRecord *record, unsigned count, const unsigned short *codes,
                                   const unsigned char *details)
{
    if (isMissing(m_layout, codes) || !details)
        return 0;
    unsigned written = 0;
    unsigned index = 0;
    unsigned char *bytes = &record->m_locations[0].m_details;
    while ((index < count) & (index < eRecordLocations)) {
        unsigned position = index * sizeof(CTmcLocationCode);
        bytes[position] = details[index];
        writeCode(bytes + position + 1, codes[index]);
        written++;
        index++;
    }
    if (!(count > written))
        return 1;
    unsigned offset = allocate(0);
    if (!offset)
        return 0;
    CTmcRecordExtension *extension = extensionAt(offset);
    if (!extension)
        return 0;
    extension->m_next = record->m_extension;
    record->m_extension = offset;
    bytes = &extension->m_locations[0].m_details;
    unsigned used = 0;
    while (written < count) {
        unsigned position = used * sizeof(CTmcLocationCode);
        bytes[position] = details[index];
        writeCode(bytes + position + 1, codes[index]);
        index++;
        used++;
        written++;
        if ((used >= m_locationsPerExtension) & (written < count)) {
            extension->m_used = m_locationsPerExtension;
            offset = allocate(0);
            if (!offset)
                return 0;
            CTmcRecordExtension *next = extensionAt(offset);
            if (!next)
                return 0;
            used = 0;
            next->m_next = extension->m_next;
            extension->m_next = offset;
            extension = next;
            bytes = &extension->m_locations[0].m_details;
        }
    }
    extension->m_used = used;
    return 1;
}

unsigned CTmcMessageStore::copy(unsigned offset, int isNew)
{
    if (!m_layout)
        return 0;
    unsigned copied = allocate(0);
    if (copied) {
        copyRecord(copied, offset);
        CTmcRecord *record = recordAt(copied);
        if (record) {
            unsigned extensionOffset = record->m_extension;
            record->m_useCount = 0;
            record->m_next = 0;
            if (extensionOffset) {
                const CTmcRecordExtension *source = extensionAt(extensionOffset);
                unsigned target = allocate(0);
                if (!target) {
                    append(&m_layout->m_free, copied);
                    return 0;
                }
                CTmcRecordExtension *extension = extensionAt(target);
                memcpy(extension, source, m_layout->m_recordSize);
                extension->m_next = 0;
                record->m_extension = target;
                unsigned next;
                while ((next = source->m_next) != 0) {
                    source = extensionAt(next);
                    CTmcRecordExtension *last = extension;
                    target = allocate(0);
                    if (!target) {
                        append(&m_layout->m_free, copied);
                        return 0;
                    }
                    extension = extensionAt(target);
                    memcpy(extension, source, m_layout->m_recordSize);
                    extension->m_next = 0;
                    last->m_next = target;
                }
            }
        }
        if (isNew)
            append(&m_layout->m_new, copied);
    }
    return copied;
}

int CTmcMessageStore::moveBetween(int to, int from, unsigned offset, unsigned previous)
{
    if (from == to)
        return 0;
    CTmcRecordList *source = list(from);
    CTmcRecordList *target = list(to);
    if (isMissing(source, target))
        return 0;
    return move(source, target, offset, previous);
}

void CTmcMessageStore::setWholeRoad(CTmcRecord *record, int isSet)
{
    if (isSet)
        record->m_codes[0].m_bits |= eWholeRoad;
    else
        record->m_codes[0].m_bits &= ~eWholeRoad;
}

void CTmcMessageStore::setOnRoute(CTmcRecord *record, int isSet)
{
    if (isSet)
        record->m_codes[0].m_bits |= eOnRoute;
    else
        record->m_codes[0].m_bits &= ~eOnRoute;
}

void CTmcMessageStore::setBothDirections(CTmcRecord *record, int isSet)
{
    if (isSet)
        record->m_codes[0].m_bits |= eBothDirections;
    else
        record->m_codes[0].m_bits &= ~eBothDirections;
}

void CTmcMessageStore::setOppositeDirection(CTmcRecord *record, int isSet)
{
    if (isSet)
        record->m_codes[0].m_bits |= eOppositeDirection;
    else
        record->m_codes[0].m_bits &= ~eOppositeDirection;
}

void CTmcMessageStore::setUrgent(CTmcRecord *record, int isSet)
{
    if (isSet)
        record->m_codes[0].m_bits |= eUrgent;
    else
        record->m_codes[0].m_bits &= ~eUrgent;
}

void CTmcMessageStore::setImportant(CTmcRecord *record, int isSet)
{
    if (isSet)
        record->m_codes[0].m_bits |= eImportant;
    else
        record->m_codes[0].m_bits &= ~eImportant;
}
