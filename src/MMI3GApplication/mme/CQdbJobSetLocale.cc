/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringC1EPKc=0x08078040 _ZN7CQdbJobC2EP10CMmeConfigi=0x083eb0dc _ZN16CQdbJobSetLocaleC1EP10CMmeConfigiRK9CHBStringS4_ii=0x083e9b3c _ZN16CQdbJobSetLocaleC1EP10CMmeConfigii=0x083e9bf8 _ZTV16CQdbJobSetLocale=0x094ffb80 _ZN7icu_3_56LocaleC1EPKcS2_S2_S2_=0x0804adbc _ZN7icu_3_56LocaleD1Ev=0x0804ba50 */
#include "CQdbJob.h"

namespace icu_3_5 {
class Locale {
public:
    Locale(const char *language, const char *country, const char *variant, const char *keywords);
    ~Locale();
    signed char isBogus() const { return m_isBogus; }

private:
    char m_0[152];
    signed char m_isBogus;
};
}

struct FILE;
FILE *openFile(const char *name, const char *mode) __asm__("FUN_0804b778");
int closeFile(FILE *file) __asm__("FUN_0804b98c");

extern const CHBTraceInfo traceSetLocale __asm__("d_09cdab00");
extern const char sIds[] __asm__("s_094ffbd4");
extern const char sCancelReindex[] __asm__("s_094ffc04");
extern const char sNoReindex[] __asm__("s_094ffc2c");
extern const char sNewCollationCancel[] __asm__("s_094ffc58");
extern const char sCancelFailed[] __asm__("s_094ffc74");
extern const char sCancelled[] __asm__("s_094ffca8");
extern const char sCollationData[] __asm__("s_094ffce0");
extern const char sBufferOverflow[] __asm__("s_094ffd0c");
extern const char sNewCollation[] __asm__("s_094ffd60");
extern const char sTransactionFailed[] __asm__("s_094ffd7c");
extern const char sCollationFailed[] __asm__("s_094ffdb4");
extern const char sCommitFailed[] __asm__("s_094ffdec");
extern const char sSucceeded[] __asm__("s_094ffe3c");
extern const char sTrue[] __asm__("s_094ffe68");
extern const char sFalse[] __asm__("s_094ffe70");
extern const char sSetLocale[] __asm__("s_094ffe78");
extern const char sNoDataFile[] __asm__("s_094ffea0");
extern const char sRead[] __asm__("s_094ffed4");
extern const char sCannotOpenFile[] __asm__("s_094ffed8");
extern const char sInvalidLocale[] __asm__("s_094fff08");
extern const char sSetLocaleCancelled[] __asm__("s_094fff48");
extern const char sInvalidPath[] __asm__("s_094fff78");
extern const char sCannotConnect[] __asm__("s_094fffa4");

static __inline__ unsigned __attribute__((__unused__))
_smp_cmpxchg(volatile unsigned *__dst, unsigned __cmp, unsigned __src)
{
    unsigned __res;
    __asm__ __volatile__(
        "mov	%2,r0;"
        "mov	%3,r5;"
        "mov	%1,r4;"
        "trapa	#0xff;"
        "mov	r0,%0;"
        : "=&r" (__res)
        : "r" (__dst), "r" (__cmp), "r" (__src)
        : "r0", "r4", "r5", "cc", "memory");
    return __res;
}

CQdbJobSetLocale::CQdbJobSetLocale(CMmeConfig *config, int session, const CHBString &locale,
                                   const CHBString &charset, int collationLevel, int useICU)
    : CQdbJob(config, session), m_id(sLastId), m_abort(0), m_result(4), m_language(locale), m_country(charset),
      m_collationLevel(collationLevel), m_reindex(useICU)
{
    CHBTrace trace(&traceSetLocale);
    addAtomic(&m_id, 1);
    addAtomic(&sLastId, 1);
    trace.info(sIds, m_id, sLastId, sLastIdOnCancel);
}

CQdbJobSetLocale::CQdbJobSetLocale(CMmeConfig *config, int session, int abort)
    : CQdbJob(config, session), m_id(sLastId), m_abort(1), m_result(4), m_collationLevel(3), m_reindex(0)
{
    CHBTrace trace(&traceSetLocale);
    addAtomic(&m_id, 1);
    addAtomic(&sLastId, 1);
    _smp_cmpxchg(&sLastIdOnCancel, sLastIdOnCancel, m_id);
    trace.info(sIds, m_id, sLastId, sLastIdOnCancel);
}

void CQdbJobSetLocale::onCancel()
{
    CHBJob::onCancel();
    _smp_cmpxchg(&sLastIdOnCancel, sLastIdOnCancel, sLastId);
}

void CQdbJobSetLocale::cancelReindex()
{
    CHBTrace trace(&traceSetLocale);
    trace.info(sCancelReindex, m_id);
    if (!sRunning) {
        trace.info(sNoReindex, m_id);
        m_result = 2;
    } else {
        CHBString name;
        name.format(sNewCollationCancel, m_id, m_language.c_str(), m_country.c_str());
        if (sRunning->m_qdb.transaction(0, name.c_str())) {
            trace.error(sCancelFailed, m_id);
            m_result = 8;
        } else {
            trace.info(sCancelled, m_id);
            m_result = 2;
        }
    }
}

inline bool CQdbJobSetLocale::isCancelled() const
{
    return sLastIdOnCancel > m_id;
}

static inline int icuCollationLevel(int level)
{
    switch (level) {
    case 0:
        return 1;
    case 1:
        return 2;
    case 2:
        return 3;
    }
    return 4;
}

void CQdbJobSetLocale::setCollation()
{
    CHBTrace trace(&traceSetLocale);
    CHBString data;
    int level = icuCollationLevel(m_collationLevel);
    if (!data.format(sCollationData, m_language.c_str(), m_country.c_str(), level,
                     m_config->m_icuDataFile.c_str())) {
        trace.error(sBufferOverflow, m_id);
        m_result = 5;
    } else if (m_reindex) {
        m_result = 5;
        CHBString name;
        name.format(sNewCollation, m_id, m_language.c_str(), m_country.c_str());
        int error = m_qdb.transaction(3, name.c_str());
        if (error) {
            trace.error(sTransactionFailed, m_id, m_qdb.errorMessage().c_str());
            m_result = 5;
        } else {
            sRunning = this;
            unsigned id = m_id;
            if (sLastIdOnCancel > id) {
                trace.info(sCancelled, m_id);
                m_result = 2;
            } else {
                error = m_qdb.collation(data.c_str(), data.size() + 1, 1);
                sRunning = 0;
                if (error) {
                    trace.error(sCollationFailed, m_id, m_qdb.errorMessage().c_str());
                    m_result = 5;
                } else if ((error = m_qdb.transaction(1, name.c_str()))) {
                    trace.info(sCommitFailed, m_id, m_qdb.errorMessage().c_str());
                    m_result = 2;
                } else {
                    trace.info(sSucceeded, m_id);
                    m_result = 0;
                }
            }
            sRunning = 0;
        }
    } else if (sLastIdOnCancel > m_id) {
        trace.info(sCancelled, m_id);
        m_result = 2;
    } else if (m_qdb.collation(data.c_str(), data.size() + 1, 0)) {
        trace.error(sCollationFailed, m_id, m_qdb.errorMessage().c_str());
        m_result = 5;
    } else {
        trace.info(sSucceeded, m_id);
        m_result = 0;
    }
}

void CQdbJobSetLocale::setLocale()
{
    CHBTrace trace(&traceSetLocale);
    trace.info(sSetLocale, m_id, m_language.c_str(), m_country.c_str(), m_collationLevel, m_reindex ? sTrue : sFalse);
    m_result = 4;
    if (!m_config->m_icuDataFile.length()) {
        trace.error(sNoDataFile, m_id);
    } else {
        FILE *file = openFile(m_config->m_icuDataFile.c_str(), sRead);
        if (!file) {
            trace.error(sCannotOpenFile, m_id, m_config->m_icuDataFile.c_str());
        } else {
            closeFile(file);
            icu_3_5::Locale locale(m_language.c_str(), m_country.c_str(), 0, 0);
            if (m_language.isEmpty() || m_country.isEmpty() || locale.isBogus()) {
                trace.error(sInvalidLocale, m_id);
                m_result = 3;
            } else if (isCancelled()) {
                trace.info(sSetLocaleCancelled, m_id);
                m_result = 2;
            } else {
                CHBString path;
                path = databasePath(DATABASE_ALL);
                if (path.isEmpty()) {
                    trace.error(sInvalidPath, m_id);
                    m_result = 4;
                } else {
                    m_qdb.setPath(path);
                    if (m_qdb.connect(1)) {
                        trace.error(sCannotConnect, m_id, m_qdb.path().c_str());
                        m_result = 4;
                    } else if (isCancelled()) {
                        trace.info(sSetLocaleCancelled, m_id);
                        m_result = 2;
                    } else {
                        setCollation();
                    }
                }
            }
        }
    }
}

int CQdbJobSetLocale::execute()
{
    CHBTrace trace(&traceSetLocale);
    if (sLastIdOnCancel <= m_id) {
        if (m_abort) {
            cancelReindex();
            return 1;
        }
        setLocale();
    } else {
        trace.info(sSetLocaleCancelled, m_id);
        m_result = 2;
    }
    finish();
    return 1;
}
