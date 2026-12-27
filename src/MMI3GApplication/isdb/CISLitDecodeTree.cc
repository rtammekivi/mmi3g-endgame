/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: _Znwj=0x0807e738 _ZN15CISLitTreeTableC1Ev=0x08cdc534 _ZN16CISLitDecodeTreeC1Eiii=0x08cdc54c _ZN12CISLitBufferD1Ev=0x08cdb820 _ZN17CISLitIndexBufferD1Ev=0x08cdbef8 _ZdaPv=0x0807e79c _ZdlPv=0x0807e414 __lshrdi3=0x093caae0 */
#include "CISLitDecodeTree.h"

extern const CISLitCodeEntry s_codes1[] __asm__("d_09a5ae08");
extern const CISLitCodeEntry s_codes2[] __asm__("d_09a5ad48");
extern const CISLitCodeEntry s_codes3[] __asm__("d_09a5add8");
extern const CISLitCodeEntry s_codes4[] __asm__("d_09a5ada8");
extern const CISLitCodeEntry s_codes6[] __asm__("d_09a5ac48");
extern const CISLitCodeEntry s_codes7[] __asm__("d_09a5abe8");
extern const CISLitCodeEntry s_codes8[] __asm__("d_09a5ab78");
extern const CISLitCodeEntry s_codes10[] __asm__("d_09a5ab48");
extern const CISLitCodeEntry s_codes11[] __asm__("d_09a5ab08");
extern const CISLitCodeEntry s_codes12[] __asm__("d_09a5aa58");
extern const CISLitCodeEntry s_codes13[] __asm__("d_09a5a9a8");
extern const CISLitCodeEntry s_codes14[] __asm__("d_09a5a978");
extern const CISLitCodeEntry s_codes15[] __asm__("d_09a5a948");
extern const CISLitCodeEntry s_codes16[] __asm__("d_09a5a8f8");
extern const CISLitCodeEntry s_codes17[] __asm__("d_09a5a8a8");
extern const CISLitCodeEntry s_codes18[] __asm__("d_09a5a848");
extern const CISLitCodeEntry s_codes19[] __asm__("d_09a5a838");
extern const unsigned short s_utf8Characters[] __asm__("d_09a5a738");

static inline int isTerminalCode(unsigned long long code) { return (code & CISLitDecodeTree::CodeMask) == CISLitDecodeTree::CodeMask; }

void CISLitBuffer::clear()
{
    delete[] m_data;
    m_data = 0;
    m_size = 0;
    m_position = 0;
}

CISLitBuffer::~CISLitBuffer()
{
    clear();
}

void CISLitIndexBuffer::clear()
{
    delete[] m_keys;
    delete[] m_values;
    m_keys = 0;
    m_keyAmount = 0;
    m_values = 0;
    m_valueAmount = 0;
    m_valueSize = 0;
}

CISLitIndexBuffer::~CISLitIndexBuffer()
{
    clear();
}

int CISLitDecodeTree::getUtf8Length(const char *text) const
{
    if (!text)
        return 0;
    unsigned char first = *text;
    if ((signed char)first >= 0)
        return 1;
    if ((first & 0xe0) == 0xc0)
        return 2;
    if ((first & 0xf0) == 0xe0)
        return 3;
    return 1;
}

CISLitTreeTable::CISLitTreeTable()
{
    for (int index = 0; index < NodeAmount; index++)
        m_nodes[index].code = 0;
}

CISLitDecodeTree::CISLitDecodeTree(int encoding, int type, int size)
{
    m_encoding = encoding;
    m_type = type;
    m_size = size;
}

int CISLitDecodeTree::isTerminal(const unsigned char *text) const
{
    unsigned long long code = findNode(&text);
    return isTerminalCode(code);
}

int CISLitDecodeTree::isTerminal(int character) const
{
    char text[8];
    if (m_encoding == EncodingUtf8) {
        encodeUtf8(character, text);
    } else {
        text[0] = character;
        text[1] = 0;
    }
    return isTerminal((const unsigned char *)text);
}

void CISLitTreeCache::clear()
{
    for (int tree = 0; tree < TreeAmount; tree++) {
        for (int entry = 0; entry < EntryAmount; entry++) {
            for (int variant = 0; variant < VariantAmount; variant++)
                m_entries[tree][entry][variant] = 0;
        }
    }
}

void CISLitTreeCache::destroy()
{
    for (int encoding = 0; encoding <= 1; encoding++) {
        for (int type = 0; type <= 19; type++) {
            for (int size = 0; size <= 1; size++) {
                CISLitDecodeTree *&tree = m_entries[encoding][type][size];
                if (tree) {
                    delete tree;
                    tree = 0;
                }
            }
        }
    }
}

static inline int hasNext(unsigned long long code) { return !(code & 1); }


static inline int isMissing(const void *data) { return data == 0; }

static inline int isNone(int size) { return size <= 0; }

static inline int isLast(int shift) { return shift <= 31; }

static inline int isAbove(unsigned index, unsigned last) { return index > last; }

CISLitDecodeTree *CISLitTreeCache::getTree(unsigned encoding, unsigned type, int size, int isCreated)
{
    if (isAbove(encoding, TreeAmount - 1) | isAbove(type, EntryAmount - 1)) {
        encoding = 0;
        type = 0;
    }
    CISLitDecodeTree *tree = m_entries[encoding][type][size ? 1 : 0];
    if (!tree) {
        if (isCreated) {
            tree = createLitTree(encoding, type, size);
            m_entries[encoding][type][size] = tree;
        }
    }
    return tree;
}


static inline int hasMask(unsigned long long code, unsigned mask) { return (code & mask) == mask; }

void CISLitDecodeTree::storeCode(unsigned long long code, unsigned char *target)
{
    unsigned value = code >> 32;
    target[3] = value;
    value >>= 8;
    target[2] = value;
    value >>= 8;
    target[1] = value;
    value >>= 8;
    target[0] = value;
}

int CISLitDecodeTree::decode(const unsigned char *text, int maximum, short *characters, int isStart) const
{
    if (isMissing(text) | isNone(maximum) || !characters)
        return 0;
    int amount = 0;
    int hasMore;
    do {
        hasMore = 0;
        const unsigned char *start = text;
        int character = m_encoding == EncodingUtf8 ? decodeUtf8(&text) : *text++;
        if (amount < maximum)
            characters[amount++] = character;
        if (!character)
            break;
        unsigned long long code = findNode(&start);
        while ((code & 3) == 3) {
            int next;
            if (m_encoding == EncodingUtf8) {
                unsigned char buffer[4];
                storeCode(code, buffer);
                const unsigned char *position = buffer;
                next = decodeUtf8(&position);
            } else {
                next = (unsigned char)(code >> 56);
            }
            if (next) {
                if (amount == 1) {
                    if (isStart) {
                        if (hasMask(code, CodeMask))
                            amount = 0;
                    }
                }
                if (amount < maximum)
                    characters[amount++] = next;
                if ((code & 7) == 7)
                    code = findCode(code);
                else
                    code = 0;
            } else {
                hasMore = 1;
                code = 0;
            }
        }
    } while (hasMore);
    return amount;
}

unsigned long long CISLitDecodeTree::findCode(unsigned long long key) const
{
    const CISLitTreeNode *table = m_table.m_nodes;
    const CISLitTreeNode *node;
    for (int shift = 56;; shift -= 8) {
        node = &table[(unsigned char)(key >> shift)];
        unsigned long long next = (node->code ^ 1) & 1;
        if (!(int)next)
            break;
        table = node->next;
        if (isMissing(table) | isLast(shift))
            return 0;
    }
    return node->code;
}

unsigned long long CISLitDecodeTree::findNode(const unsigned char **text) const
{
    const unsigned char *cursor = *text;
    if (!cursor)
        return 0;
    const CISLitTreeNode *table = m_table.m_nodes;
    for (;;) {
        const CISLitTreeNode *node = &table[*cursor++];
        unsigned long long next = (node->code ^ 1) & 1;
        if ((int)next) {
            table = node->next;
            if (!table)
                return 0;
        } else {
            *text = cursor;
            return node->code;
        }
    }
}

static inline unsigned readShort(const char *&data)
{
    unsigned value = (unsigned char)*data++ << 8;
    value |= (unsigned char)*data++;
    return value;
}

static inline int isType(int type, int expected) { return type == expected; }

static inline int isPresent(const void *data) { return data != 0; }

void CISLitDecodeTree::load(int type, const char *text, int size)
{
    if ((isType(type, FileType) & isPresent(text)) && size > 8) {
        const char *end = text + size;
        const char *data = text;
        unsigned version = readShort(data);
        unsigned short amount = readShort(data);
        unsigned entrySize = readShort(data);
        unsigned headerSize = readShort(data);
        if ((isAbove(version, 7) & isAbove(entrySize, 21)) && headerSize >= version) {
            data += headerSize - 8;
            while (amount && data + 22 < end) {
                char bytes[8];
                char value[8];
                copyLitText(bytes, data, 8);
                data += 8;
                copyLitText(value, data, 8);
                data += 8;
                unsigned flags = readShort(data) << 16;
                flags |= readShort(data);
                unsigned length = readShort(data);
                addCode(bytes, value, length, flags);
                data += entrySize - 22;
                amount--;
            }
        }
    }
}

CISLitDecodeTree *createLitTree(unsigned encoding, unsigned type, int size)
{
    CISLitDecodeTree *tree = new CISLitDecodeTree(encoding, type, size);
    if (tree) {
        const CISLitCodeEntry *codes = s_codes1;
        int amount = 0;
        switch (type) {
        case 3:
            codes = s_codes3;
            amount = 3;
            break;
        case 4:
            codes = s_codes4;
            amount = 3;
            break;
        case 1:
            codes = s_codes1;
            amount = 6;
            break;
        case 2:
            codes = s_codes2;
            amount = 6;
            break;
        case 6:
            codes = s_codes6;
            amount = 16;
            break;
        case 7:
            codes = s_codes7;
            amount = 6;
            break;
        case 8:
            codes = s_codes8;
            amount = 7;
            break;
        case 10:
            codes = s_codes10;
            amount = 3;
            break;
        case 11:
            codes = s_codes11;
            amount = 4;
            break;
        case 12:
            codes = s_codes12;
            amount = 11;
            break;
        case 13:
            codes = s_codes13;
            amount = 11;
            break;
        case 14:
            codes = s_codes14;
            amount = 3;
            break;
        case 15:
            codes = s_codes15;
            amount = 3;
            break;
        case 16:
            codes = s_codes16;
            amount = 5;
            break;
        case 17:
            codes = s_codes17;
            amount = 5;
            break;
        case 18:
            codes = s_codes18;
            amount = 6;
            break;
        case 19:
            codes = s_codes19;
            amount = 1;
            break;
        }
        for (int i = 0; i < amount; i++) {
            const CISLitCodeEntry *entry = codes++;
            int flags = (entry->m_description ? 1 : 0) << 4;
            if (encoding == CISLitDecodeTree::EncodingUtf8) {
                char bytes[12];
                char value[12];
                convertToUtf8(entry->m_bytes, bytes, 10);
                convertToUtf8(entry->m_value, value, 10);
                tree->addCode(bytes, value, entry->m_length, flags);
            } else {
                tree->addCode(entry->m_bytes, entry->m_value, entry->m_length, flags);
            }
        }
        if (encoding == CISLitDecodeTree::EncodingUtf8) {
            char value[16];
            encodeUtf8(254, value);
            for (unsigned length = 1, i = 0; i < 127; i++) {
                char bytes[12];
                encodeUtf8(s_utf8Characters[i], bytes);
                tree->addCode(bytes, value, length++, 16);
            }
        }
        if (size) {
            char value[12];
            int length = 1;
            if (encoding == CISLitDecodeTree::EncodingUtf8) {
                encodeUtf8(255, value);
            } else {
                value[0] = -1;
                value[1] = 0;
            }
            for (int i = 0; i < 10; i++) {
                char bytes[12];
                bytes[0] = i + '0';
                bytes[1] = 0;
                tree->addCode(bytes, value, length++, 16);
            }
        }
    }
    return tree;
}
