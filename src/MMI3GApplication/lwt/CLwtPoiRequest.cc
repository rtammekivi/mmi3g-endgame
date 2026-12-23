/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: memset=0x0804b7cc memcpy=0x08049910 */
#pragma interface

#include "CISLitText.h"
#include "CLwtPoiSearchResultBase.h"

extern "C" {
void *memcpy(void *target, const void *source, unsigned size);
}

void SLwtPoiRequest::copyMessage(const SLwtPoiMessage *message, int search)
{
    m_handle = message->m_job;
    m_job = message->m_handle;
    m_queue = message->m_queue;
    m_8 = message->m_4;
    m_search = search;
    m_x = message->m_x;
    m_y = message->m_y;
    m_flags = message->m_flags;
    m_mode = message->m_country;
    m_width = message->m_width;
    m_length = message->m_length;
    m_maximum = message->m_maximum;
    m_country = message->m_mode;
    m_language = message->m_language;
    m_1192 = message->m_1436;
    m_1196 = message->m_1440;
    m_1200 = message->m_1444;
    m_1204 = message->m_1188;
    copyLitText(m_selection, message->m_selection, sizeof m_selection);
    copyLitText(m_options, message->m_options, sizeof m_options);
    copyLitText(m_name, message->m_name, sizeof m_name);
    copyLitText(m_street, message->m_street, sizeof m_street);
    copyLitText(m_city, message->m_city, sizeof m_city);
    memcpy(m_filters, message->m_filters, message->m_filterAmount * sizeof m_filters[0]);
    m_filterAmount = message->m_filterAmount;
    m_1728 = message->m_1192;
    copyLitText(m_phone, message->m_phone, sizeof m_phone);
    copyLitText(m_detail, message->m_detail, sizeof m_detail);
}

void SLwtPoiRequest::setCategory(const SLwtPoiMessage *message)
{
    copyMessage(message, SearchCategory);
    m_categoryKind = message->m_1976;
    m_categoryType = message->m_1960;
    m_typeX = message->m_1964;
    m_typeY = message->m_1968;
    m_typeNumber = message->m_1972;
    m_hasPosition = 0;
    m_isWide = (unsigned)m_flags >> 5 & 1;
}

void SLwtPoiRequest::setNames(const SLwtPoiMessage *message)
{
    copyMessage(message, SearchNames);
    memcpy(m_columns, (const char *)message + 1968, sizeof m_columns);
    m_hasPosition = 1;
    m_isWide = 0;
}

int SLwtPoiRequest::isEqual(const SLwtPoiRequest &other) const
{
    int isEqual = 0;
    if (m_search == other.m_search && m_search && m_x == other.m_x && m_y == other.m_y && m_width == other.m_width && m_length == other.m_length
        && m_maximum == other.m_maximum) {
        if (m_search == SearchNames) {
            unsigned short i = 0;
            do {
                isEqual = compareLitText(m_names[i], other.m_names[i]) == 0;
                i++;
                if (!isEqual)
                    break;
            } while (i < NameAmount + 1);
        } else if (m_categoryKind == other.m_categoryKind) {
            switch (m_categoryKind) {
            case 0:
                isEqual = m_typeX == other.m_typeX && m_typeY == other.m_typeY;
                break;
            case 1:
                isEqual = 1;
                break;
            case 2:
                isEqual = m_categoryType == other.m_categoryType;
                break;
            case 3:
                isEqual = m_typeX == other.m_typeX;
                break;
            case 4:
                isEqual = m_typeX == other.m_typeX && m_typeY == other.m_typeY;
                break;
            }
        }
    }
    return isEqual;
}
