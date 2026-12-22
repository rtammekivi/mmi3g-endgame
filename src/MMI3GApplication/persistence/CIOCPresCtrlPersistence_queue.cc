/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CIOCPresCtrlDevices.h"

extern const CHBTraceInfo traceNextElem __asm__("d_09d03b20");
extern const char textEmpty[] __asm__("s_096c5e54");
extern const char textElement[] __asm__("s_096c5e98");
extern const char textRequest[] __asm__("s_096c5ed0");
extern const char textSetCodingActiveNavDb[] __asm__("s_096c5f44");
extern const char textSetCodingInternalModules[] __asm__("s_096c5f6c");
extern const char textSetHbRegioncode[] __asm__("s_096c5f98");
extern const char textSetDatasetWrong[] __asm__("s_096c5fb8");
extern const char textGetCodingActiveNavDb[] __asm__("s_096c6010");
extern const char textGetDatasetWrong[] __asm__("s_096c6068");
extern const char textGetHbRegioncode[] __asm__("s_096c60c8");
extern const char textUnknown[] __asm__("s_096c6118");

void CIOCPresCtrlPersistence::processNextQueueElem()
{
    CHBTrace trace(&traceNextElem);
    if (m_queue.size() == 0) {
        trace.warning(textEmpty);
        m_busy = 0;
        m_engineeringState = 3;
    } else {
        if (trace.isEnabled(8)) {
            for (unsigned char i = 0; i < m_queue.size(); ++i) {
                const SIOCRequest &keyed = m_queue.at(i);
                const SIOCRequest &identified = m_queue.at(i);
                const SIOCRequest &typed = m_queue.at(i);
                trace.info(textElement, i, keyed.m_key, identified.m_id, typed.m_type);
            }
        }
        SIOCRequest &request = m_queue.at(0);
        trace.warning(textRequest, request.m_id, request.m_key, request.m_type);
        switch (request.m_id) {
        case 276:
            trace.info(textSetCodingActiveNavDb);
            processWriteInt(0x100000, request.m_value, 1);
            break;
        case 287:
            trace.info(textSetCodingInternalModules);
            processWriteInt(0x110001, request.m_value, 1);
            break;
        case 277:
            processWriteInt(0x100002, request.m_value, 1);
            break;
        case 279:
            processWriteInt(0x100004, request.m_value, 1);
            break;
        case 280:
            processWriteInt(0x100006, request.m_value, 1);
            break;
        case 278:
            processWriteInt(0x100008, request.m_value, 1);
            break;
        case 285:
            processWriteInt(0x100060, request.m_value, 1);
            break;
        case 286:
            processWriteInt(0x100062, request.m_value, 1);
            break;
        case 281:
        case 282:
        case 283:
        case 284:
            processWriteInt(request.m_key, request.m_value, 1);
            break;
        case 289:
            processWriteInt(0x120000, request.m_value, 1);
            break;
        case 313:
            trace.info(textSetHbRegioncode);
            processWriteInt(0x11000f, request.m_value, 1);
            break;
        case 316:
            processWriteInt(0x110013, request.m_value, 1);
            break;
        case 291:
            processWriteInt(0x120002, request.m_value, 1);
            break;
        case 292:
            processWriteInt(0x120003, request.m_value, 1);
            break;
        case 290:
        case 293:
            processWriteString(request.m_key, request.m_text, 1);
            break;
        case 304:
            processWriteInt(0x130002, request.m_value, 1);
            break;
        case 315:
            processWriteInt(0x11000d, request.m_value, 1);
            break;
        case 312:
            processWriteInt(0x11000e, request.m_value, 1);
            break;
        case 302:
            processWriteInt(0x130000, request.m_value, 1);
            break;
        case 303:
            processWriteInt(0x130001, request.m_value, 1);
            break;
        case 305:
            if (int((request.m_key >= 0x140000 && request.m_key <= 0x14001a) || request.m_key == 0x14002c ||
                    request.m_key == 0x14002d || request.m_key == 0x14002e || request.m_key == 0x140028 ||
                    request.m_key == 0x140032 || request.m_key == 0x140025)) {
                processWriteInt(request.m_key, request.m_value, 1);
            } else if (int((request.m_key >= 0x140020 && request.m_key <= 0x140021) || request.m_key == 0x140030 ||
                    request.m_key == 0x140023 || request.m_key == 0x140027 || request.m_key == 0x140029 ||
                    request.m_key == 0x140031 || request.m_key == 0x14002b)) {
                processWriteBuffer(request.m_key, request.m_data, 1);
            } else {
                trace.warning(textSetDatasetWrong);
            }
            break;
        case 271:
            processWriteBuffer(request.m_key, request.m_data, 1);
            break;
        case 20:
            trace.info(textGetCodingActiveNavDb);
            processReadInt(0x100000, 1);
            break;
        case 21:
            processReadInt(0x100002, 1);
            break;
        case 23:
            processReadInt(0x100004, 1);
            break;
        case 24:
            processReadInt(0x100006, 1);
            break;
        case 22:
            processReadInt(0x100008, 1);
            break;
        case 29:
            processReadInt(0x100060, 1);
            break;
        case 30:
            processReadInt(0x100062, 1);
            break;
        case 10:
            processReadString(0x11000a, 1);
            break;
        case 6:
            processReadString(0x110006, 1);
            break;
        case 34:
            processReadString(0x120001, 1);
            break;
        case 37:
            processReadString(0x120004, 1);
            break;
        case 25:
        case 26:
        case 27:
        case 28:
            processReadInt(request.m_key, 1);
            break;
        case 64:
            processReadBuffer(0x110012, 1);
            break;
        case 49:
            if (int((request.m_key >= 0x140000 && request.m_key <= 0x14001a) || request.m_key == 0x14002c ||
                    request.m_key == 0x14002d || request.m_key == 0x14002e || request.m_key == 0x140028 ||
                    request.m_key == 0x140032 || request.m_key == 0x140025)) {
                processReadInt(request.m_key, 1);
            } else if (int((request.m_key >= 0x140020 && request.m_key <= 0x140021) || request.m_key == 0x140030 ||
                    request.m_key == 0x140022 || request.m_key == 0x140023 || request.m_key == 0x140026 ||
                    request.m_key == 0x140027 || request.m_key == 0x140029 || request.m_key == 0x140031 ||
                    request.m_key == 0x14002a || request.m_key == 0x14002f || request.m_key == 0x14002b)) {
                processReadBuffer(request.m_key, 1);
            } else {
                trace.warning(textGetDatasetWrong, request.m_key);
            }
            break;
        case 7:
        case 8:
        case 15:
            processReadBuffer(request.m_key, 1);
            break;
        case 3:
            processReadString(request.m_key, 1);
            break;
        case 33:
            processReadInt(0x120000, 1);
            break;
        case 35:
            processReadInt(0x120002, 1);
            break;
        case 36:
            processReadInt(0x120003, 1);
            break;
        case 46:
            processReadInt(0x130000, 1);
            break;
        case 47:
            processReadInt(0x130001, 1);
            break;
        case 48:
            processReadInt(0x130002, 1);
            break;
        case 59:
            processReadInt(0x11000d, 1);
            break;
        case 56:
            processReadInt(0x11000e, 1);
            break;
        case 57:
            trace.info(textGetHbRegioncode);
            processReadInt(0x11000f, 1);
            break;
        case 60:
            processReadInt(0x110013, 1);
            break;
        case 31:
            processReadInt(0x110001, 1);
            break;
        default:
            trace.warning(textUnknown, request.m_key, request.m_id);
            startTimer(QUEUE_TIMER, 100);
            break;
        }
        m_queue.remove(0, 0);
    }
}
