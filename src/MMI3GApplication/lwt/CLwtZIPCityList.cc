/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: _ZN17CISLitSearchMatchC1Ev=0x08301d88 _ZN11CLwtColumnsC1Ev=0x08ccdc4c _ZN11CLwtJobBaseC2Ev=0x08f0d8fc _ZTV15CLwtZIPCityList=0x0991ea30 _ZN15CLwtZIPCityListC1Ev=0x08f0dd88 strlen=0x0804cc08 memcpy=0x08049910 memset=0x0804b7cc */
#include "CLwtZIPCityList.h"
#include "lwtTracing.h"

extern "C" {
unsigned strlen(const char *text);
void *memcpy(void *target, const void *source, unsigned size);
void *memset(void *target, int value, unsigned size);
}

unsigned getEntryAmount(const CLwtListReply *reply) __asm__("FUN_08f03372");
int addEntry(CLwtListReply *reply, const char *text, unsigned flags) __asm__("FUN_0938b49c");
int getResultAmount(const CISLitSearchPool *pool) __asm__("FUN_08f0dd74");
CLwtListReply *reserveReply(CLwtJobBase *job, SLwtRequest *request, int size) __asm__("FUN_08f0da54");

extern const char s_goToFailed[] __asm__("s_0991ea5c");
extern const char s_noReply[] __asm__("s_0991ea88");

CLwtZIPCityList::CLwtZIPCityList()
    : m_amount(0), m_index(0), m_hasNext(0), m_hasPrevious(0), m_prefixSize(0), m_maximum(0), m_isBackward(0), m_cityAmount(0)
{
    memset(m_codes, 0, sizeof m_codes);
    m_prefix[0] = 0;
}

int CLwtZIPCityList::buildZIPList(CISLitColumns *columns)
{
    int result = 1;
    m_amount = 0;
    m_index = 0;
    if (m_pool->prepare(columns, 1)) {
        int index = 0;
        if (m_isBackward) {
            index = m_pool->openTexts(columns, m_maximum);
            if (index >= 0) {
                CISLitSearchMatch match;
                if (m_pool->findOne(index + 1, 0, 0, &match, 0, 0)) {
                    if (!m_prefixSize || !compareLitText(match.m_text, m_prefix, m_prefixSize))
                        m_hasNext = result;
                }
                for (; index >= 0; index--) {
                    if (m_pool->findOne(index, 0, 0, &match, 0, 0)) {
                        if (m_prefixSize && compareLitText(match.m_text, m_prefix, m_prefixSize))
                            break;
                        copyLitText(m_codes[m_amount], match.m_text, CodeSize);
                        m_amount++;
                    }
                }
                if (m_amount == m_maximum + 1) {
                    m_hasPrevious = 1;
                    m_amount = m_maximum;
                }
            }
        } else {
            do {
                CISLitSearchMatch match;
                if (m_pool->findOne(index, 0, 0, &match, index ? 0 : &m_hasPrevious, 0)) {
                    if (m_prefixSize && compareLitText(match.m_text, m_prefix, m_prefixSize))
                        break;
                    copyLitText(m_codes[m_amount], match.m_text, CodeSize);
                    m_amount++;
                }
                index++;
            } while (index <= m_maximum);
            if (m_amount == m_maximum + 1) {
                m_hasNext = 1;
                m_amount = m_maximum;
            }
            if (!m_hasPrevious) {
                int count = m_pool->openTexts(columns, 1);
                if (count == 1) {
                    CISLitSearchMatch match;
                    if (m_pool->findOne(0, 0, 0, &match, 0, 0)) {
                        if (!m_prefixSize || !compareLitText(match.m_text, m_prefix, m_prefixSize))
                            m_hasPrevious = count;
                    }
                }
            } else {
                m_hasPrevious = 0;
            }
        }
    } else {
        lwtTrace(lwtTraceInfo, s_goToFailed);
        result = 0;
    }
    return result;
}

int CLwtZIPCityList::addCities(CLwtListReply *reply, const char *city, const char *format, int &isComplete)
{
    int result = 0;
    copyLitText(m_columns.m_columns[ColumnCode].m_text, m_codes[m_index], CISLitColumns::TextSize);
    if (city)
        copyLitText(m_columns.m_columns[ColumnCity].m_text, city, CISLitColumns::TextSize);
    else
        m_columns.m_columns[ColumnCity].m_text[0] = 0;
    m_columns.m_type = 3;
    if (m_pool->prepare(&m_columns, 1)) {
        if (m_isBackward) {
            int index;
            if (city && *city)
                index = m_pool->openTexts(&m_columns, m_maximum);
            else
                index = getResultAmount(m_pool) - 1;
            result = 1;
            while (index >= 0 && m_cityAmount < m_maximum) {
                CISLitSearchMatch match;
                if (m_pool->findOne(index, 0, 0, &match, &isComplete, 0)) {
                    char text[TextSize];
                    navPrint(text, sizeof text, format, m_codes[m_index], match.m_text);
                    addEntry(reply, text, match.m_state ? 2 : 1);
                }
                index--;
            }
            result = 1;
        } else {
            CISLitSearch *search = m_pool->getSearch();
            if (search) {
                int state;
                const char *name = search->getFirstText(&state, 0, 0, 0, 0, 0);
                result = 1;
                while (name && getEntryAmount(reply) < m_maximum && result) {
                    char text[TextSize];
                    navPrint(text, sizeof text, format, m_codes[m_index], name);
                    result = addEntry(reply, text, state ? 2 : 1);
                    name = search->getNextText(&state, 0, 0, 0, 0, 0);
                }
                isComplete = name == 0;
            }
        }
    } else {
        result = addEntry(reply, m_codes[m_index], 1);
    }
    return result;
}

int CLwtZIPCityList::handleRequest(CNavDataQueue *queue)
{
    SLwtZIPCityRequest &request = *(SLwtZIPCityRequest *)getRequest(queue);
    CLwtListReply *reply = reserveReply(this, &request, CLwtListReply::getMaximumSize());
    if (reply) {
        reply->init(request.m_job, request.m_handle);
        if (m_pool) {
            copyLitText(m_prefix, request.m_prefix, sizeof m_prefix);
            m_prefixSize = strlen(m_prefix);
            m_maximum = request.m_maximum > MaximumAmount ? MaximumAmount : request.m_maximum;
            m_isBackward = request.m_isBackward;
            m_hasNext = 0;
            m_hasPrevious = 0;
            memcpy(&m_columns, &request.m_columns, sizeof m_columns);
            m_cityAmount = 0;
            if (buildZIPList(&request.m_columns)) {
                int isComplete = 0;
                int isActive = m_amount != 0;
                m_index = 0;
                while (isActive && m_index < m_amount && getEntryAmount(reply) < m_maximum) {
                    isActive = addCities(reply, m_index ? 0 : request.m_city, request.m_format, isComplete);
                    m_index++;
                }
                if (isActive) {
                    if (m_isBackward) {
                        if (m_index < m_amount || !isComplete)
                            m_hasPrevious = 1;
                    } else {
                        if (m_index < m_amount || !isComplete)
                            m_hasNext = 1;
                    }
                }
                reply->setHasNext(m_hasNext);
                reply->setHasPrevious(m_hasPrevious);
            }
        }
        releaseResultMessage(&request, reply->getSize());
    } else {
        lwtTrace(lwtTraceInfo, s_noReply);
    }
    return 1;
}
