/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-cse-skip-blocks */
/* asmtree-syms: memcpy=0x08049910 __movstrSI12_i4=0x0804d180 convertCoordinates=0x08e81000 _ZN12CAddressListD1Ev=0x0820e5a4 _ZN10CVidSearchC1ERK12SSearchPointiRKi=0x08210cc4 _ZN10CVidSearchD1Ev=0x0820e4e4 _ZN20CVicinityDescriptionC1Ev=0x0820e5f0 _ZN14CPositionStateC1Ei=0x082019a0 _ZN10CPlaceTextC1EPKc=0x08e7cbcc _ZN10CPlaceTextC1Ev=0x0821116c _ZN14CRoutePositionC1ERK12SSearchPoint=0x08208230 _ZN14CNavCoordinateC1Ev=0x0820827c _ZN13CHeadingValueC1Ev=0x0820ec4c _ZN13CPositionItemC1Ev=0x0820ec38 _ZN16CRequestIteratorD1Ev=0x0820ed16 _ZN14CCriteriaTraceC1EPc=0x08ea05ec */
#include "CVidSearch.h"
#include "navTrace.h"

struct SSearchRadii {
    int m_radius[6];
};

extern const SSearchRadii searchRadii __asm__("d_0941e500");
extern const SSearchPoint invalidPosition __asm__("d_0943586c");
extern const char s_accessFailed[] __asm__("s_0941e5b4");
extern const char s_findVid[] __asm__("s_0941e5e0");
extern const char s_currentPosition[] __asm__("s_0941e60c");
extern const char s_noName[] __asm__("s_0941e638");
extern const char s_computeStart[] __asm__("s_0941e64c");
extern const char s_option[] __asm__("s_0941e668");
extern const char s_computeEnd[] __asm__("s_0941e678");

int clockTicks() __asm__("FUN_08e882c4");
int currentPosition(unsigned *segment, SSearchPoint *position, const char *caller) __asm__("FUN_08eabf20");

class CPositionState {
public:
    CPositionState(int state);
    int isSet(int flag) const __asm__("FUN_082019b0");

private:
    int m_state;
};

class CPlaceText : public CPlaceName {
public:
    CPlaceText();
    CPlaceText(const char *text);

    const CPlaceName &name() const __asm__("FUN_0820ed3a");

private:
    char m_text[260];
};

class CRoutePosition {
public:
    CRoutePosition(const SSearchPoint &position);

    int m_x;
    int m_y;
    int m_z;
};

class CHeadingValue {
public:
    CHeadingValue();

    SHeading m_heading;
};

class CPositionItem {
public:
    CPositionItem();
    const SNavPoint *point() const __asm__("FUN_0820e334");

private:
    int m_longitude;
    int m_latitude;
};

class CRequestItem {
public:
    int type(int *type) const __asm__("FUN_08e9f1c4");
    int position(CPositionItem *position) const __asm__("FUN_08ea0100");
    int heading(CHeadingValue *heading) const __asm__("FUN_08ea0348");
    int text(CPlaceText *text) const __asm__("FUN_08e9fd60");
};

class CRequestIterator {
public:
    ~CRequestIterator();

    const CRequestItem *operator*() const __asm__("FUN_08211ab4");
    int operator!=(const CRequestIterator &other) const __asm__("FUN_08211210");
    CRequestIterator &operator++() __asm__("FUN_0820ed24");

private:
    int m_0;
    int m_4;
};

class CCriteriaTrace {
public:
    CCriteriaTrace(char *trace);

private:
    int m_data[334];
};

class CWhereAmIRequest {
public:
    CRequestIterator begin() const __asm__("FUN_0821119c");
    CRequestIterator end() const __asm__("FUN_082111c4");
    int size() const __asm__("FUN_08206160");
    void trace(CCriteriaTrace &trace) const __asm__("FUN_08ea0c24");

    int m_0[519];
    short m_options;
};

class CEngineControl {
public:
    void useShortTimeout() __asm__("FUN_08ebba40");
    void useLongTimeout() __asm__("FUN_08ebba60");
};

class CWhereAmIListener {
public:
    virtual void pad0();
    virtual void pad1();
    virtual void pad2();
    virtual void prepare();
    virtual int store(const SVicinityTexts *texts);

    void finish(int result) __asm__("FUN_0820db34");
};

void clearTexts(SVicinityTexts *texts) __asm__("FUN_08212354");

unsigned CWhereAmI::findVid(const SSearchPoint &position, const CPlaceName &name)
{
    unsigned vid = 0;
    int start = clockTicks();
    unsigned count = 6;
    SSearchRadii radii = searchRadii;
    if (isOptionSet(0x800))
        count = 2;
    unsigned i;
    for (i = 0; i < count; i++) {
        CVidSearch search(position, radii.m_radius[i], name.key());
        int distance;
        if (search.search(&vid, &distance))
            break;
        if (!isLastAccessOk()) {
            navTrace(whereAmIInfo, s_accessFailed, i);
            break;
        }
    }
    int elapsed = clockTicks() - start;
    navTrace(whereAmIInfo, s_findVid, vid, i, elapsed);
    return vid;
}

int CWhereAmI::describeCurrentPosition(CVicinityDescription &vicinity)
{
    unsigned segment = 0;
    SSearchPoint position = invalidPosition;
    CPositionState state(currentPosition(&segment, &position, s_currentPosition));
    if (state.isSet(2) && !state.isSet(1) && isOptionSet(0x400)) {
        CPlaceText name(s_noName);
        unsigned vid = findVid(position, name);
        segment = vid ? vid | 1 : 0;
    }
    return describe(segment, *(const SSearchPoint *)&CRoutePosition(position), vicinity);
}

int CWhereAmI::describeRequestedPosition(const CWhereAmIRequest &request, CVicinityDescription &vicinity)
{
    CPlaceText text;
    CNavCoordinate coordinate;
    CHeadingValue heading;
    for (CRequestIterator it = request.begin(); it != request.end(); ++it) {
        const CRequestItem *item = *it;
        int type;
        if (item->type(&type)) {
            if (type == 124) {
                CPositionItem position;
                if (item->position(&position))
                    convertCoordinates(eFormatWgs84, position.point()->m_longitude, position.point()->m_latitude,
                                       eFormatNavigation, &coordinate.m_longitude, &coordinate.m_latitude);
            } else if (type == 259) {
                item->heading(&heading);
            } else if (type == 3) {
                item->text(&text);
            }
        }
    }
    const SSearchPoint &point = *(const SSearchPoint *)&coordinate;
    unsigned vid = findVid(point, text.name());
    int direction = drivingDirection(vid, heading.m_heading);
    return describe(vid ? vid | (direction == 1) : 0, point, vicinity);
}

int CWhereAmI::prepare(const CWhereAmIRequest &request, SVicinityTexts *texts)
{
    int prepared = 0;
    CVicinityDescription current;
    CVicinityDescription behind;
    CVicinityDescription ahead;
    m_options.set(request.m_options);
    if (m_engine) {
        if (isOptionSet(0x800))
            m_engine->useShortTimeout();
        else
            m_engine->useLongTimeout();
    }
    updateAccess();
    if (request.size() > 0)
        describeRequestedPosition(request, current);
    else
        describeCurrentPosition(current);
    if (current.isValid()) {
        if (!isOptionSet(0x2000))
            describeBehind(current.block(), current.position(), behind);
        if (!isOptionSet(0x4000))
            describeAhead(current.block(), current.position(), ahead);
        int mode = current.isLocated();
        if (mode) {
            clearTexts(texts);
            mode = 1;
            if (current.isComplete())
                mode = 2;
            addAll(current, ahead, behind, texts, mode);
            prepared = 1;
        } else {
            clearTexts(texts);
            addAll(current, ahead, behind, texts, mode);
            prepared = 1;
        }
    }
    return prepared;
}

void CWhereAmI::compute(CEngineControl *engine, const CWhereAmIRequest &request, CWhereAmIListener *listener)
{
    navTrace(whereAmIInfo, s_computeStart);
    CCriteriaTrace trace(whereAmIInfo);
    request.trace(trace);
    navTrace(whereAmIInfo, s_option, (unsigned short)request.m_options);
    m_engine = engine;
    if (prepare(request, &m_texts)) {
        ((const CWhereAmIRequest *)&m_texts.m_texts[0])->trace(trace);
        ((const CWhereAmIRequest *)&m_texts.m_texts[1])->trace(trace);
        ((const CWhereAmIRequest *)&m_texts.m_texts[2])->trace(trace);
        listener->prepare();
        listener->store(&m_texts);
        listener->finish(0);
    } else {
        listener->finish(-1);
    }
    m_engine = 0;
    navTrace(whereAmIInfo, s_computeEnd);
}
