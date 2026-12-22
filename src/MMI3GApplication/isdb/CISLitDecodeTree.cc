/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: __sdivsi3_i4=0x08048e3c _ZN11CHeapObjectC2EhP22CHeapObjectBasePointer=0x080b6a3c _ZN11CHeapObjectD2Ev=0x080b6b00 _ZN18CHeapObjectPointerC2ERKS_=0x08cc4888 _ZN18CHeapObjectPointerC1ERKS_=0x08cc4888 _ZN18CHeapObjectPointerC2EP11CHeapObject=0x08cc48a0 _ZN18CHeapObjectPointerC2ER22CHeapObjectBasePointer=0x08cc48b4 _ZN18CHeapObjectPointerC2ER22CHeapObjectBasePointerP17CHeapObjectLoaderP13CHeapJobQueuei=0x08cc48cc _ZN18CHeapObjectPointerD2Ev=0x08cc48ec _ZN18CHeapObjectPointerD1Ev=0x08cc4900 _ZN11CDataBufferC1Ei=0x0924b5dc _ZN11CDataBufferD1Ev=0x0924b5ec _ZN14CBlockIteratorC1EPKvj=0x080b625e _ZN22CHeapObjectBasePointerC1Ev=0x080b8be0 _ZN22CHeapObjectBasePointerD1Ev=0x080b8bec _ZN17CGdbRefTableEntryC1Ev=0x08cb7080 _ZN17CGdbRefTableEntryD1Ev=0x08cb709c memset=0x0804b7cc memcpy=0x08049910 sprintf=0x0804bf58 strcpy=0x08048cd0 _ZN9CHeapLockC1ER6CMutex=0x080b8bb8 _ZN9CHeapLockD1Ev=0x080b8b88 _Znwj=0x0807e738 __lshrdi3=0x093caae0 _ZN15CISLitTreeTableC1Ev=0x08cdc534 _ZN16CISLitDecodeTreeC1Eiii=0x08cdc54c _ZN12CISLitBufferD1Ev=0x08cdb820 _ZN17CISLitIndexBufferD1Ev=0x08cdbef8 _ZdaPv=0x0807e79c _ZdlPv=0x0807e414 */
#include "CISLitDecodeTree.h"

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
