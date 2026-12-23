/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14CBlockIteratorC1EPKvj=0x080b625e memcpy=0x08049910 */
#include "CBlockIterator.h"
#include "CLwtPhonemeReader.h"
#include "lwtText.h"

int CLwtPhonemeReader::setTexts(SLwtPhonemeReply *reply, int country)
{
    int size = sizeof *reply;
    CLwtPhonemeItem *item = reply->m_items;
    CLwtPhonemeItem *last = 0;
    while (item) {
        getLwtText(item->m_text, CLwtPhonemeItem::TextSize, 5000, country, 0, item->m_type);
        last = item;
        item = item->getNext();
    }
    if (last) {
        size = last->getSize() + (char *)last - (char *)reply;
        reply->m_hasPhonemes = 1;
    }
    return size;
}

void SLwtPhonemeReply::init()
{
    m_type = 0;
    m_isFound = 0;
    m_index = 0;
    m_language = 0;
    m_hasPhonemes = 0;
    m_amount = 0;
    m_details[0] = 0;
    m_name[0] = 0;
    m_typeText[0] = 0;
    m_groupText[0] = 0;
    m_categoryText[0] = 0;
    m_items->m_next = 0;
    m_items->m_text[0] = 0;
    m_items->m_phoneme[0] = 0;
}
