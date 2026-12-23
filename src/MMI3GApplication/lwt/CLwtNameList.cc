/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN12CLwtNameListC1Ev=0x08f1f4cc _ZTV12CLwtNameList=0x09921604 _ZN16SLwtNameLocationC1Ev=0x0822c3c6 _ZN14SLwtNameResultC1Ev=0x08301d88 _ZN11CLwtColumnsC1Ev=0x08ccdc4c memcpy=0x08049910 strlen=0x0804cc08 */
#include "CISLitDecodeTree.h"
#include "CLwtLitAccess.h"
#include "CLwtNameList.h"

extern "C" {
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

