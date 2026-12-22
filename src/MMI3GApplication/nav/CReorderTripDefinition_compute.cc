/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: _ZN15CReorderOptionsC1Eh=0x081fe5e4 */
#include "CReorderTripDefinition.h"
#include "navTrace.h"

extern char reorderInfo[] __asm__("d_09b9e744");
extern char reorderError[] __asm__("d_09b9e754");
extern char reorderWarning[] __asm__("d_09b9e764");
extern void *const reorderTiming __asm__("d_09874e68");
extern const char s_startReorder[] __asm__("s_09420e10");
extern const char s_routeHandles[] __asm__("s_09420e40");
extern const char s_firstCallback[] __asm__("s_09420e58");
extern const char s_travelTime[] __asm__("s_09420e74");
extern const char s_optimal[] __asm__("s_09420e90");
extern const char s_wrongMode[] __asm__("s_09420eb0");
extern const char s_filter[] __asm__("s_09420ec8");
extern const char s_wrongFilter[] __asm__("s_09420ee4");
extern const char s_secondCallback[] __asm__("s_09420efc");
extern const char s_endReorder[] __asm__("s_09420f18");

void traceTiming(void *timing, const char *text) __asm__("FUN_08e89ac0");

class CGrmMostMsg {
public:
    int addTrip(unsigned short trip) __asm__("FUN_08204838");
    void sendError() __asm__("FUN_08207370");
    void send() __asm__("FUN_08207488");
    const char *data() const __asm__("FUN_08208408");
    int size() const __asm__("FUN_0820841c");
    int sender() const __asm__("FUN_0821af40");
    void setReceiver(int receiver) __asm__("FUN_0821a430");
    void setState(int state) __asm__("FUN_0821a078");
};

void CReorderTripDefinition::computeReorder(SReorderRequest *request, CGrmMostMsg *message)
{
    traceTiming(reorderTiming, s_startReorder);
    if (prepareReorder(request)) {
        message->addTrip((unsigned short)request->m_trip);
        message->setReceiver(message->sender());
        message->setState(0);
        navTrace(reorderInfo, s_routeHandles, message->size());
        if (request->m_callback) {
            int result = request->m_callback(&request->m_sender, 107, message->data(), message->size());
            if (result != 1)
                navTrace(reorderWarning, s_firstCallback, result);
        } else {
            message->send();
        }
        CReorderOptions options((unsigned char)request->m_options);
        switch (request->m_filter) {
        case 1:
            switch (request->m_mode) {
            case 3:
                calcRealRoadDistance(options, &request->m_sender);
                break;
            case 1:
                switch (request->m_criterion) {
                case 1:
                    sortByAirDistance(options, &request->m_sender);
                    break;
                case 2:
                    sortByRealRoadDistance(options, &request->m_sender);
                    break;
                case 3:
                    navTrace(reorderWarning, s_travelTime);
                    break;
                }
                break;
            case 2:
                navTrace(reorderWarning, s_optimal);
                break;
            default:
                navTrace(reorderError, s_wrongMode, request->m_mode);
                break;
            }
            break;
        case 2:
            navTrace(reorderWarning, s_filter, request->m_filter);
            break;
        default:
            navTrace(reorderWarning, s_wrongFilter, request->m_filter);
            break;
        }
    } else {
        message->sendError();
        message->setState(-1);
        return;
    }
    if (m_isCancelled) {
        int result = request->m_callback(&request->m_sender, 107, message->data(), message->size());
        if (result != 1)
            navTrace(reorderWarning, s_secondCallback, result);
    }
    traceTiming(reorderTiming, s_endReorder);
}
