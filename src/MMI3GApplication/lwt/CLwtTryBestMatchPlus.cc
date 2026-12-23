/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fcheck-new -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN20CLwtTryBestMatchPlusC1Ev=0x08f10130 _ZN20CLwtTryBestMatchPlusD1Ev=0x08f101d0 _ZN20CLwtTryBestMatchPlusD0Ev=0x08f10260 _ZTV20CLwtTryBestMatchPlus=0x0991eccc _ZN11CLwtJobBaseC2Ev=0x08f0d8fc _ZN11CLwtJobBaseD2Ev=0x08f0d940 _ZN25CLwtBestMatchInstancePoolC1Ev=0x08f13fec _ZN25CLwtBestMatchInstancePoolD1Ev=0x08f100e8 _ZN14SLwtNameResultC1Ev=0x08301d88 _ZN17CAbbreviationListC1EPv=0x09384128 _ZN17CAbbreviationListD1Ev=0x09384228 _ZN14CInputExpanderC1Ev=0x093850a8 _ZN14CInputExpanderD1Ev=0x093850e4 _Znwj=0x0807e738 _ZdlPv=0x0807e414 */
#include "CLwtTryBestMatchPlus.h"

struct SLwtMatchConfiguration {
    int m_values[6];
    void *m_abbreviations;
};

extern const SLwtMatchConfiguration matchConfiguration __asm__("d_09874a68");

CLwtTryBestMatchPlus::CLwtTryBestMatchPlus()
    : m_countryTicks(0), m_postalTicks(0), m_cityTicks(0), m_streetTicks(0), m_startTicks(0), m_totalTicks(0), m_isUtf8Interface(0), m_isUtf8Database(0)
{
    m_instance = 0;
    m_ranking = 0;
    m_nextRanking = 0;
    m_matcher = 0;
    m_abbreviations = 0;
    m_expander = 0;
}

CLwtTryBestMatchPlus::~CLwtTryBestMatchPlus()
{
    m_instance = 0;
    m_ranking = 0;
    m_nextRanking = 0;
    m_matcher = 0;
    if (m_abbreviations) {
        delete m_abbreviations;
        m_abbreviations = 0;
    }
    if (m_expander) {
        delete m_expander;
        m_expander = 0;
    }
}

int CLwtTryBestMatchPlus::openDatabase()
{
    int isOpen = CLwtJobBase::openDatabase();
    if (isOpen) {
        m_isUtf8Interface = isUtf8Interface();
        m_isUtf8Database = isUtf8Database();
    }
    if (!m_expander)
        m_expander = new CInputExpander;
    if (!m_abbreviations)
        m_abbreviations = new CAbbreviationList(matchConfiguration.m_abbreviations);
    return isOpen;
}

void CLwtTryBestMatchPlus::closeDatabase()
{
    m_matcher = 0;
    if (m_expander) {
        delete m_expander;
        m_expander = 0;
    }
    if (m_abbreviations) {
        delete m_abbreviations;
        m_abbreviations = 0;
    }
}
