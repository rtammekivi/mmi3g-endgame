/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14CBlockIteratorC1EPKvj=0x080b625e memcpy=0x08049910 */
#include "CBlockIterator.h"
#include "CLwtPhonemeReader.h"
#include "lwtText.h"

extern "C" void *memcpy(void *target, const void *source, unsigned size);

const char *getIteratorData(const CISLitIterator *iterator) __asm__("FUN_08f1a7e8");

int CLwtPhonemeReader::read(CLwtPhonemeItem *item, unsigned size, int language)
{
    int isFound = 0;
    if (m_iterator->position(&m_location, 0, 0) != 0) {
        CISLitLocation next = m_iterator->m_tileEnd;
        if (next.m_block > -1) {
            CISLitLocation location = next;
            if (m_iterator->position(&location, 0, 0)) {
                unsigned length = m_iterator->m_poiAmount;
                CBlockIterator data(getIteratorData(m_iterator), length);
                CLwtPhonemeItem *last = 0;
                unsigned short itemSize = 0;
                while (data.m_size > 1) {
                    unsigned entrySize = data.readUInt16();
                    if (entrySize <= 3)
                        break;
                    int entryLanguage = data.readUInt8();
                    entrySize -= 3;
                    int type = data.readUInt16();
                    if (entrySize && entrySize < data.m_size) {
                        if (entryLanguage == language) {
                            const void *source = data.getData();
                            if (entrySize + CLwtPhonemeItem::HeaderSize >= size)
                                break;
                            if (last)
                                last->m_next = itemSize;
                            item->m_type = type;
                            item->m_next = 0;
                            item->m_text[0] = 0;
                            memcpy(item->m_phoneme, source, entrySize);
                            last = item;
                            item->m_phoneme[entrySize] = 0;
                            entrySize += CLwtPhonemeItem::HeaderSize - 1;
                            entrySize = (entrySize + 3) & 0xfffc;
                            itemSize = entrySize;
                            size -= entrySize;
                            isFound = 1;
                            item = (CLwtPhonemeItem *)((char *)item + entrySize);
                        }
                        data.advance(entrySize);
                    }
                }
            }
        }
    }
    return isFound;
}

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
