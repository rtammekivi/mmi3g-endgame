/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: _ZN13CLwtLitAccessC1Ev=0x08f0950e _ZN16CISLitSearchPoolC1EP14CISLitDatabase=0x08ccb574 _ZN22CISLitDatabaseIteratorC1EP14CISLitDatabase=0x08ccea40 _ZN22CISLitDatabaseIteratorD1Ev=0x0822c41c _ZN19CLwtTextQueryBufferD1Ev=0x0822c41c _ZN13CLwtTextQueryC1EPKciPv=0x08cce034 _ZN14CISLitLocationC1Eit=0x08c9e3b0 _ZN17CISLitSearchMatchC1Ev=0x08301d88 _Znwj=0x0807e738 _ZdlPv=0x0807e414 */
#include "CISGdbLitMainDirectory.h"
#include "CLwtLitAccess.h"
#include "CLwtTextQuery.h"
#include "lwtTracing.h"

class CNdlDatabase;

CISLitDecodeTree *getLitTree(int encoding, int type, int size) __asm__("FUN_08cd1604");
CNdlDatabase *getNdlDatabase() __asm__("FUN_08210c08");
CISGdbLitMainDirectory *getLitDirectory(CNdlDatabase *database) __asm__("FUN_0822c4f4");

extern const char s_goToFailed[] __asm__("s_0991e100");
extern const char s_finishStepFailed[] __asm__("s_0991e11c");
extern const char s_goToPoiGeoIndexFailed[] __asm__("s_0991e140");
extern const char s_opened[] __asm__("s_0991e1ac");
extern const char s_noLanguage[] __asm__("s_0991e1d4");
extern const char s_noNamePool[] __asm__("s_0991e1d8");
extern const char s_noTextQuery[] __asm__("s_0991e210");
extern const char s_noIterator[] __asm__("s_0991e244");
extern const char s_noPool[] __asm__("s_0991e278");
extern const char s_noDirectory[] __asm__("s_0991e2a8");


static inline void deletePool(CISLitSearchPool *pool)
{
    if (pool) {
        pool->clear();
        operator delete(pool);
    }
}

static inline const char *getColumnText(const CISLitColumns *columns, unsigned column)
{
    return (const char *)(column * sizeof(CISLitColumnText) + (int)columns->m_columns);
}

CLwtLitAccess::CLwtLitAccess()
    : m_directory(0), m_pool(0), m_namePool(0), m_iterator(0), m_textQuery(0), m_tree(0), m_columnFlags(0), m_lowestValue(0),
      m_activity(0), m_separator(0)
{
}

void CLwtLitAccess::close()
{
    deletePool(m_pool);
    deletePool(m_namePool);
    delete (CLwtTextQueryBuffer *)m_iterator;
    delete m_textQuery;
    if (m_directory)
        m_directory->release();
    m_directory = 0;
    m_pool = 0;
    m_namePool = 0;
    m_iterator = 0;
    m_textQuery = 0;
    m_tree = 0;
    m_activity = 0;
}

int CLwtLitAccess::goTo(CISLitColumns *columns, int mode)
{
    m_activity |= Searching;
    int result = m_pool->prepare(columns, mode);
    m_activity &= ~Searching;
    if (result) {
        if ((columns->m_type != 27 && columns->m_type != 33) != 0) {
            CISLitSearchMatch match;
            m_activity |= ReadingResult;
            if (!m_pool->findOne(0, 0, 0, &match, 0, 0) || compareLitText(getColumnText(columns, columns->m_type), match.m_text))
                result = 0;
            m_activity &= ~ReadingResult;
        }
    } else {
        lwtTrace(lwtTraceInfo, s_goToFailed);
    }
    return result;
}

int CLwtLitAccess::openResult(int index, CISLitColumns *columns, unsigned long long *types, int isChildOpen, int isComplete)
{
    m_activity |= Opening;
    int result = m_pool->openResult(index, columns, types, isChildOpen, isComplete);
    m_activity &= ~Opening;
    if (!result)
        lwtTrace(lwtTraceInfo, s_finishStepFailed);
    return result;
}

int CLwtLitAccess::goToPoiGeoIndex(const CISLitColumns *columns, int x, int y, CISLitPoiHandler *handler)
{
    m_activity |= Locating;
    int result = m_pool->searchName(columns, x, y, handler);
    m_activity &= ~Locating;
    if (!result)
        lwtTrace(lwtTraceInfo, s_goToPoiGeoIndexFailed);
    return result;
}

void CLwtLitAccess::open()
{
    m_directory = getLitDirectory(getNdlDatabase());
    if (m_directory) {
        m_directory->addReference();
        lwtTrace(lwtTraceInfo, s_opened);
        m_pool = new CISLitSearchPool((CISLitDatabase *)(CISGdbLitBlockUser *)m_directory);
        if (m_pool) {
            m_columnFlags = m_pool->getCategoryFlags(0);
            m_lowestValue = m_pool->getLowestValue(0);
            m_tree = getLitTree(isUtf8() ? 1 : 0, 1, 1);
            CISLitDatabaseIterator *iterator = new CISLitDatabaseIterator((CISLitDatabase *)(CISGdbLitBlockUser *)m_directory);
            m_iterator = iterator;
            if (iterator) {
                CISLitLocation location(0, 0);
                iterator->position(&location, 0, 0);
                m_textQuery = new CLwtTextQuery(s_noLanguage, 5000, (CISLitDatabase *)(CISGdbLitBlockUser *)m_directory);
                if (m_textQuery) {
                    m_namePool = new CISLitSearchPool((CISLitDatabase *)(CISGdbLitBlockUser *)m_directory);
                    if (!m_namePool)
                        lwtTrace(lwtTraceInfo, s_noNamePool);
                } else {
                    lwtTrace(lwtTraceInfo, s_noTextQuery);
                }
                m_separator = m_iterator->m_separator;
            } else {
                lwtTrace(lwtTraceInfo, s_noIterator);
            }
        } else {
            lwtTrace(lwtTraceInfo, s_noPool);
        }
    } else {
        lwtTrace(lwtTraceInfo, s_noDirectory);
    }
}

int CLwtLitAccess::isOpen(int isNameOptional) const
{
    return m_directory && m_pool && m_iterator && m_textQuery && (isNameOptional || m_namePool);
}

int CLwtLitAccess::getResult(int index, int isExact, const char *text, CISLitSearchMatch *const match, int *isMore, void *context)
{
    m_activity |= ReadingResult;
    int result = m_pool->findOne(index, isExact, text, match, isMore, context);
    m_activity &= ~ReadingResult;
    return result;
}
