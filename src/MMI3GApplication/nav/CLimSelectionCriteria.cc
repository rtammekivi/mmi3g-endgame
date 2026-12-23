/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: _ZN12CLimFunctionC2EP13SNavDataQueueS1_iiP15CLimPoiSearcher=0x08f03f14 strcpy=0x08048cd0 _ZN21CLimSelectionCriteriaC1EP13SNavDataQueueS1_iiP15CLimPoiSearcher=0x08f00ce4 _ZTV21CLimSelectionCriteria=0x0991cbb8 */
#pragma interface
#include "CLim.h"

extern "C" char *strcpy(char *target, const char *source);

extern const char s_criterion[] __asm__("s_0991cbfc");
extern const char s_init[] __asm__("s_0991cc0c");
extern const char s_poiRequest[] __asm__("s_0991cc40");
extern const char s_noCategories[] __asm__("s_0991cc68");
extern const char s_noCriteria[] __asm__("s_0991cd18");
extern const char s_errorSent[] __asm__("s_0991cd34");

struct SLimCriterion {
    int m_first;
    int m_last;
};

struct SLimCriteria {
    unsigned m_amount;
    SLimCriterion m_entries[96];
};

struct SLimCriteriaResult {
    unsigned m_number;
    int m_type;
    SLimCriteria m_criteria;
};

struct SLimCriteriaMessage {
    SLwtMessage m_header;
    int m_error;
    unsigned long long m_mask;
};

class CLimSelectionCriteria : public CLimFunction {
public:
    CLimSelectionCriteria(SNavDataQueue *results, SNavDataQueue *writer, int index, int reader, CLimPoiSearcher *searcher);
    void add(int kind) __asm__("FUN_08f00d70");
    int sendResult() __asm__("FUN_08f00db0");
    int initResult(unsigned number) __asm__("FUN_08f00e34");
    int handlePoiRequest(const SLimMostRequest *request, SLimJob *job) __asm__("FUN_08f00ec4");
    void sendErrorMessage(unsigned number) __asm__("FUN_08f01208");
    int contains(int kind) const __asm__("FUN_08f0127c");
    void addIndex(int index) __asm__("FUN_08f012b4");
    void addMask(unsigned long long mask) __asm__("FUN_08f01300");
    int handleLwtResult(SLimJob *job) __asm__("FUN_08f01370");

private:
    SLimCriteria *m_criteria;
    unsigned short m_amount;
};

CLimSelectionCriteria::CLimSelectionCriteria(SNavDataQueue *results, SNavDataQueue *writer, int index, int reader, CLimPoiSearcher *searcher)
    : CLimFunction(results, writer, index, reader, searcher), m_criteria(0), m_amount(0)
{
}

void CLimSelectionCriteria::add(int kind)
{
    if (m_criteria && m_amount < 96) {
        m_criteria->m_entries[m_amount].m_first = kind;
        m_criteria->m_entries[m_amount++].m_last = kind;
    }
}

int CLimSelectionCriteria::sendResult()
{
    if (m_criteria) {
        for (unsigned short i = 0; i < m_amount; i++)
            navTrace(&limTrace, 3, s_criterion, m_criteria->m_entries[i].m_first);
        m_criteria->m_amount = m_amount;
        commitResult(m_amount * sizeof(SLimCriterion) + 12);
    }
    return 1;
}

int CLimSelectionCriteria::initResult(unsigned number)
{
    SLimCriteriaResult *result = (SLimCriteriaResult *)reserveResult(sizeof(SLimCriteriaResult));
    if (result) {
        m_criteria = &result->m_criteria;
        m_criteria->m_amount = 0;
        m_amount = 0;
        for (int i = 0; i < 96; i++) {
            m_criteria->m_entries[i].m_last = 0;
            m_criteria->m_entries[i].m_first = 0;
        }
        result->m_number = number;
        result->m_type = 50;
    } else {
        m_criteria = 0;
    }
    navTrace(&limTrace, 3, s_init, number, result ? 'D' : 'F');
    return result != 0;
}

int CLimSelectionCriteria::handlePoiRequest(const SLimMostRequest *request, SLimJob *job)
{
    int result = -1;
    SLimSearch search;
    if (readFilter(job, &search)) {
        navTrace(&limTrace, 1, s_poiRequest);
        if (search.m_isExact) {
            if (initResult(job->m_filter.getNumber())) {
                if (search.m_5252[0])
                    add(4097);
                else if (search.m_5252[1] != 4)
                    add(4096);
                sendResult();
                result = 0;
            }
        } else if (search.m_last || search.m_names[0][0] || !m_searcher->startGetCategories(&search)) {
            navTrace(&limTrace, 1, s_noCategories);
        } else {
            result = 0;
        }
    }
    return result;
}

void CLimSelectionCriteria::sendErrorMessage(unsigned number)
{
    SLimError *error = reserveResult(m_size);
    if (error) {
        error->m_number = number;
        error->m_state = -1;
        error->m_type = 50;
        error->m_result = -1;
        strcpy(error->m_text, s_noCriteria);
        commitResult(m_size);
        navTrace(&limTrace, 3, s_errorSent, number);
    }
}

int CLimSelectionCriteria::contains(int kind) const
{
    unsigned short i;
    for (i = 0; m_amount > i && m_criteria->m_entries[i].m_first != kind; i++)
        ;
    return i < m_amount;
}

void CLimSelectionCriteria::addIndex(int index)
{
    int kind = getKind(index);
    if (kind && !contains(kind))
        add(kind);
}

void CLimSelectionCriteria::addMask(unsigned long long mask)
{
    unsigned short i = 0;
    while ((i < 34 && mask) != 0) {
        if ((int)(mask & 1))
            addIndex(i);
        i++;
        mask >>= 1;
    }
}

int CLimSelectionCriteria::handleLwtResult(SLimJob *job)
{
    if (job->m_filter.getState() == 1) {
        if (initResult(job->m_filter.getNumber())) {
            if (!(((const SLimCriteriaMessage *)job->m_message)->m_mask >> 34 & 1))
                add(4096);
            sendResult();
        }
    } else if (job->m_values[0]) {
        if (initResult(job->m_filter.getNumber()))
            sendResult();
    } else if (initResult(job->m_filter.getNumber())) {
        unsigned long long mask = ((const SLimCriteriaMessage *)job->m_message)->m_mask;
        if (mask) {
            if (job->m_kind == 4) {
                unsigned long long hasText = mask >> 5 & 1;
                if ((int)hasText)
                    add(127);
            } else {
                addMask(mask);
            }
        }
        sendResult();
    }
    return 1;
}
