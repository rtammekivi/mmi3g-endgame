/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: _ZN10CLwtSenderC1Et=0x08efc730 _ZN24CLimMultiCriterionParserC1Ev=0x08efced4 _ZN18CLimCriterionEntryC1Ev=0x08efcea8 memset=0x0804b7cc memcpy=0x08049910 qsort=0x08049718 */
#include "CLim.h"

extern "C" {
void *memset(void *target, int value, unsigned size);
void *memcpy(void *target, const void *source, unsigned size);
void qsort(void *entries, unsigned amount, unsigned size, int (*compare)(const void *, const void *));
}

struct CLimCriterionEntry {
    CLimCriterionEntry();

    int m_0[3];
};

class CLimMultiCriterionParser {
public:
    CLimMultiCriterionParser();
    int readListId(const char *text, int separator) const __asm__("FUN_08efcfa0");
    int add(int id, int type) __asm__("FUN_08efcf64");
    int parse(CLimFilter *filter) __asm__("FUN_08efd000");

    enum { MaximumAmount = 64 };

    CLimCriterionEntry m_entries[MaximumAmount];
    int m_amount;
};

extern const char s_parsed[] __asm__("s_0991bfdc");
extern const char isPassive __asm__("d_09874971");
extern const char s_noDetails[] __asm__("s_0991be30");
extern const char s_noMessage[] __asm__("s_0991be68");
extern const char s_started[] __asm__("s_0991bea0");
extern const char s_noEvent[] __asm__("s_0991bee0");
extern const char s_noStart[] __asm__("s_0991bf20");
extern const char s_startedFor[] __asm__("s_0991bf54");
extern const char s_panic[] __asm__("s_0991bf94");

int toCategory(int kind, int value) __asm__("FUN_08efd464");
const SLimJob *getJob(const SLimSearch *search) __asm__("FUN_08efc71c");
const CLimMultiCriterionParser *getParser() __asm__("FUN_08efcf20");
int compareCriteria(const void *first, const void *second) __asm__("FUN_0938b54c");

CLwtSender::CLwtSender(unsigned short size)
    : m_reader(0), m_results(0), m_writer(0), m_timeout(20000), m_isPassive(isPassive != 0), m_version(0), m_smallSize(1980), m_largeSize(6048)
{
}

int CLimPoiSearcher::getPoiDetails(const SLimSearch *search)
{
    int isDirect = search->m_kind == 4 || search->m_kind == 5;
    SLimPoiRequest *request = isDirect ? createNear(search) : create(search);
    if (request) {
        if (!search->m_isNear)
            request->m_kind = isDirect ? 6 : 4;
        else
            request->m_kind = 8;
        int flags = request->m_flags;
        if (search->m_isExact)
            flags |= 8;
        request->m_flags = flags;
        if (!send(m_size))
            navTrace(&limTrace, 0, s_noDetails);
    } else {
        navTrace(&limTrace, 0, s_noMessage);
    }
    return 1;
}

int CLimPoiSearcher::startPoiGeoIndexSearch(const SLimSearch *search)
{
    SLimPoiRequest *request = createNear(search);
    if (request) {
        if (!search->m_isNear)
            request->m_kind = search->m_kind == 4 ? 5 : 7;
        else
            request->m_kind = 8;
        if (send(m_nearSize)) {
            navTrace(&limTrace, 1, s_started, search->m_x, search->m_y);
        } else {
            navTrace(&limTrace, 0, s_noEvent);
            return 0;
        }
    }
    return 1;
}

int CLimPoiSearcher::startSearch(const SLimSearch *search)
{
    SLimPoiRequest *request = create(search);
    if (request) {
        request->m_kind = search->m_kind == 2 ? 2 : 3;
        if (!send(m_size)) {
            navTrace(&limTrace, 0, s_noStart);
            return 0;
        } else {
            navTrace(&limTrace, 1, s_startedFor, search->m_first, search->m_last, search->m_x, search->m_y);
        }
    } else {
        navTrace(&limTrace, 0, s_noStart);
        return 0;
    }
    return 1;
}

int CLimPoiSearcher::startGetTypeList(const SLimSearch *search)
{
    SLimPoiRequest *request = create(search);
    if (request) {
        request->m_kind = 0;
        int flags = request->m_flags;
        if (search->m_kind == 2 && !search->m_last && search->m_area)
            flags |= 2;
        request->m_flags = flags;
        if (!send(m_size)) {
            navTrace(&limTrace, 1, s_panic);
            return 0;
        }
    }
    return 1;
}

int CLimPoiSearcher::startPhoneSearch(const SLimSearch *search)
{
    int result = 0;
    SLimPoiRequest *request = create(search);
    if (request) {
        request->m_flags |= 32;
        int flags = request->m_flags;
        if (search->m_kind == 3)
            flags |= 16;
        request->m_flags = flags;
        request->m_kind = 1;
        request->m_area = search->m_first;
        result = send(m_size);
    }
    return result;
}

CLimMultiCriterionParser::CLimMultiCriterionParser()
    : m_amount(0)
{
}

SLimPoiRequest *CLimPoiSearcher::createNear(const SLimSearch *search)
{
    SLimPoiRequest *request = (SLimPoiRequest *)navQueue_reserve(m_writer, m_nearSize);
    if (request) {
        memset(request, 0, m_nearSize);
        request->m_queue = m_results;
        request->m_4 = m_12;
        request->m_12 = 2;
        request->m_job = getJob(search)->m_id;
        request->m_type = search->m_20;
        request->m_52 = search->m_384[3];
        request->m_x = search->m_x;
        request->m_y = search->m_y;
        request->m_1960 = 0;
        request->m_area = 0;
        request->m_limit = search->m_nearLimit;
        request->m_skipRoute = search->m_nearSkipRoute;
        request->m_nearArea = search->m_nearArea;
        request->m_names[0][0] = 0;
        request->m_language = search->m_8;
        request->m_1436[1] = search->m_384[1];
        request->m_1436[2] = search->m_384[2];
        request->m_1436[0] = search->m_384[0];
        request->m_1188 = search->m_16;
        request->m_isNear = search->m_isNear;
        copyLitText(request->m_1196[0], search->m_916[0], sizeof(request->m_1196[0]));
        copyLitText(request->m_1196[1], search->m_916[1], sizeof(request->m_1196[1]));
        const CLimMultiCriterionParser *parser = getParser();
        if (parser->m_amount > 0) {
            memcpy(request->m_criteria, parser->m_entries, parser->m_amount * sizeof(SLimCriterionEntry));
            request->m_criterionAmount = parser->m_amount;
        } else {
            request->m_criterionAmount = 0;
        }
        memcpy(request->m_columns, search->m_columns, sizeof(request->m_columns));
        copyLitText(request->m_names[0], search->m_names[0], sizeof(request->m_names[0]));
        copyLitText(request->m_names[1], search->m_names[1], sizeof(request->m_names[1]));
        copyLitText(request->m_names[2], search->m_names[2], sizeof(request->m_names[2]));
        copyLitText(request->m_text[0], search->m_text[0], sizeof(request->m_text[0]));
        copyLitText(request->m_text[1], search->m_text[1], sizeof(request->m_text[1]));
    }
    return request;
}

SLimPoiRequest *CLimPoiSearcher::create(const SLimSearch *search)
{
    SLimPoiRequest *request = (SLimPoiRequest *)navQueue_reserve(m_writer, m_size);
    if (request) {
        memset(request, 0, m_size);
        request->m_queue = m_results;
        request->m_4 = m_12;
        request->m_12 = 1;
        request->m_job = getJob(search)->m_id;
        request->m_type = search->m_20;
        request->m_52 = search->m_384[3];
        request->m_x = search->m_x;
        request->m_y = search->m_y;
        if (!search->m_1184)
            request->m_nearArea = search->m_area ? search->m_area : m_area;
        request->m_limit = search->m_limit;
        request->m_skipRoute = search->m_skipRoute;
        int isPassiveSearch;
        if (m_isPassive)
            isPassiveSearch = 1;
        else
            isPassiveSearch = 0;
        request->m_flags = isPassiveSearch;
        request->m_40 = search->m_1156;
        request->m_1436[1] = search->m_384[1];
        request->m_1436[2] = search->m_384[2];
        request->m_1436[0] = search->m_384[0];
        const CLimMultiCriterionParser *parser = getParser();
        if (parser->m_amount > 0) {
            memcpy(request->m_criteria, parser->m_entries, parser->m_amount * sizeof(SLimCriterionEntry));
            request->m_criterionAmount = parser->m_amount;
        } else {
            request->m_criterionAmount = 0;
        }
        request->m_1188 = search->m_16;
        copyLitText(request->m_names[0], search->m_names[0], sizeof(request->m_names[0]));
        copyLitText(request->m_names[1], search->m_names[1], sizeof(request->m_names[1]));
        copyLitText(request->m_names[2], search->m_names[2], sizeof(request->m_names[2]));
        copyLitText(request->m_text[0], search->m_text[0], sizeof(request->m_text[0]));
        copyLitText(request->m_text[1], search->m_text[1], sizeof(request->m_text[1]));
        if (search->m_isExact) {
            request->m_1960 = search->m_type;
            if (search->m_5252[1] == 1) {
                int *flags = &request->m_flags;
                *flags |= 4;
                request->m_area = 0;
            } else if (search->m_5252[1] == 3 || search->m_5252[1] == 4) {
                request->m_area = search->m_first;
            } else {
                request->m_area = 0;
            }
            switch (search->m_5252[1]) {
            default:
                request->m_state = 0;
                break;
            case 1:
                request->m_state = 1;
                break;
            case 2:
                request->m_state = 2;
                break;
            case 3:
                request->m_state = 3;
                break;
            case 4:
                request->m_state = 4;
                break;
            }
        } else {
            request->m_1960 = 0;
            request->m_area = search->m_first ? search->m_first - 1281 : 0;
        }
        if (search->m_last)
            request->m_last = search->m_isExact ? search->m_last : toCategory(search->m_first, search->m_last);
        else
            request->m_last = 0;
        request->m_filterValue = search->m_filterValue;
        request->m_language = search->m_8;
    }
    return request;
}

int CLimMultiCriterionParser::parse(CLimFilter *filter)
{
    int isValid = 0;
    m_amount = 0;
    int kind = 0;
    char text[128];
    if (filter->next(&kind, text, sizeof(text)) && kind == 4097 && readListId(text, '\t') == 1) {
        int id = 0;
        int isKnown = 0;
        int hasId = 0;
        isValid = 1;
        while (isValid && filter->next(&kind, text, sizeof(text)) && (kind == 4096 || kind == 4097)) {
            isValid = 0;
            if (kind == 4096) {
                if (!hasId) {
                    id = readListId(text, '\t');
                    if (((id >= 600 && id < 800) || id == 13) != 0) {
                        hasId = 1;
                        isKnown = 1;
                        isValid = 1;
                    }
                }
            } else if (kind == 4097) {
                if (hasId == 1) {
                    if (isKnown) {
                        int type = readListId(text, '\t');
                        if (type != -1) {
                            add(id, type);
                            isValid = 1;
                        }
                    }
                }
                hasId = 0;
            }
        }
    }
    if (isValid) {
        if (m_amount > 1)
            qsort(m_entries, m_amount, sizeof(m_entries[0]), compareCriteria);
    } else {
        m_amount = -1;
    }
    navTrace(&limTrace, 1, s_parsed, m_amount);
    return m_amount;
}
