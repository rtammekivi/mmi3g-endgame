/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fcheck-new -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN16SLwtSearchResultC1Ev=0x08f1aa98 _ZN13CLwtListEntryC1EPKct=0x08f1aaf8 _ZN17CLwtListItemValueC1Eii=0x08f1e628 _ZN17CLwtListItemValueD1Ev=0x08f1e66c __ashldi3=0x08048cec memcpy=0x08049910 sprintf=0x0804bf58 sscanf=0x0804b4d8 */
#pragma interface

#include "CLwtListReply.h"
#include "CLwtListRequest.h"
#include "CLwtLitAccess.h"
#include "CLwtNameTable.h"
#include "CLwtTextQuery.h"
#include "lwtTracing.h"

extern "C" {
int sprintf(char *text, const char *format, ...);
int sscanf(const char *text, const char *format, ...);
}

enum { MaximumAmount = 29, EmptyNumber = 4098 };

struct SLwtSearchResult : public CISLitSearchResult {
    SLwtSearchResult();
};

extern const char numberFormat[] __asm__("s_099215f4");
extern const char categoryFormat[] __asm__("s_099215f8");
extern const char indexFormat[] __asm__("s_09921600");

struct SLwtListRequest {
    CNavDataQueue *m_queue;
    int m_4;
    unsigned short m_job;
    unsigned short m_handle;
    int m_values[2];
    CLwtColumns m_columns;
    unsigned m_sortFlags;
    unsigned m_flags;
    char m_text[120];
    unsigned m_amount;
    int m_isBackward;
};

class CLwtListItemValue {
public:
    CLwtListItemValue(int kind, int number);
    ~CLwtListItemValue();
    unsigned getSize() const __asm__("FUN_08f1e54c");

private:
    int m_values[4];
};

int getResultAmount(const CISLitSearchPool *pool) __asm__("FUN_08f0dd74");
int getItemKind() __asm__("FUN_08f1e68c");
void writeItemValue(const CLwtListItemValue *value, void *entry) __asm__("FUN_0938a14c");
CLwtListReply *getListReply(CLwtJobBase *job, void *request, int size) __asm__("FUN_08f0da54");

static inline int isDifferent(int first, int second)
{
    return first != second;
}

static inline int hasNumbers(unsigned long long flags)
{
    unsigned long long bit = flags >> 7 & 1;
    if ((int)bit)
        return 1;
    return 0;
}

int CLwtListRequest::prepare(const CISLitColumns *columns)
{
    int result = 0;
    CISLitColumns copy = *columns;
    unsigned type = copy.m_type;
    copy.m_columns[type].m_text[0] = 0;
    int isSearching = 1;
    if (type == 7) {
        short i;
        for (i = columns->m_type - 1; i >= 0; i--)
            if (columns->m_columns[i].m_text[0])
                break;
        if (i >= 0) {
            copy.m_type = i;
        } else {
            result = hasNumbers(getLwtLitAccess()->getColumnFlags());
            isSearching = 0;
        }
    } else {
        copy.m_type = type - 1;
    }
    if (isSearching && m_pool->prepare(&copy, 1)) {
        unsigned long long types;
        if (m_pool->openResult(0, &copy, &types, 1, 0)) {
            unsigned long long mask = 0;
            for (unsigned short bit = 7; bit <= 17; bit += 2)
                mask |= 1ULL << bit;
            if (types & mask)
                result = 1;
            else if (types & 0xc00000)
                result = -1;
        }
    }
    return result;
}

int CLwtListRequest::select(const CISLitColumns *columns, const CISLitSearchResult *results, unsigned amount, int isReset, int isBackward)
{
    if (isReset || !columns->m_columns[columns->m_type].m_text[0]) {
        m_first = 0;
        short end = -1;
        m_amount = isBackward ? end : (short)amount;
        if (isBackward)
            m_hasPrevious = amount > 1;
    } else {
        int number;
        if (sscanf(columns->m_columns[columns->m_type].m_text, numberFormat, &number) == 1) {
            for (m_first = amount - 1; m_first >= 0; m_first--) {
                if (results[m_first].m_number == number) {
                    if (isBackward) {
                        m_hasPrevious = m_first != (int)amount - 1;
                        m_amount = -1;
                    } else {
                        m_hasNext = m_first != 0;
                        m_amount = amount;
                    }
                    break;
                }
            }
        } else {
            m_first = -1;
        }
    }
    return m_first >= 0;
}

void CLwtListRequest::readItems(const CISLitSearchResult *results, unsigned amount, short country)
{
    CLwtListItem *item = m_items;
    CLwtNameTable *table = getLwtLitAccess()->getNameTable();
    table->setFormat(categoryFormat);
    table->setSchema(CLwtNameTable::SchemaCategory);
    for (unsigned short i = 0; i < amount; i++, item++) {
        item->m_number = results[i].m_number;
        sprintf(item->m_text, indexFormat, results[i].m_number & ~4096);
        if (table->convert(country, 0, item->m_text)) {
            const char *source = item->m_text;
            char *target = item->m_text;
            while (isDifferent(*source, 0) & isDifferent(*source, '['))
                source++;
            if (*source == '[') {
                source++;
                while (isDifferent(*source, 0) & isDifferent(*source, ']'))
                    *target++ = *source++;
            }
            *target = 0;
        }
    }
}

int CLwtListRequest::addItem(const CLwtListItem *item, CLwtListReply *reply)
{
    int space;
    void *entry = reply->reserveEntry(&space);
    if (entry) {
        CLwtListItemValue value(getItemKind(), item->m_number);
        if ((unsigned)space >= value.getSize()) {
            new (entry) CLwtListEntry(item->m_text, 0);
            writeItemValue(&value, entry);
            reply->commitEntry(value.getSize() + sizeof(CLwtListEntry));
        } else {
            entry = 0;
        }
    }
    return entry != 0;
}

int CLwtListRequest::request(CISLitColumns *const columns, int isReset, int isBackward)
{
    int result = -1;
    if (m_pool) {
        int type = prepare(columns);
        if (type > 0) {
            if (m_pool->prepare(columns, 1)) {
                unsigned last = getResultAmount(m_pool) - 1;
                if (last < MaximumAmount) {
                    SLwtSearchResult results[MaximumAmount + 2];
                    int isMore;
                    int found = m_pool->getResults(0, last, results, &isMore);
                    unsigned short amount = found;
                    readItems(results, amount, columns->m_number);
                    if (select(columns, results, amount, isReset, isBackward))
                        result = (short)found;
                }
            }
        } else if (type < 0) {
            SLwtSearchResult entry;
            result = 1;
            entry.m_number = EmptyNumber;
            readItems(&entry, 1, columns->m_number);
            m_first = 0;
            m_amount = result;
        }
    }
    return result;
}

int CLwtListRequest::handleRequest(CNavDataQueue *queue)
{
    SLwtListRequest *request = (SLwtListRequest *)getRequest(queue);
    CLwtListReply *reply = getListReply(this, request, CLwtListReply::getMaximumSize());
    if (reply) {
        reply->init(request->m_job, request->m_handle);
        m_hasPrevious = 0;
        m_hasNext = 0;
        if (request->m_sortFlags >> 6 & 1) {
            if (prepare(&request->m_columns) < 0) {
                SLwtSearchResult result;
                result.m_number = 1;
                readItems(&result, 1, request->m_columns.m_number);
                addItem(m_items, reply);
            }
        } else if (this->request(&request->m_columns, 0, request->m_isBackward) > 0) {
            short step = request->m_isBackward ? -1 : 1;
            CLwtListItem *item = &m_items[m_first];
            while (m_first != m_amount) {
                if (!addItem(item, reply))
                    break;
                m_first += step;
                item += step;
            }
        }
        reply->setHasNext(m_hasPrevious);
        reply->setHasPrevious(m_hasNext);
        releaseResultMessage(request, reply->getSize());
    }
    return 1;
}
