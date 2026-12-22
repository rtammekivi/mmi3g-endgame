/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: _ZN15CISLitTreeTableC1Ev=0x08cdc534 _ZN16CISLitDecodeTreeC1Eiii=0x08cdc54c _ZN12CISLitBufferD1Ev=0x08cdb820 _ZN17CISLitIndexBufferD1Ev=0x08cdbef8 _ZdaPv=0x0807e79c */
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
