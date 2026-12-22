/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-delete-null-pointer-checks -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN24CLwtSDSDataCollectorBaseC2Ev=0x08f20780 _ZTV29CLwtSDSDataCollectorPoiSearch=0x09921e68 _ZN29CLwtSDSDataCollectorPoiSearchC1EP19CLwtPoiSearchResultisii=0x08f2214c __movstrSI12_i4=0x0804d180 strlen=0x0804cc08 strstr=0x0804ae2c */
#pragma interface

#include "CLwtPoiSearchResult.h"
#include "CLwtSDSDataCollector.h"
#include "lwtTracing.h"

extern "C" {
unsigned strlen(const char *text);
char *strstr(const char *text, const char *part);
}

extern const char numberMark[] __asm__("s_09921e84");
extern const char categoryMark[] __asm__("s_09921e88");
extern const char textFormat[] __asm__("s_09921e8c");
extern const char numberedTextFormat[] __asm__("s_09921e94");
extern const char numberFormat[] __asm__("s_09921ea0");
extern const char positionFormat[] __asm__("s_09921ea4");
extern const char typeNotSupported[] __asm__("s_09921eac");
extern const char noText[] __asm__("d_09921f0c");

static inline int isSet(const void *pointer)
{
    return pointer != 0;
}

static inline int isDifferent(int first, int second)
{
    return first != second;
}

class CLwtSDSDataCollectorPoiSearch : public CLwtSDSDataCollectorBase {
public:
    enum Kind { KindCategories = 2, KindSearch = 3 };
    enum { BufferSize = 480 };

    CLwtSDSDataCollectorPoiSearch(CLwtPoiSearchResult *result, int kind, short first, int mode, int isLatin1);
    virtual ~CLwtSDSDataCollectorPoiSearch();
    virtual int getData(int type, char *buffer, int size) __asm__("FUN_08f21d98");
    virtual int moveToFirst() __asm__("FUN_08f22078");
    virtual int moveToNext() __asm__("FUN_08f220c0");

private:
    CLwtPoiSearchResult *m_result;
    int m_kind;
    short m_index;
    short m_amount;
    int m_isLatin1;
    const CLwtPoiItem *m_item;
    int m_isValid;
    SLwtPosition m_position;
    int m_distance;
    short m_direction;
};

int CLwtPoiSearchResult::select(const char *text, short first, int mode)
{
    m_mode = mode;
    m_result = m_list->select(text, mode);
    if (m_result >= 0) {
        m_selected = m_result;
        m_first = first;
    }
    return m_selected != NotFound;
}

CLwtSDSDataCollectorPoiSearch::CLwtSDSDataCollectorPoiSearch(CLwtPoiSearchResult *result, int kind, short first, int mode, int isLatin1)
    : m_result(result), m_kind(kind), m_index(0), m_amount(0), m_isLatin1(isLatin1), m_item(0), m_isValid(0), m_position(lwtNoPosition),
      m_distance(0), m_direction(0)
{
    if (m_result)
        m_result->select(noText, first, mode != 1 && mode != 2);
}

int CLwtSDSDataCollectorPoiSearch::getData(int type, char *buffer, int size)
{
    int length = 0;
    char text[BufferSize];
    if (isSet(m_item) & isSet(buffer)) {
        buffer[length] = 0;
        char *target = text;
        const char *source;
        switch (type) {
        case ColumnPoiIdentifier:
        case ColumnNumber:
            if (strstr(m_item->m_name, numberMark) || strstr(m_item->m_name, categoryMark) || m_kind == KindSearch) {
                length = navPrint(buffer, size, textFormat, m_item->m_name);
            } else {
                const CLwtPoiItem &item = *m_item;
                length = navPrint(buffer, size, numberedTextFormat, item.m_name, item.m_identifier);
            }
            if (m_isLatin1) {
                if (buffer && convertToUtf8(buffer, size, text, sizeof text))
                    length = strlen(buffer);
                else
                    length = 0;
            }
            break;
        case ColumnText:
            source = m_item->m_name;
            while (isDifferent(*source, 0) & isDifferent(*source, '\t'))
                *target++ = *source++;
            *target = 0;
            length = navPrint(buffer, size, textFormat, text);
            if (m_isLatin1) {
                if (buffer && convertToUtf8(buffer, size, text, sizeof text))
                    length = strlen(buffer);
                else
                    length = 0;
            }
            break;
        case ColumnDirection:
            if (m_isValid)
                length = navPrint(buffer, size, numberFormat, getLwtDirection(m_item->m_direction));
            break;
        case ColumnDistance:
            if (m_isValid)
                length = navPrint(buffer, size, numberFormat, m_item->m_distance / 10 + (m_item->m_distance % 10 > 4));
            break;
        case ColumnPosition:
            if (m_isValid) {
                SLwtPosition position = m_item->m_position;
                SLwtPosition converted;
                convertCoordinates(LwtFormatStored, position.m_x, position.m_y, LwtFormatSDS, &converted.m_x, &converted.m_y);
                length = navPrint(buffer, size, positionFormat, converted.m_x, converted.m_y);
            }
            break;
        case ColumnIcon:
            if (m_isValid)
                length = navPrint(buffer, size, numberFormat, m_item->m_icon);
            break;
        case ColumnCategory:
            if (m_kind == KindSearch)
                length = navPrint(buffer, size, numberFormat, m_item->m_category);
            else if (m_kind == KindCategories)
                length = navPrint(buffer, size, numberFormat, m_item->m_identifier);
            break;
        case ColumnPhoneme:
            break;
        default:
            lwtTrace(lwtTraceInfo, typeNotSupported, type);
            break;
        }
    }
    return length;
}
