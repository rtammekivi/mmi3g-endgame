/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN15CLwtFilterRangeC1Ev=0x08f2cffc _ZN15CLwtFilterRangeC1Ett=0x08f2d012 _ZN26CLwtPoiSearchFilterManagerC1Ev=0x08f2d060 _ZN26CLwtPoiSearchFilterManagerD1Ev=0x08f2d0cc _ZN17CLwtPoiAttributesC1Ev=0x08f2d038 _ZN17CLwtPoiNameFilterC1EPKc=0x08f2d754 _ZN17CLwtPoiNameFilterD1Ev=0x08f2d78c _ZN24CLwtMultiCriterionFilterC1Ev=0x08f2d444 _ZN24CLwtMultiCriterionFilterD1Ev=0x08f2d474 strlen=0x0804cc08 */
#include "CISLitDatabaseIterator.h"
#include "CLwtPoiSearchFilter.h"
#include "lwtTracing.h"

extern "C" unsigned strlen(const char *text);

extern const char tooManyCriteria[] __asm__("s_09923358");
extern const char tooManyValues[] __asm__("s_09923404");
static inline int isEqual(int first, int second)
{
    return first == second;
}

static inline int isBelow(unsigned first, unsigned second)
{
    return first < second;
}

static inline int isUpTo(unsigned first, unsigned second)
{
    return first <= second;
}

static inline int isAtMost(int first, int second)
{
    return first <= second;
}

extern const CLwtPoiAttribute *poiAttributes __asm__("d_09a5c2a4");

CLwtPoiSearchFilterManager::CLwtPoiSearchFilterManager() : m_filterAmount(0), m_criterionAmount(0), m_requestAmount(0)
{
}

CLwtPoiSearchFilterManager::~CLwtPoiSearchFilterManager()
{
}

int CLwtPoiSearchFilterManager::compare(const SLwtPoiRequest &request)
{
    int change = m_nameFilter.compare(request, CLwtFilterRange());
    unsigned short amount = request.m_filterAmount;
    if (isEqual(m_requestAmount, amount) & isAtMost(change, CLwtPoiFilter::Refined)) {
        int last = -1;
        unsigned short index = 0;
        const SLwtPoiFilter *criterion = request.m_filters;
        for (unsigned short i = 0; isBelow(i, amount) & isAtMost(change, CLwtPoiFilter::Refined); i++, criterion++) {
            if (criterion->getCriterion() != last) {
                last = criterion->getCriterion();
                int criterionChange = m_criteria[index].compare(request, CLwtFilterRange(i, amount));
                if (criterionChange > change)
                    change = criterionChange;
                index++;
            }
        }
    } else {
        change = CLwtPoiFilter::Different;
    }
    return change;
}

int CLwtPoiSearchFilterManager::buildFilters(const SLwtPoiRequest &request)
{
    m_filterAmount = 0;
    if (m_nameFilter.set(request, CLwtFilterRange())) {
        m_filters[m_filterAmount] = &m_nameFilter;
        m_filterAmount++;
    }
    m_criterionAmount = 0;
    unsigned short amount = request.m_filterAmount;
    if (amount) {
        const SLwtPoiFilter *criterion = request.m_filters;
        int last = -1;
        CLwtMultiCriterionFilter *filter = m_criteria;
        for (m_requestAmount = 0; m_requestAmount < amount; m_requestAmount++) {
            if (criterion->getCriterion() != last) {
                if (m_criterionAmount < CriterionAmount) {
                    last = (criterion++)->getCriterion();
                    filter->set(request, CLwtFilterRange(m_requestAmount, amount));
                    m_filters[m_filterAmount] = filter;
                    m_filterAmount++;
                    filter++;
                    m_criterionAmount++;
                } else {
                    lwtTrace(lwtTraceInfo, tooManyCriteria, last);
                }
            }
        }
    }
    return m_filterAmount;
}

int CLwtPoiSearchFilterManager::isMatching(const CLwtPoiResultEntry &entry, int isRefining)
{
    int isMatching = 1;
    for (unsigned short i = 0; getAmount() > i && isMatching; i++) {
        if (!isRefining || m_filters[i]->getChange())
            isMatching = m_filters[i]->isMatching(entry);
    }
    return isMatching;
}

int CLwtMultiCriterionFilter::isMatching(const CLwtPoiResultEntry &entry)
{
    int isMatching = 0;
    if (m_criterion == CriterionType) {
        int number = entry.m_number;
        for (unsigned short i = 0; i < getAmount(); i++) {
            if (m_values[i] == number) {
                isMatching = 1;
                break;
            }
        }
    } else {
        CISLitDatabaseIterator *iterator = const_cast<CISLitDatabaseIterator *>(entry.m_source);
        if (iterator && iterator->position(&entry.m_location, 0, 0) && iterator->getAttributeAmount() > 0) {
            unsigned short amount = iterator->getAttributeAmount();
            for (unsigned short i = 0; i < amount; i++) {
                if (poiAttributes[i].m_criterion == m_criterion) {
                    for (unsigned short j = 0; j < getAmount(); j++) {
                        if (m_values[j] == poiAttributes[i].m_value) {
                            isMatching = 1;
                            break;
                        }
                    }
                }
            }
        }
    }
    return isMatching;
}

int CLwtMultiCriterionFilter::compare(const SLwtPoiRequest &request, const CLwtFilterRange &range)
{
    const SLwtPoiFilter *criteria = request.m_filters;
    if (criteria[range.m_first].getCriterion() == m_criterion) {
        m_change = Unchanged;
        unsigned short j = 0;
        for (unsigned short i = range.m_first; isBelow(i, range.m_last) & isUpTo(j, ValueAmount - 1) && criteria[i].getCriterion() == m_criterion; i++, j++) {
            if (m_values[j] != criteria[i].getValue()) {
                m_change = Different;
                break;
            }
        }
    } else {
        m_change = Different;
    }
    return m_change;
}

int CLwtMultiCriterionFilter::set(const SLwtPoiRequest &request, const CLwtFilterRange &range)
{
    const SLwtPoiFilter *criteria = request.m_filters;
    m_criterion = criteria[range.m_first].getCriterion();
    m_amount = 0;
    for (unsigned short i = range.m_first; i < range.m_last && criteria[i].getCriterion() == m_criterion; i++) {
        if (m_amount < ValueAmount)
            {
            m_values[m_amount] = criteria[i].getValue();
            m_amount++;
        } else {
            lwtTrace(lwtTraceInfo, tooManyValues, criteria[i].getValue(), m_criterion);
        }
    }
    return 1;
}

int CLwtPoiNameFilter::compare(const SLwtPoiRequest &request, const CLwtFilterRange &range)
{
    m_change = Unchanged;
    if (compareLitText(m_name, request.m_street)) {
        unsigned length = strlen(m_name);
        unsigned newLength = strlen(request.m_street);
        if (!compareLitText(m_name, request.m_street, length <= newLength ? length : newLength))
            m_change = length <= newLength ? Refined : Widened;
        else
            m_change = Different;
    }
    return m_change;
}

int CLwtPoiNameFilter::set(const SLwtPoiRequest &request, const CLwtFilterRange &range)
{
    const char *name = request.m_street;
    if (name && *name) {
        copyLitText(m_name, name, sizeof m_name);
    } else {
        name = 0;
        m_name[0] = 0;
    }
    return name != 0;
}
