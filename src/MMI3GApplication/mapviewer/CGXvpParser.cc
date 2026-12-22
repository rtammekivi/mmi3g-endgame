/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN14CGXvpBitReaderC1EPKvi=0x08d5e29c _ZN14CGXvpBitReaderD1Ev=0x08d5e2b4 _ZN11CGXvpParserC1EPKji=0x08d5d298 _ZN7CHBListIPvEixEi=0x0805f3e4 _ZN7CHBListIPvE6appendERKS0_=0x0805f580 _ZN7CHBListIPvED2Ev=0x0805f374 */
#include "CGXvpParser.h"

enum CGXvpTag {
    TAG_PATHS = 0x50415448,
    TAG_GROUPS = 0x47524f55,
    TAG_STYLES = 0x5354594c,
    TAG_VERSION_0 = 0x58565030,
    TAG_VERSION_2 = 0x58565032,
    TAG_VERSION_3 = 0x58565033
};

enum { NO_STYLE_ID = 0xffff };

static inline int toFixed(int value)
{
    return value << 12;
}

int CGXvpParser::findBlocks()
{
    const unsigned int *block = m_data;
    if (!block)
        return 0;
    const unsigned int *end = block;
    m_header = 0;
    m_groups = 0;
    m_paths = 0;
    m_styles = 0;
    do {
        switch (*block) {
        case TAG_VERSION_2:
        case TAG_VERSION_3:
            m_header = (const CGXvpBlock *)block;
            end = block + block[2];
            break;
        case TAG_GROUPS:
            m_groups = (const CGXvpBlock *)block;
            break;
        case TAG_STYLES:
            m_styles = (const CGXvpBlock *)block;
            break;
        case TAG_PATHS:
            m_paths = (const CGXvpBlock *)block;
            break;
        }
        block += block[1];
    } while (block < end);
    return 1;
}

void CGXvpParser::parseStyles()
{
    if (!m_styles || !m_picture)
        return;
    unsigned int count = m_styles->m_count;
    for (unsigned int i = 0; i < count; i++) {
        CGXvpBitReader reader((const unsigned int *)m_styles + m_styles->m_offsets[i], 0);
        int hasFill = reader.read(1) != 0;
        int hasLine = reader.read(1) != 0;
        int id = NO_STYLE_ID;
        if (m_version > 2) {
            int hasId = reader.read(1) != 0;
            reader.read(5);
            if (hasId)
                id = reader.readWord();
        }
        CGXvpStyle *style = m_picture->addStyle(id);
        if (hasFill) {
            readPaint(reader, style->m_fill);
            style->m_fillRule = reader.read(1);
        }
        if (hasLine) {
            readPaint(reader, style->m_line);
            style->m_lineWidth = toFixed(reader.read(16));
            style->m_lineJoin = reader.read(2);
            style->m_lineCap = reader.read(2);
            style->m_miterLimit = toFixed(reader.read(16));
        }
    }
}

void CGXvpParser::parseGroups()
{
    const CGXvpBlock *groups = m_groups;
    if (!groups || !m_picture)
        return;
    unsigned int groupCount = groups->m_count;
    const CGXvpGroupEntry *entry = (const CGXvpGroupEntry *)groups->m_offsets;
    for (unsigned int i = 0; i < groupCount; i++, entry++) {
        unsigned short id = entry->id();
        int first = entry->m_firstPath;
        unsigned int count = entry->m_pathCount;
        CGXvpGroup *group = m_picture->addGroup(id);
        for (unsigned int j = 0; j < count; j++) {
            CGXvpPath *path = m_picture->m_paths[first + j];
            group->m_paths.append(path);
        }
    }
}

CGXvpPicture *parseXvpPicture(const unsigned int *data)
{
    CGXvpPicture *picture = 0;
    if (data && (*data == TAG_VERSION_2 || *data == TAG_VERSION_3)) {
        CGXvpParser parser(data, *data - TAG_VERSION_0);
        picture = parser.parse();
    }
    return picture;
}
