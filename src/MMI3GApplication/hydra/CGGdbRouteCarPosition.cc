/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: memcpy=0x08049910 _Znwj=0x0807e738 _ZN14CHeapReferenceD1Ev=0x08cc48ec _ZN14CHeapReferenceD2Ev=0x08cc48ec _ZN14CHeapReferenceaSERKS_=0x08cc4914 _ZN22CGGdbRawRouteReferenceC1Ev=0x08c90248 _ZN21CGGdbCarPosControllerC1EP15CGGdbController=0x08c96c24 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGGdbRouteController.h"
#include "CGGdbMostRouteProvider.h"
#include "CMutex.h"

extern const CGnTraceContext traceCarPosition __asm__("d_0980e2b0");
extern const char textCanNotInstantiate[] __asm__("s_0980d6d8");
extern const char textCarPosController[] __asm__("s_0980d704");
extern const char textEmpty[] __asm__("d_0980d720");
extern const char textSameGdb[] __asm__("s_0980d724");
extern const char textPositionInCounted[] __asm__("s_0980d730");
extern const char textPositionIn[] __asm__("s_0980d758");
extern const char textPositionInOutCounted[] __asm__("s_0980d77c");
extern const char textPositionInOut[] __asm__("s_0980d798");
extern unsigned convertedPositions __asm__("d_09a5a070");
extern unsigned forwardedPositions __asm__("d_09a5a074");

class CGGdbRouteAdministrator : public CHeapObject {
public:
    CGGdbRouteAdministrator();
    static void copyKey(SGRouteKey &to, const SGRouteKey &from)
    {
        unsigned *words = to.m_words;
        const unsigned *others = from.m_words;
        words[0] = others[0];
        words[1] = others[1];
        words[2] = others[2];
        words[3] = others[3];
        to.m_index = from.m_index;
    }
    void getCurrentKey(SGRouteKey &key)
    {
        m_mutex.lock();
        copyKey(key, m_currentKey);
        m_mutex.unlock();
    }

    int m_28[2];
    CMutex m_mutex;
    int m_40[(112 - 36 - sizeof(CMutex)) / 4];
    SGRouteKey m_currentKey;
};


int isOpen(const CGGdbDatabase *gdb) __asm__("FUN_08c90256");
void setCarPosition(CGGdbRawRoute *rawRoute, int x, int y, unsigned time, int source, int a, int b)
    __asm__("FUN_08cbc35c");

void CGGdbRouteController::handleCarPosition(const SGPoint &point, short angle, const SGRawCarPosition &position,
                                             int source)
{
    CGnTraceScope trace(&traceCarPosition);
    CGGdbRouteAdministratorReference administrator = m_positionProvider->getRouteAdministrator(0);
    SGCarPositionConversion conversion;
    conversion.m_32 = 0;
    int rawOffset = -1;
    if (administrator.get()) {
        CGGdbRawRouteReference rawRoute;
        static_cast<CGGdbRouteAdministrator *>(administrator.get())->getCurrentKey(conversion.m_routeKey);
        getRawRoute(administrator.get(), conversion.m_routeKey, rawRoute);
        int route = findRoute(conversion.m_routeKey);
        if (route >= 0 && rawRoute.get()) {
            conversion.m_32 = rawRoute->m_path.m_0;
            setCarPosition(rawRoute.operator->(), point.m_x, point.m_y,
                           position.m_time | (position.m_isAbsolute == 1), source, 1, 1);
            if (rawRoute->m_path.m_position.m_isValid)
                rawOffset = rawRoute->m_path.m_position.m_offset;
        }
    }
    if (!m_carPosController) {
        m_carPosController = new CGGdbCarPosController(m_gdbController);
        if (!m_carPosController)
            GN_ASSERT(&traceCarPosition, GnError, 1627, textCarPosController, (textCanNotInstantiate));
    }
    CGGdbDatabaseReference gdb = m_gdbController->getFirstLevel(&conversion.m_defaultLayerIndex,
                                                                (unsigned *)&conversion.m_76);
    CGGdbDatabaseReference preferredGdb = m_gdbController->getPreferredLevel(&conversion.m_routeLayerIndex,
                                                                             (unsigned *)&conversion.m_80);
    if (preferredGdb.get() != gdb.get())
        GN_ASSERT(&traceCarPosition, GnError, 1633, textSameGdb, (textEmpty));
    if (gdb.isValid() && isOpen(gdb.get()) && m_carPosController) {
        conversion.m_position = point;
        conversion.m_direction = angle;
        conversion.m_movement = (const SGCarMovement &)position;
        conversion.m_60 = rawOffset;
        static_cast<CHeapReference &>(conversion.m_gdb) = gdb;
        conversion.m_token = 0;
        convertedPositions++;
        if (!(convertedPositions & 15))
            GN_TRACE(&traceCarPosition, GnInfo,
                     (textPositionInCounted, conversion.m_position.m_x, conversion.m_position.m_y,
                      conversion.m_direction, conversion.m_movement.m_heading, conversion.m_movement.m_isAbsolute,
                      conversion.m_60, conversion.m_32, convertedPositions));
        else
            GN_TRACE(&traceCarPosition, 64,
                     (textPositionIn, conversion.m_position.m_x, conversion.m_position.m_y, conversion.m_direction,
                      conversion.m_movement.m_heading, conversion.m_movement.m_isAbsolute, conversion.m_60,
                      conversion.m_32));
        m_carPosController->handleNewRawPos(conversion);
    } else {
        SGMatchedPosition matched;
        matched.m_valid = angle;
        matched.m_4 = 0;
        matched.m_8 = point;
        matched.m_16.clear();
        matched.m_24 = 0;
        matched.m_28 = point;
        matched.m_36.clear();
        matched.m_routeKey.set(0, 0, 0, 0);
        matched.m_64 = 0;
        matched.m_68 = rawOffset;
        matched.m_72 = 0;
        matched.m_76 = point;
        m_server->sendMatchedPosition(matched);
        forwardedPositions++;
        if (!(forwardedPositions & 15))
            GN_TRACE(&traceCarPosition, GnInfo,
                     (textPositionInOutCounted, matched.m_8.m_x, matched.m_8.m_y, matched.m_valid,
                      forwardedPositions));
        else
            GN_TRACE(&traceCarPosition, 64,
                     (textPositionInOut, matched.m_8.m_x, matched.m_8.m_y, matched.m_valid));
    }
}
