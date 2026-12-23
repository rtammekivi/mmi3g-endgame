/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: _ZN10CLwtSenderC1Et=0x08efc730 _ZN9CLimStoreC1Ev=0x08efced4 _ZN14CLimStoreEntryC1Ev=0x08efcea8 */
#include "CLim.h"

struct CLimStoreEntry {
    CLimStoreEntry();

    int m_0[3];
};

class CLimStore {
public:
    CLimStore();

private:
    CLimStoreEntry m_entries[64];
    int m_amount;
};

extern const char isPassive __asm__("d_09874971");
extern const char s_noDetails[] __asm__("s_0991be30");
extern const char s_noMessage[] __asm__("s_0991be68");
extern const char s_started[] __asm__("s_0991bea0");
extern const char s_noEvent[] __asm__("s_0991bee0");
extern const char s_noStart[] __asm__("s_0991bf20");
extern const char s_startedFor[] __asm__("s_0991bf54");
extern const char s_panic[] __asm__("s_0991bf94");

CLwtSender::CLwtSender(unsigned short size)
    : m_reader(0), m_results(0), m_writer(0), m_timeout(20000), m_isPassive(isPassive != 0), m_version(0), m_smallSize(1980), m_largeSize(6048)
{
}

int CLimPoiSearcher::getPoiDetails(const SLimSearch *search)
{
    int isDirect = search->m_kind == 4 || search->m_kind == 5;
    SLimPoiRequest *request = isDirect ? createNear(search) : create(search);
    if (request) {
        if (!search->m_isNear)
            request->m_kind = isDirect ? 6 : 4;
        else
            request->m_kind = 8;
        int flags = request->m_flags;
        if (search->m_isExact)
            flags |= 8;
        request->m_flags = flags;
        if (!send(m_size))
            navTrace(&limTrace, 0, s_noDetails);
    } else {
        navTrace(&limTrace, 0, s_noMessage);
    }
    return 1;
}

int CLimPoiSearcher::startPoiGeoIndexSearch(const SLimSearch *search)
{
    SLimPoiRequest *request = createNear(search);
    if (request) {
        if (!search->m_isNear)
            request->m_kind = search->m_kind == 4 ? 5 : 7;
        else
            request->m_kind = 8;
        if (send(m_nearSize)) {
            navTrace(&limTrace, 1, s_started, search->m_x, search->m_y);
        } else {
            navTrace(&limTrace, 0, s_noEvent);
            return 0;
        }
    }
    return 1;
}

int CLimPoiSearcher::startSearch(const SLimSearch *search)
{
    SLimPoiRequest *request = create(search);
    if (request) {
        request->m_kind = search->m_kind == 2 ? 2 : 3;
        if (!send(m_size)) {
            navTrace(&limTrace, 0, s_noStart);
            return 0;
        } else {
            navTrace(&limTrace, 1, s_startedFor, search->m_first, search->m_last, search->m_x, search->m_y);
        }
    } else {
        navTrace(&limTrace, 0, s_noStart);
        return 0;
    }
    return 1;
}

int CLimPoiSearcher::startGetTypeList(const SLimSearch *search)
{
    SLimPoiRequest *request = create(search);
    if (request) {
        request->m_kind = 0;
        int flags = request->m_flags;
        if (search->m_kind == 2 && !search->m_last && search->m_area)
            flags |= 2;
        request->m_flags = flags;
        if (!send(m_size)) {
            navTrace(&limTrace, 1, s_panic);
            return 0;
        }
    }
    return 1;
}

int CLimPoiSearcher::startPhoneSearch(const SLimSearch *search)
{
    int result = 0;
    SLimPoiRequest *request = create(search);
    if (request) {
        request->m_flags |= 32;
        int flags = request->m_flags;
        if (search->m_kind == 3)
            flags |= 16;
        request->m_flags = flags;
        request->m_kind = 1;
        request->m_area = search->m_first;
        result = send(m_size);
    }
    return result;
}

CLimStore::CLimStore()
    : m_amount(0)
{
}
