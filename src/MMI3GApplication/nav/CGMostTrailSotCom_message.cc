/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN19CMostTrailErrorInfoD1Ev=0x0807d524 */
#include "CGTrailController.h"

extern const CGTraceInfo messageInfo __asm__("d_098158c8");
extern const char connectText[] __asm__("s_09815510");
extern const char disconnectText[] __asm__("s_09815528");
extern const char falseText[] __asm__("s_09815544");
extern const char errorText[] __asm__("s_0981554c");
extern const char dataInfoText[] __asm__("s_0981557c");
extern const char dataNoInfoText[] __asm__("s_098155b4");
extern const char memoryInfoText[] __asm__("s_098155dc");
extern const char memoryNoInfoText[] __asm__("s_09815614");
extern const char functionText[] __asm__("s_0981563c");
extern const char reasonText[] __asm__("s_09815678");

void CGMostTrailSotCom::processMessage(CMostTrailEvent *event)
{
    CGTraceScope scope(&messageInfo);
    CMostTrailMessage &message = event->m_message;
    switch (message.m_reason) {
    case 11:
        CGTRACE(CGTRACE_CALL, &messageInfo, (connectText));
        m_isConnected = 1;
        m_controller->notifyLogDevConnectionChanged(1);
        break;
    case 12:
        CGTRACE(CGTRACE_CALL, &messageInfo, (disconnectText));
        m_isConnected = 0;
        m_controller->notifyLogDevConnectionChanged(0);
        break;
    case 0:
    case 4:
    case 8:
    case 9:
    case 10:
    case 14:
    case 24:
        CGCHECK(2, &messageInfo, 162, falseText, (errorText, message.m_reason, message.m_function));
        switch (message.m_function) {
        case 0xf90: {
            CMostTrailError *error = m_client->error();
            unsigned char code = error->code();
            CMostTrailErrorInfo info = error->info();
            const unsigned char *data = info.data();
            if (data)
                CGTRACE(CGTRACE_CALL, &messageInfo, (dataInfoText, code, data[0], data[1], data[2], data[3]));
            else
                CGTRACE(CGTRACE_CALL, &messageInfo, (dataNoInfoText, code));
            m_timer.stop();
            break;
        }
        case 0xfa5: {
            CMostTrailError *error = reinterpret_cast<CMostTrailError *>(m_client->memory());
            unsigned char code = error->code();
            CMostTrailErrorInfo info = error->info();
            const unsigned char *data = info.data();
            if (data)
                CGTRACE(CGTRACE_CALL, &messageInfo, (memoryInfoText, code, data[0], data[1], data[2], data[3]));
            else
                CGTRACE(CGTRACE_CALL, &messageInfo, (memoryNoInfoText, code));
            m_timer.stop();
            break;
        }
        }
        break;
    case 1:
    case 2:
    case 7:
        switch (message.m_function) {
        case 0x23c:
            switch (m_client->state()->value().value8()) {
            case 2:
                processOperable(1);
                break;
            case 1:
            case 3:
            case 4:
            case 5:
            case 132:
                processOperable(0);
                break;
            }
            break;
        case 0xf94:
            processTrackInfo();
            break;
        case 0xf9f:
            processTrackpointMode();
            break;
        case 0xfa5:
            processTrackpointMemoryUtilization();
            break;
        case 0xf95:
            processTrackpointLatest();
            break;
        case 0xf96:
            processTrackpointUpdate();
            break;
        case 0xf90:
            processTrackpointDataGet();
            break;
        default:
            CGCHECK(4, &messageInfo, 266, falseText, (functionText, message.m_function, message.m_reason));
        }
        break;
    default:
        CGCHECK(4, &messageInfo, 277, falseText, (reasonText, message.m_reason, message.m_function));
    }
}
