/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN12CLwtNameListC1Ev=0x08f1f4cc _ZTV12CLwtNameList=0x09921604 _ZN16SLwtNameLocationC1Ev=0x0822c3c6 _ZN14SLwtNameResultC1Ev=0x08301d88 _ZN11CLwtColumnsC1Ev=0x08ccdc4c memcpy=0x08049910 strlen=0x0804cc08 */
#include "CISLitDecodeTree.h"
#include "CLwtLitAccess.h"
#include "CLwtNameList.h"

extern "C" {
unsigned strlen(const char *text);
void *memcpy(void *target, const void *source, unsigned size);
}

int compareLitCharacters(const CISLitDecodeTree *tree, const char *first, const char *second, short *position, int length) __asm__("FUN_08cdcc68");

CLwtNameList::CLwtNameList()
    : m_tree(0)
    , m_4444(0)
    , m_amount(0)
    , m_isBackward(0)
    , m_name(0)
    , m_query(0)
{
    reset();
}

int CLwtNameList::isMatching(const char *text, const char *name, unsigned short length)
{
    short position = 0;
    if (m_tree)
        return compareLitCharacters(m_tree, name, text, &position, length) != 0;
    return compareLitText(name, text, length) == 0;
}

unsigned CLwtNameList::searchForward(unsigned amount, int isStored, int *isFinished, int isIncluded)
{
    unsigned count = 0;
    int index = 1;
    if (isIncluded)
        index = 0;
    while (count < amount && index < m_total) {
        int found = getLwtLitAccess()->find(index, index + NextAmount - 1, 0, 0, m_nextResults, isFinished, isStored ? m_query : 0, 0);
        if (found <= 0)
            break;
        short next = 0;
        while ((index < m_total) & (count < amount)) {
            if (isMatching(m_nextResults[next].m_name, m_name, m_length)) {
                if (isStored)
                    memcpy(&m_results[count], &m_nextResults[next], sizeof m_results[count]);
                count++;
            }
            next++;
            index++;
            if (next >= found)
                break;
        }
        isFinished = 0;
    }
    return count;
}

static inline int isSameIndex(const short *first, const short *second)
{
    int index = *first;
    return *second == index;
}

static inline int isSameLocation(const SLwtNameLocation &first, const SLwtNameLocation &second)
{
    if (first.m_block == second.m_block)
        return isSameIndex(&first.m_index, &second.m_index);
    return 0;
}

static inline int either(int a, int b) { return a | b; }

unsigned CLwtNameList::searchBackward(unsigned amount, int isStored, int isIncluded)
{
    unsigned count = 0;
    int checked = 0;
    int isMore;
    while (count < amount && checked < m_total) {
        int found = getLwtLitAccess()->getPool()->openTexts(&m_columns, isIncluded ? NextAmount - 1 : NextAmount);
        if (found < 0)
            break;
        found = getLwtLitAccess()->find(0, isIncluded ? found : found + -1, 0, 0, m_nextResults, &isMore, isStored ? m_query : 0, 0);
        if (found <= 0)
            break;
        int keepGoing = 1;
        for (short next = found - 1; (next >= 0) & (count < amount); next--) {
            if (isMatching(m_nextResults[next].m_name, m_name, m_length)) {
                if (isStored)
                    memcpy(&m_results[count], &m_nextResults[next], sizeof m_results[count]);
                count++;
            }
            checked++;
            if (isSameLocation(m_location, m_nextResults[next].m_location) || checked >= m_total) {
                keepGoing = 0;
                break;
            }
        }
        if (either(isMore == 1, !keepGoing))
            break;
        isIncluded = 0;
    }
    return count;
}

int CLwtNameList::getNext(SLwtNameResult *result)
{
    int isFound = 0;
    if (m_isReverse) {
        if (m_position) {
            m_position--;
            memcpy(result, &m_results[m_position], sizeof *result);
            isFound = 1;
        }
    } else if (m_position < m_amount) {
        memcpy(result, &m_results[m_position], sizeof *result);
        isFound = 1;
        m_position++;
    }
    return isFound;
}

int CLwtNameList::openName(const CISLitColumns *columns)
{
    memcpy(&m_columns, columns, sizeof m_columns);
    m_total = -1;
    char *text = m_columns.m_columns[m_columns.m_type].m_text;
    if (!*text) {
        copyLitText(text, m_name, CISLitColumns::TextSize);
        m_isExact = 1;
    } else {
        m_isExact = compareLitText(text, m_name) == 0;
        if (!m_isExact)
            copyLitText(m_columns.m_columns[m_columns.m_type].m_text, m_name, CISLitColumns::TextSize);
    }
    CISLitSearchPool *pool = getLwtLitAccess()->getPool();
    if (pool->prepare(&m_columns, 1)) {
        m_tree = pool->getTree();
        SLwtNameResult result;
        m_total = pool->getResultAmount();
        if (m_total > 0 && pool->findOne(0, 0, 0, (CISLitSearchMatch *)&result, 0, 0)) {
            memcpy(&m_location, &result.m_location, 6);
            if (!m_isExact && columns->m_columns[m_columns.m_type].m_text[0]) {
                copyLitText(m_columns.m_columns[m_columns.m_type].m_text, columns->m_columns[m_columns.m_type].m_text, CISLitColumns::TextSize);
                if (!pool->prepare(&m_columns, 1))
                    m_total = -1;
            }
        }
    }
    return m_total >= 0;
}

static inline unsigned smaller(unsigned a, unsigned b) { return a < b ? a : b; }

void CLwtNameList::search(CISLitColumns *columns, unsigned amount, int isBackward, void *query, const char *name)
{
    reset();
    m_isBackward = isBackward;
    m_query = query;
    if (!name || !*name) {
        searchAll(columns, amount);
        return;
    }
    m_name = name;
    if (!amount)
        return;
    if (!openName(columns))
        return;
    if (amount > PageSize)
        amount = PageSize;
    m_length = strlen(name);
    if (m_isBackward) {
        unsigned count = m_isExact ? 0 : searchBackward(amount + 1, 1, 1);
        m_hasPrevious = count == amount + 1;
        m_amount = smaller(count, amount);
        if (getLwtLitAccess()->search(columns, 1))
            m_hasNext = searchForward(1, 0, 0, 0) == 1;
    } else {
        int isFinished = 0;
        unsigned count = searchForward(amount + 1, 1, &isFinished, 1);
        m_hasNext = count == amount + 1;
        m_amount = smaller(count, amount);
        if (!isFinished && !m_isExact)
            m_hasPrevious = searchBackward(1, 0, 0) == 1;
    }
}
