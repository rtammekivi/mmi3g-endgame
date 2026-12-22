/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: memcpy=0x08049910 _ZN8CHRINodeC2Ev=0x08217ae8 _ZTV17CHRIGuidedTourSet=0x0941ec94 _ZN14CHRIGuidedTourC1Ev=0x082157f0 _ZN13CHRISegmentIdC1Ev=0x08213d3c _ZN17CHRIGuidedTourSetC1Ev=0x08214d80 */
#include "CHRINode.h"
#include "navTrace.h"

extern const char s_found[] __asm__("s_0941ecd4");
extern const char s_init[] __asm__("s_0941ed04");
extern const char s_arrow[] __asm__("s_0941ed34");
extern const char s_empty[] __asm__("s_0941ed3c");
extern const char s_currentFailed[] __asm__("s_0941ed40");
extern const char s_continue[] __asm__("s_0941ed90");
extern const char s_start[] __asm__("s_0941ede4");
extern const char s_storing[] __asm__("s_0941ee24");
extern const char s_storeFailed[] __asm__("s_0941ee68");
extern const char s_tourNotFound[] __asm__("s_0941eeb8");
extern const char s_visibleTours[] __asm__("s_0941ef50");
extern const char s_availableTours[] __asm__("s_0941ef94");
extern const char s_update[] __asm__("s_0941f1e4");
extern const char s_setTour[] __asm__("s_0941f28c");
extern const char s_tourFound[] __asm__("s_0941f2c8");
extern const char s_tourMissing[] __asm__("s_0941f2f8");
extern const char s_destinations[] __asm__("s_0941f32c");

extern "C" void *memcpy(void *to, const void *from, unsigned size);
void *hbMemset(void *data, int value, unsigned size) __asm__("FUN_0804b7cc");
CGuidedTourSource *guidedTourSource() __asm__("FUN_08230edc");
int isSelected(const void *selection, int attribute) __asm__("FUN_08202600");
int addNode(CNodeListMsg *message, const CHRINode *node, const void *selection) __asm__("FUN_082056d0");
int addDestination(CDestinationListMsg *message, const CHRIGuidedTour *tour, int selection) __asm__("FUN_08205668");

inline CHRIGuidedTourSet::STourNames::STourNames()
{
    hbMemset(m_text, 0, sizeof m_text);
}

CHRIGuidedTourSet::CHRIGuidedTourSet()
    : m_source(0), m_count(0), m_next(0), m_4372(0)
{
    m_source = guidedTourSource();
    if (m_source->isAvailable())
        m_count = m_source->count();
    navTrace(hriInfo, s_found, m_count);
}

void CHRIGuidedTourSet::init(const CHRISegmentId &parent)
{
    setParent(parent);
    m_id.set(0, -1, -1, -1, 0, 7, 0);
    validate();
    navTrace(hriInfo, s_init);
    m_id.trace(hriInfo, s_arrow, s_empty);
}

void CHRIGuidedTourSet::collect(const void *selection, CNodeListMsg *message, const CHRISegmentId &previous,
                                int option)
{
    if (!m_source->isAvailable())
        return;
    int isDetailed = 0;
    if (isSelected(selection, 142) || isSelected(selection, 147) || isSelected(selection, 148)
        || isSelected(selection, 149))
        isDetailed = 1;
    if (option) {
        int id = m_source->currentTour();
        if (!id || !m_source->contains(id))
            return;
        if (isDetailed)
            m_tour.set(m_source);
        else
            m_tour.setId(id);
        if (addNode(message, &m_tour, selection))
            navTrace(hriError, s_currentFailed, id);
    } else {
        int id;
        if (previous.level() == 8 && previous.tourId() && m_next) {
            navTrace(hriInfo, s_continue, previous.tourId(), m_next);
            if (!m_source->seek(previous.tourId()))
                return;
            id = m_source->next();
        } else {
            navTrace(hriInfo, s_start);
            id = m_source->first();
        }
        while (id) {
            navTrace(hriInfo, s_storing, id);
            if (isDetailed)
                m_tour.set(m_source);
            else
                m_tour.setId(id);
            if (addNode(message, &m_tour, selection)) {
                m_next = id;
                navTrace(hriError, s_storeFailed, id);
                id = 0;
            } else {
                id = m_source->next();
            }
        }
    }
}

void CHRIGuidedTourSet::destinations(const CHRISegmentId &id, int selection, CDestinationListMsg *message)
{
    int tourId = id.tourId();
    if (m_source->isAvailable()) {
        if (m_tour.tourId() != tourId && m_source->contains(tourId))
            m_tour.set(m_source);
        if (m_tour.tourId() == tourId)
            m_tour.destinations(0, 0, selection, message);
        else
            navTrace(hriWarning, s_tourNotFound, tourId);
    }
}

int CHRIGuidedTourSet::isExpandable(int option)
{
    int isExpandable = 0;
    if (option) {
        if (m_source->isAvailable()) {
            if (m_source->currentTour()) {
                navTrace(hriInfo, s_visibleTours, m_count, m_source->currentTour());
                isExpandable = 1;
            }
        }
    } else {
        navTrace(hriInfo, s_availableTours, m_count);
        isExpandable = m_count != 0;
    }
    return isExpandable;
}

void CHRIGuidedTourSet::update()
{
    navTrace(hriInfo, s_update);
    if (m_source->isAvailable())
        m_count = m_source->count();
}

void CHRIGuidedTour::set(CGuidedTourSource *source)
{
    m_source = 0;
    if (source->isAvailable()) {
        m_source = source;
        memcpy(&m_record, source->record(), sizeof m_record);
        m_id.set(0, m_record.m_id, 0, 0, 1, 8, 0);
    }
}

void CHRIGuidedTour::setId(int id)
{
    if (id) {
        m_id.set(0, id, 0, 0, 1, 8, 0);
        hbMemset(&m_record, 0, sizeof m_record);
        m_record.m_id = id;
        m_record.m_index = id;
    }
}

void CHRIGuidedTour::setGuidedTour(const CHRISegmentId &id, CGuidedTourSource *source)
{
    navTrace(hriInfo, s_setTour);
    m_source = source;
    m_id.clear();
    if (id.level() == 8 && m_source->contains(id.tourId())) {
        m_id = id;
        memcpy(&m_record, m_source->record(), sizeof m_record);
        navTrace(hriInfo, s_tourFound, id.tourId());
    } else {
        navTrace(hriInfo, s_tourMissing, id.tourId());
    }
}

int CHRIGuidedTour::destinations(unsigned start, unsigned end, int selection, CDestinationListMsg *message)
{
    int count = 0;
    navTrace(hriInfo, s_destinations, start, end);
    do {
        if (!m_source)
            break;
        if (start == 0 && end == 0) {
            if (!m_source->firstDestination() || addDestination(message, this, selection))
                break;
            start++;
            end = -1;
            count = 1;
        } else if (start >= end) {
            if (!m_source->seekDestination(start + 1) || addDestination(message, this, selection))
                break;
            start++;
            end = -1;
            count = 1;
        } else {
            if (!m_source->seekDestination(start + 1) || addDestination(message, this, selection))
                break;
            start++;
            count = 1;
        }
        while (start != end && m_source->nextDestination() && !addDestination(message, this, selection)) {
            start++;
            count++;
        }
    } while (0);
    return count;
}

const CHRISegmentId &CHRIGuidedTour::destinationId()
{
    if (m_source)
        m_destinationId.set(0, m_record.m_id, -1, -1, 1, 8, m_source->extra());
    else
        m_destinationId.reset();
    return m_destinationId;
}
