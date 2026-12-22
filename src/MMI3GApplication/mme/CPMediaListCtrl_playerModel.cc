/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBVariant64C1Ex=0x08328da4 _ZN12CHBVariant64C1ERK14CHBVariantList=0x08328f10 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 */
#include "CPMediaListCtrl.h"

extern const CHBTraceInfo tracePlayerModel __asm__("d_09cf77c8");
extern const char sInformationError[] __asm__("s_095e7828");
extern const char sParentalLocked[] __asm__("s_095e7860");
extern const char sSelectMsid[] __asm__("s_095e78a8");
extern const char sOtherError[] __asm__("s_095e78e0");
extern const char sPlayEvent[] __asm__("s_095e7918");
extern const char sGetMsidState[] __asm__("s_095e7948");
extern const char sInvalidIndex[] __asm__("s_095e624c");
extern const char sInternalDrive[] __asm__("s_095e60c0");
extern const MediaQueryHandler onMsidSelected __asm__("s_095e78d8");
extern const MediaQueryHandler onMsidStateSelected __asm__("s_095e7960");

const char *errorTypeName(int type) __asm__("FUN_08f73d40");
const char *errorReasonName(int reason) __asm__("FUN_08f73db0");
const char *playEventName(int event) __asm__("FUN_08f75694");

enum { MODEL_VALID = 2, ERROR_INFORMATION = 1 };
enum { PLAY_EVENT_STARTED = 0, PLAY_EVENT_ERROR = 4 };
enum { DRIVE_REGION_LOCKED = 3, DRIVE_PARENTAL_LOCKED = 5 };

void CPMediaListCtrl::onPlayerModel(const SPlayerModelEvent &event)
{
    CHBTrace trace(&tracePlayerModel);
    switch (event.id) {
    case 0x80000000:
    {
        int state = m_player->errorState;
        const int &source = m_player->errorSource;
        const int &reason = m_player->error.id;
        const long long &data = m_player->error.data;
        long long fid = data;
        if (state == MODEL_VALID) {
            if (source == ERROR_INFORMATION) {
                trace.info(sInformationError, fid, errorTypeName(source), errorReasonName(reason));
                switch (reason) {
                case 13:
                case 21:
                case 23:
                    m_lastErrorFid = fid;
                    break;
                case 29:
                    if (!((m_driveFlags >> DRIVE_REGION_LOCKED) & 1)) {
                        CMediumList &media = m_media;
                        if (m_driveIndex >= 0 && m_driveIndex < media.size()) {
                            unsigned flags = m_driveFlags | (1 << DRIVE_REGION_LOCKED);
                            traceFlags(flags, m_driveFlags, sInternalDrive);
                            applyFlags(media[m_driveIndex], flags);
                            m_driveFlags = flags;
                            notify(0xc0000000);
                        }
                    }
                    break;
                case 30:
                    if (!((m_driveFlags >> DRIVE_PARENTAL_LOCKED) & 1)) {
                        CMediumList &media = m_media;
                        if (m_driveIndex >= 0 && m_driveIndex < media.size()) {
                            unsigned flags = m_driveFlags | (1 << DRIVE_PARENTAL_LOCKED);
                            traceFlags(flags, m_driveFlags, sInternalDrive);
                            applyFlags(media[m_driveIndex], flags);
                            m_driveFlags = flags;
                            notify(0xc0000000);
                            trace.info(sParentalLocked);
                        } else {
                            trace.warning(sInvalidIndex);
                        }
                    }
                    break;
                case 20: {
                    CHBString sql(sSelectMsid);
                    CHBVariant64 arguments(fid);
                    m_query.select(onMsidSelected, -1, -1, sql, 0, -1, 0, 0, &arguments, -1);
                    break;
                }
                }
            } else {
                trace.warning(sOtherError, errorTypeName(source), errorReasonName(reason), fid);
            }
        }
        break;
    }
    case 0x80000001:
    {
        int state = m_player->playEventState;
        const int &playEvent = m_player->playEvent.id;
        if (state == MODEL_VALID) {
            switch (playEvent) {
            case PLAY_EVENT_ERROR:
                trace.info(sPlayEvent, playEventName(playEvent), m_lastErrorFid);
                if (m_lastErrorFid != 0) {
                    CHBString sql(sGetMsidState);
                    CHBVariantListBuilder builder(2, 1);
                    builder.append(m_lastErrorFid);
                    builder.append(m_lastErrorFid);
                    CHBVariant64 arguments(builder.list());
                    m_query.select(onMsidStateSelected, -1, -1, sql, 0, -1, 0, 0, &arguments, -1);
                }
                break;
            case PLAY_EVENT_STARTED: {
                const long long &fid = m_player->playEvent.data;
                trace.info(sPlayEvent, playEventName(*(const volatile int *)&playEvent), fid);
                m_lastErrorFid = fid;
                break;
            }
            }
        }
        break;
    }
    }
}
