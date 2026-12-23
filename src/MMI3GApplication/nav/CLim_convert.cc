/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: _ZN8CLimListC1Ev=0x08ea0e10 _ZN8CLimListD1Ev=0x08203350 _ZN12CLimIteratorD1Ev=0x0820ed16 _ZN12CRequestTextC1Ev=0x0821116c memcpy=0x08049910 memset=0x0804b7cc strncpy=0x0804b1ac */
#include "CLim.h"

extern "C" void *memcpy(void *target, const void *source, unsigned size);
extern "C" void *memset(void *target, int value, unsigned size);
extern "C" char *strncpy(char *target, const char *source, unsigned size);

extern int isKillRouteHandled __asm__("d_09a5c128");
extern const char s_routeRequest[] __asm__("s_0991b7a4");
extern const char s_transformRequest[] __asm__("s_0991b524");
extern const char s_countRequest[] __asm__("s_0991b4cc");
extern const char s_listRequest[] __asm__("s_0991b47c");
extern const char s_spellRequest[] __asm__("s_0991b500");
extern const char s_criteriaRequest[] __asm__("s_0991b57c");
extern const char s_detailRequest[] __asm__("s_0991b550");
extern const char s_bestMatchRequest[] __asm__("s_0991b5ac");
extern const char s_sdsRelease[] __asm__("s_0991b6e4");
extern const char s_directKillRoute[] __asm__("s_0991b74c");
extern const char s_killRoute[] __asm__("s_0991b710");
extern const char s_tripRequest[] __asm__("s_0991b600");
extern const char s_sdsPrepare[] __asm__("s_0991b624");
extern const char s_sdsTranslate[] __asm__("s_0991b69c");
extern const char s_sdsInfo[] __asm__("s_0991b65c");
extern const char s_bestMatchPlus[] __asm__("s_0991b5d4");
extern const char s_oldList[] __asm__("s_0991b7e0");
extern const char s_oldSpell[] __asm__("s_0991b83c");
extern const char s_oldDetail[] __asm__("s_0991b870");
extern const char s_oldCount[] __asm__("s_0991b8a8");
extern const char s_oldCriteria[] __asm__("s_0991b8e8");
extern const char s_oldTransform[] __asm__("s_0991b924");
extern const char s_oldBestMatch[] __asm__("s_0991b960");
extern const char s_oldBestMatchPlus[] __asm__("s_0991b998");
extern const char s_oldTrip[] __asm__("s_0991b9c8");
extern const char s_oldSdsPrepare[] __asm__("s_0991b9f8");
extern const char s_oldSdsInfo[] __asm__("s_0991ba3c");

void navTrace(SLimTrace *trace, int level, const char *format, ...) __asm__("FUN_08f060a4");
int copyLitText(char *target, const char *source, int size) __asm__("FUN_08cd01ec");
unsigned convertDescription(SLimMostRequest *most, SLimRequest *request) __asm__("FUN_08efbc18");

class CRequestText : public CGtmText {
public:
    CRequestText();
};

class CRequestItem {
public:
    int getKind(int *kind) const __asm__("FUN_08e9f1c4");
    int read(CRequestText *text) const __asm__("FUN_08e9fd60");
};

void CLim::convertFromMost(SLimMostRequest *request)
{
    m_isPartial = 1;
    switch (request->m_type) {
    case 32:
        navTrace(&limTrace, 1, s_listRequest, request->m_number, request->m_list.m_options.m_limit, request->m_list.m_options.m_getOption, request->m_list.m_options.m_sortOption);
        m_filter.setList(request->m_list.m_names, request->m_number, request->m_type);
        break;
    case 35:
        navTrace(&limTrace, 1, s_countRequest, request->m_number, request->m_count.m_limit);
        m_filter.setList(request->m_count.m_names, request->m_number, request->m_type);
        break;
    case 39:
        navTrace(&limTrace, 1, s_spellRequest, request->m_number);
        m_filter.setList(request->m_names, request->m_number, request->m_type);
        break;
    case 43:
        navTrace(&limTrace, 1, s_transformRequest, request->m_number);
        m_filter.setList(request->m_names, request->m_number, request->m_type);
        m_isPartial = 0;
        break;
    case 46:
        navTrace(&limTrace, 1, s_detailRequest, request->m_number);
        m_filter.setList(request->m_names, request->m_number, request->m_type);
        break;
    case 49:
        navTrace(&limTrace, 1, s_criteriaRequest, request->m_number);
        m_filter.setList(request->m_names, request->m_number, request->m_type);
        break;
    case 54:
        navTrace(&limTrace, 1, s_bestMatchRequest, request->m_number);
        m_filter.setList(request->m_names, request->m_number, request->m_type);
        m_isPartial = 0;
        break;
    case 5550:
        navTrace(&limTrace, 1, s_bestMatchPlus, request->m_number);
        m_filter.setList(request->m_bestMatch.m_names, request->m_number, request->m_type);
        m_isPartial = 0;
        break;
    case 129:
        navTrace(&limTrace, 1, s_tripRequest, request->m_number);
        m_filter.setList(request->m_trip.m_names, request->m_number, request->m_type);
        break;
    case 4901:
        navTrace(&limTrace, 1, s_sdsPrepare, request->m_number, request->m_sdsPrepare.m_options);
        m_filter.setList(request->m_sdsPrepare.m_names, request->m_number, request->m_type);
        break;
    case 4906:
        navTrace(&limTrace, 1, s_sdsInfo, request->m_number, request->m_sdsInfo.m_ids, request->m_sdsInfo.m_options);
        m_filter.setList(request->m_sdsInfo.m_names, request->m_number, request->m_type);
        break;
    case 4908:
        navTrace(&limTrace, 1, s_sdsTranslate, request->m_number, request->m_sdsTranslate.m_from, request->m_sdsTranslate.m_to, request->m_sdsTranslate.m_options);
        m_filter.reset();
        m_filter.setNumber(request->m_number);
        m_filter.setType(request->m_type);
        m_isPartial = 0;
        break;
    case 4903:
        navTrace(&limTrace, 1, s_sdsRelease, request->m_number);
        m_filter.reset();
        m_filter.setNumber(request->m_number);
        m_filter.setType(request->m_type);
        m_isPartial = 0;
        break;
    case 131:
        if (isKillRouteHandled) {
            navTrace(&limTrace, 1, s_killRoute, request->m_number, request->m_route.m_destination, request->m_route.m_handle);
            m_filter.reset();
            m_filter.setNumber(request->m_number);
            m_filter.setType(request->m_type);
            m_isPartial = 0;
        } else {
            navTrace(&limTrace, 1, s_directKillRoute, request->m_number, request->m_route.m_destination, request->m_route.m_handle);
        }
        break;
    case 57:
        navTrace(&limTrace, 1, s_routeRequest, request->m_number);
        m_filter.setList(request->m_sdsInfo.m_names, request->m_number, request->m_type);
        break;
    }
}

void CLim::convertRequest(SLimRequest *request)
{
    m_isPartial = 1;
    switch (request->m_type) {
    case 31:
        navTrace(&limTrace, 1, s_oldList, request->m_number, request->m_list.m_options.m_limit, request->m_list.m_options.m_getOption, request->m_list.m_options.m_sortOption);
        m_filter.setEntries(request->m_list.m_entries.m_entries, request->m_number, request->m_type);
        m_mostRequest.m_list.m_options.m_getOption = request->m_list.m_options.m_getOption;
        m_mostRequest.m_list.m_options.m_c = request->m_list.m_options.m_c;
        m_mostRequest.m_list.m_options.m_sortOption = request->m_list.m_options.m_sortOption;
        m_mostRequest.m_list.m_options.m_limit = request->m_list.m_options.m_limit;
        break;
    case 38:
        navTrace(&limTrace, 1, s_oldSpell, request->m_number);
        m_filter.setEntries(request->m_names.m_entries.m_entries, request->m_number, request->m_type);
        break;
    case 45:
        navTrace(&limTrace, 1, s_oldDetail, request->m_number);
        m_filter.setEntries(request->m_names.m_entries.m_entries, request->m_number, request->m_type);
        break;
    case 34:
        navTrace(&limTrace, 1, s_oldCount, request->m_number, request->m_names.m_limit);
        m_filter.setEntries(request->m_names.m_entries.m_entries, request->m_number, request->m_type);
        m_mostRequest.m_count.m_limit = request->m_names.m_limit;
        break;
    case 48:
        navTrace(&limTrace, 1, s_oldCriteria, request->m_number);
        m_filter.setEntries(request->m_names.m_entries.m_entries, request->m_number, request->m_type);
        break;
    case 42:
        navTrace(&limTrace, 1, s_oldTransform, request->m_number);
        m_filter.setEntries(request->m_names.m_entries.m_entries, request->m_number, request->m_type);
        m_isPartial = 0;
        break;
    case 53:
        navTrace(&limTrace, 1, s_oldBestMatch, request->m_number);
        m_filter.setEntries(request->m_names.m_entries.m_entries, request->m_number, request->m_type);
        m_isPartial = 0;
        break;
    case 5551:
        navTrace(&limTrace, 1, s_oldBestMatchPlus, request->m_number);
        m_filter.setEntries(request->m_bestMatch.m_entries.m_entries, request->m_number, request->m_type);
        m_mostRequest.m_bestMatch.m_options.m_c = request->m_bestMatch.m_c;
        m_mostRequest.m_bestMatch.m_options.m_8 = request->m_bestMatch.m_8;
        m_mostRequest.m_bestMatch.m_options.m_0 = request->m_bestMatch.m_0;
        m_mostRequest.m_bestMatch.m_options.m_10 = request->m_bestMatch.m_10;
        m_mostRequest.m_bestMatch.m_options.m_14 = request->m_bestMatch.m_14;
        m_mostRequest.m_bestMatch.m_options.m_4 = request->m_bestMatch.m_4;
        m_isPartial = 0;
        break;
    case 128:
        navTrace(&limTrace, 1, s_oldTrip, request->m_number);
        m_filter.setEntries(request->m_entries.m_entries, request->m_number, request->m_type);
        m_mostRequest.m_trip.m_trip.m_x = request->m_trip.m_x;
        m_mostRequest.m_trip.m_trip.m_y = request->m_trip.m_y;
        memcpy(m_mostRequest.m_trip.m_trip.m_name, request->m_trip.m_name, sizeof(m_mostRequest.m_trip.m_trip.m_name));
        m_mostRequest.m_trip.m_trip.m_kind = request->m_trip.m_kind;
        m_mostRequest.m_trip.m_trip.m_flags = request->m_trip.m_flags;
        break;
    case 4900:
        navTrace(&limTrace, 1, s_oldSdsPrepare, request->m_number, request->m_sds.m_texts[0]);
        m_filter.setEntries(request->m_entries.m_entries, request->m_number, request->m_type);
        copyLitText(m_mostRequest.m_sdsPrepare.m_options, request->m_sds.m_texts[0], sizeof(m_mostRequest.m_sdsPrepare.m_options));
        break;
    case 4905:
        navTrace(&limTrace, 1, s_oldSdsInfo, request->m_number, request->m_sds.m_texts[0], request->m_sds.m_texts[1]);
        m_filter.setEntries(request->m_entries.m_entries, request->m_number, request->m_type);
        copyLitText(m_mostRequest.m_sdsInfo.m_ids, request->m_sds.m_texts[0], sizeof(m_mostRequest.m_sdsInfo.m_ids));
        copyLitText(m_mostRequest.m_sdsInfo.m_options, request->m_sds.m_texts[1], sizeof(m_mostRequest.m_sdsInfo.m_options));
        break;
    }
    m_mostRequest.m_number = request->m_number;
    m_mostRequest.m_type = request->m_type;
}

unsigned convertDescription(SLimMostRequest *most, SLimRequest *request)
{
    SLimEntries *entries = 0;
    int *kind = 0;
    const int *names = 0;
    memset(request, 0, sizeof(*request));
    request->m_number = most->m_number;
    switch (most->m_type) {
    case 32:
        request->m_type = 31;
        request->m_list.m_options.m_getOption = most->m_list.m_options.m_getOption;
        request->m_list.m_options.m_c = most->m_list.m_options.m_c;
        request->m_list.m_options.m_sortOption = most->m_list.m_options.m_sortOption;
        request->m_list.m_options.m_limit = most->m_list.m_options.m_limit;
        names = most->m_list.m_names;
        entries = &request->m_list.m_entries;
        break;
    case 35:
        request->m_type = 34;
        request->m_names.m_limit = most->m_count.m_limit;
        names = most->m_count.m_names;
        entries = &request->m_names.m_entries;
        break;
    case 39:
        request->m_type = 38;
        names = most->m_names;
        entries = &request->m_names.m_entries;
        break;
    case 43:
        request->m_type = 42;
        names = most->m_names;
        entries = &request->m_names.m_entries;
        break;
    case 46:
        request->m_type = 45;
        names = most->m_names;
        entries = &request->m_names.m_entries;
        kind = &request->m_names.m_kind;
        break;
    case 49:
        request->m_type = 48;
        names = most->m_names;
        entries = &request->m_names.m_entries;
        kind = &request->m_names.m_kind;
        break;
    case 54:
        request->m_type = 53;
        names = most->m_names;
        entries = &request->m_names.m_entries;
        break;
    case 129:
        request->m_type = 128;
        request->m_trip.m_x = most->m_trip.m_trip.m_x;
        request->m_trip.m_y = most->m_trip.m_trip.m_y;
        memcpy(request->m_trip.m_name, most->m_trip.m_trip.m_name, sizeof(request->m_trip.m_name));
        request->m_trip.m_kind = most->m_trip.m_trip.m_kind;
        request->m_trip.m_flags = most->m_trip.m_trip.m_flags;
        names = most->m_trip.m_names;
        entries = &request->m_entries;
        break;
    case 131:
        request->m_type = 131;
        request->m_route.m_destination = most->m_route.m_destination;
        request->m_route.m_handle = most->m_route.m_handle;
        break;
    case 57:
        request->m_type = 56;
        names = most->m_names;
        entries = &request->m_entries;
        break;
    case 135:
        request->m_type = 135;
        memcpy(request->m_8, most->m_8, 344);
        break;
    default:
        request->m_type = most->m_type;
    }
    unsigned short count = 0;
    if ((names && entries) != 0) {
        CLimList list;
        if (list.read((const char *)(names + 1), *names)) {
            SLimEntry *entry = entries->m_entries;
            CLimIterator item = list.begin();
            while (count < 8 && item != list.end()) {
                (*item)->getKind(&entry->m_kind);
                CRequestText text;
                (*item)->read(&text);
                strncpy(entry->m_text, text.getText(), sizeof(entry->m_text) - 1);
                ++item;
                entry++;
                count++;
            }
            if (count < 8)
                entry->m_kind = 0;
            if (kind)
                *kind = count ? entries->m_entries[count - 1].m_kind : 0;
            count = list.getCount();
        }
    }
    return count;
}
