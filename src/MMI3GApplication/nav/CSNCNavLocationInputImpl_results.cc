/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN17CHBMessageAddressC1Ev=0x08defd08 _ZN17CHBMessageAddressD1Ev=0x08defd54 _ZN8CNavTextC1EPKcii=0x081b0848 _ZN8CNavTextC1EPKhii=0x081b0824 _ZN8CNavTextD1Ev=0x081b086c _ZN16SValueListStatusC1Ev=0x081d7c70 _ZN16SValueListStatusD1Ev=0x081d7c58 _ZN14CNavStringListC1Ev=0x080642b0 _ZN14CNavStringListD1Ev=0x0804d4b0 _ZN13CLIOptionListC1Ev=0x08085636 _ZN13CLIOptionListD1Ev=0x0808588c _ZN15CLILocationListC1EPK15SLILocationList=0x08e598fc _ZN15CLILocationListD1Ev=0x08e596e8 _ZN21CLISelectionCriterionC1Ev=0x08e3b674 _ZN21CLISelectionCriterionD1Ev=0x08e3b6a0 _ZN20CLISelectionCriteriaC1Ei=0x08e3b37c _ZN20CLISelectionCriteriaD1Ev=0x08e3b35c */
#include "CSNCNavLocationInputImpl.h"

extern const CHBTraceInfo traceSpell __asm__("d_09a763f4");
extern const CHBTraceInfo traceValueList __asm__("d_09a76400");
extern const CHBTraceInfo traceBestMatch __asm__("d_09a763e8");
extern const char textFile[] __asm__("s_0940fe18");
extern const char textUnique[] __asm__("s_0940fe4c");
extern const char textValid[] __asm__("s_0940fe78");
extern const char textFullMatch[] __asm__("s_0940fea4");
extern const char textRedundant[] __asm__("s_0940fec8");
extern const char textResultOption[] __asm__("s_09410214");
extern const char textFilled[] __asm__("s_09410238");
extern const char textPrevValues[] __asm__("s_09410258");
extern const char textListSize[] __asm__("s_0941028c");

enum { ACR_LI_VALUESPELLGETRESULT2 = 41 };

enum {
    SPELL_BYTES = 32,
    BITS_PER_BYTE = 8,
    MAX_LOCATIONS = 8,
    MAX_CRITERIA = 96,
    CRITERIA_CAPACITY = 32
};

void CSNCNavLocationInputImpl::readLI_ValueSpellGet(const SNavCoreMessage *message, const CHBMessageAddress &client)
{
    CHBTrace trace(&traceSpell);
    if (message->m_auftragstyp == ACR_LI_VALUESPELLGETRESULT2) {
        const SLISpellResult2 *result = (const SLISpellResult2 *)message;
        CNavText unique(result->m_unique);
        CNavText valid(result->m_valid);
        const int isFullMatch = result->m_isFullMatch != 0;
        valueSpellGetResult(client, unique, valid, isFullMatch);
        trace.info(textUnique, result->m_unique);
        trace.info(textValid, result->m_valid);
        trace.info(textFullMatch, isFullMatch);
    } else {
        const SLISpellResult *result = (const SLISpellResult *)message;
        unsigned char characters[256];
        unsigned char *character = characters;
        const unsigned char *bits = result->m_bits;
        if (*bits & 1) {
            trace.info(textRedundant);
            if ((*bits & ~1) && !*bits)
                hbAssertFailed(945, textFile);
        }
        ++bits;
        for (int i = 1; i < SPELL_BYTES; ++i, ++bits) {
            if (*bits) {
                unsigned value = *bits;
                int bit = 0;
                int isMore;
                do {
                    if (value & 1)
                        *character++ = i * BITS_PER_BYTE + bit;
                    value >>= 1;
                    ++bit;
                    isMore = bit < BITS_PER_BYTE && value;
                } while (isMore);
            }
        }
        *character = 0;
        CNavText unique(result->m_unique);
        CNavText valid(characters);
        const int isFullMatch = result->m_isFullMatch != 0;
        valueSpellGetResult(client, unique, valid, isFullMatch);
        trace.info(textUnique, result->m_unique);
        trace.info(textValid, characters);
        trace.info(textFullMatch, isFullMatch);
    }
}

void CSNCNavLocationInputImpl::readTexts(CNavStringList &texts, const SLIList *list, int count)
{
    if (count > 0) {
        const SLIListEntry *entry = list->first();
        texts.resize(count, CHBString());
        for (int i = 0; i < count; ++i) {
            {
                CNavText text(entry->m_text);
                texts.at(i) = text;
            }
            entry = entry->next();
        }
    }
}

void CSNCNavLocationInputImpl::readLI_ValueListGetStatus(const SNavCoreMessage *message)
{
    const SLIListStatusResult *result = (const SLIListStatusResult *)message;
    SValueListStatus status;
    CHBMessageAddress client;
    const SLIListStatus &list = result->m_status;
    m_auftragVector.find(client, result->m_status.m_order);
    status.m_sequence = client.m_sequence;
    status.m_first = list.m_first;
    status.m_last = list.m_last;
    status.m_total = list.m_total;
    int count = entryCount(&result->m_status.m_list);
    status.m_texts.reserve(count);
    readTexts(status.m_texts, &result->m_status.m_list, count);
    setValueListStatus(status);
}

void CSNCNavLocationInputImpl::readLI_ValueListGet(const SNavCoreMessage *message, const CHBMessageAddress &client)
{
    CHBTrace trace(&traceValueList);
    const SLIListResult *result = (const SLIListResult *)message;
    unsigned char option = result->m_list.m_option;
    const SLIList *list = &result->m_list;
    unsigned char isComplete = 1;
    CNavStringList texts;
    CLIOptionList options;
    int count = entryCount(list);
    trace.info(textResultOption, list->m_option);
    trace.info(textFilled, count);
    const SLIListEntry *entry = list->first();
    unsigned flags = client.m_instance;
    texts.resize(count, CHBString());
    unsigned char noOption = 0;
    options.resize(count, noOption);
    if ((flags >> 6) & 1) {
        trace.info(textPrevValues);
        for (int i = count - 1; i >= 0; --i) {
            options.at(i) = entry->m_option;
            {
                CNavText text(entry->m_text);
                texts.at(i) = text;
            }
            entry = entry->next();
        }
    } else {
        for (int i = 0; i < count; ++i) {
            options.at(i) = entry->m_option;
            {
                CNavText text(entry->m_text);
                texts.at(i) = text;
            }
            entry = entry->next();
        }
    }
    valueListGetResult(client, option, isComplete, texts, options);
}

void CSNCNavLocationInputImpl::readLI_TryBestMatch(const SNavCoreMessage *message, const CHBMessageAddress &client)
{
    CHBTrace trace(&traceBestMatch);
    const SLIBestMatch &result = ((const SLIBestMatchResult *)message)->m_match;
    unsigned char option = client.m_instance;
    CLILocationList locations(&result.m_locations);
    int count = locations.count();
    if (count <= 0)
        trace.info(textListSize, count);
    if (count > MAX_LOCATIONS)
        count = MAX_LOCATIONS;
    CLIOptionList qualities;
    for (int i = 0; i < count; ++i) {
        unsigned char quality = result.m_matches[i].m_quality;
        qualities.append(quality);
    }
    tryBestMatchResult(client, option, locations, qualities);
}

void CSNCNavLocationInputImpl::readLI_SelectionCriteria(const SNavCoreMessage *message, const CHBMessageAddress &client)
{
    const SLICriteriaResult *response = (const SLICriteriaResult *)message;
    CLISelectionCriteria criteria(CRITERIA_CAPACITY);
    const SLICriteria &result = response->m_criteria;
    if (response->m_criteria.m_count > 0) {
        int count = response->m_criteria.m_count;
        if (count > MAX_CRITERIA)
            count = MAX_CRITERIA;
        CLISelectionCriterion criterion;
        criteria.m_criteria.clear();
        for (int i = 0; i < count; ++i) {
            criterion.set(result.m_criteria[i].m_type, 1, result.m_criteria[i].m_isMandatory);
            criteria.m_criteria.append(criterion);
        }
    }
    selectionCriteriaResult(client, criteria);
}
