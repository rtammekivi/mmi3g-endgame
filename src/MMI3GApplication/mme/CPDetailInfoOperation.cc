/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTraceMacros.h"
#include "CPDetailInfoOperation.h"

extern const CHBTraceInfo traceRequestDetailInfo __asm__("d_09cf88fc");
extern const CHBTraceInfo traceProcessMetadataEvent __asm__("d_09cf88e4");
extern const int allMetadata __asm__("s_095f2ccc");
extern const char sWrongOffset[] __asm__("s_095f2ea0");
extern const char sGotInfo[] __asm__("s_095f2f24");
extern const char sQueued[] __asm__("s_095f2f80");
extern const char sNotQueued[] __asm__("s_095f2f88");
extern const char sIgnored[] __asm__("s_095f2f94");
extern const char sMetadataFailed[] __asm__("s_095f3004");
extern const char sInvalidEntry[] __asm__("s_095f2ce0");
extern const char sPathEmpty[] __asm__("s_095f2d20");
extern const char sPath[] __asm__("s_095f2d7c");
extern const char sRequesting[] __asm__("s_095f2d84");
extern const char sAlreadyRequested[] __asm__("s_095f2dcc");
extern const char sRequestQueued[] __asm__("s_095f2e18");
extern const char sEmpty[] __asm__("s_095f2f20");

enum { TRACE_DEBUG = 64 };
enum { EVENT_METADATA = 0x80000005 };
enum { ERROR_INVALID_ENTRY = 0x80000001 };
enum {
    METADATA_TITLE = 0x1,
    METADATA_ARTIST = 0x2,
    METADATA_ALBUM = 0x4,
    METADATA_GENRE = 0x8,
    METADATA_COMPOSER = 0x10,
    METADATA_RELEASE_DATE = 0x20,
    METADATA_TRACK = 0x40,
    METADATA_DISC = 0x80,
    METADATA_DURATION = 0x100
};

static inline int entryOffset(const unsigned long long &entryID)
{
    return entryID & 0xffffff;
}

static inline const char *requestKind(int isByPath) { return isByPath ? sPath : sEmpty; }

void CPDetailInfoOperation::requestDetailInfo(const unsigned long long &entryID, const int &pathLength,
                                              const CHBString &path, const unsigned long long &mediumID)
{
    CHBTrace trace(&traceRequestDetailInfo);
    if (entryID == 0) {
        TRACE_ERROR(trace, sInvalidEntry);
        m_responses->responseError(ERROR_INVALID_ENTRY);
        return;
    }
    if (pathLength <= 0 || path.length() == 0) {
        TRACE_ERROR(trace, sPathEmpty, entryID, path.c_str());
        m_responses->responseError(ERROR_INVALID_ENTRY);
        return;
    }
    if (m_info.entryId == 0) {
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(sRequesting, entryID, requestKind(1), path.c_str());
        m_isQueued = 0;
        m_info.entryId = entryID;
        m_player->requestMetadata(this, mediumID, path, allMetadata);
    } else if (m_info.entryId == entryID) {
        TRACE_WARNING(trace, sAlreadyRequested, m_info.entryId);
    } else {
        TRACE_INFO(trace, sRequestQueued, entryID, requestKind(1), m_info.entryId);
        m_isQueued = 1;
        m_isQueuedByPath = 1;
        m_queuedEntryID = entryID;
        m_queuedMediumID = mediumID;
        m_queuedPath = path;
    }
}

void CPDetailInfoOperation::processMetadataEvent(const SMetadataEvent &event)
{
    if (event.id != EVENT_METADATA)
        return;
    CHBTrace trace(&traceProcessMetadataEvent);
    int offset;
    if (m_player->metadataError() == 0) {
        offset = entryOffset(m_info.entryId);
        const CMetadataList &metadata = m_player->metadata();
        if (m_isQueued == 0 && (long long)m_info.entryId > 0 && metadata.size() > 0) {
            int track = metadata[0].track;
            if (track == offset + 1)
                TRACE_WARNING(trace, sWrongOffset, metadata[0].track, offset + 1);
            m_info.name = sEmpty;
            m_info.type = 1;
            m_info.displayName = sEmpty;
            m_info.m_20 = 0;
            m_info.m_28 = 0;
            m_info.m_36 = sEmpty;
            m_info.m_40 = sEmpty;
            m_info.m_44 = sEmpty;
            m_info.m_48 = sEmpty;
            m_info.m_52 = sEmpty;
            m_info.m_56 = sEmpty;
            m_info.m_60 = sEmpty;
            m_info.m_64 = 0;
            m_info.m_72 = 0;
            m_info.m_80 = 0;
            m_info.m_88 = 0;
            const CMetadataValueList &values = metadata[0].values;
            for (int i = 0; i < values.size(); i++) {
                switch (values[i].type) {
                case METADATA_TITLE:
                    m_info.name = values[i].text;
                    break;
                case METADATA_ARTIST:
                    m_info.displayName = values[i].text;
                    break;
                case METADATA_ALBUM:
                    m_info.m_40 = values[i].text;
                    break;
                case METADATA_GENRE:
                    m_info.m_36 = values[i].text;
                    break;
                case METADATA_COMPOSER:
                    m_info.m_44 = values[i].text;
                    break;
                case METADATA_RELEASE_DATE:
                    m_info.m_48 = values[i].text;
                    break;
                case METADATA_TRACK:
                    m_info.m_60 = values[i].text;
                    break;
                case METADATA_DISC:
                    m_info.m_52 = values[i].text;
                    break;
                case METADATA_DURATION:
                    m_info.m_64 = values[i].number;
                    break;
                }
            }
            if (trace.isEnabled(TRACE_DEBUG))
                trace.debug(sGotInfo, m_info.entryId, m_info.displayName.c_str(), m_info.m_40.c_str(),
                            m_info.m_36.c_str(), m_info.m_44.c_str());
            m_responses->responseDetailInfo(m_info);
            if (m_listener)
                m_listener->onDetailInfo(m_info);
        } else {
            TRACE_WARNING(trace, sIgnored, m_info.entryId, m_isQueued ? sQueued : sNotQueued, m_info.entryId,
                          metadata.size());
        }
    } else {
        TRACE_ERROR(trace, sMetadataFailed, m_player->metadataError());
    }
    m_info.entryId = 0;
    if (m_isQueued != 0) {
        m_isQueued = 0;
        m_info.entryId = m_queuedEntryID;
        offset = (int)m_queuedEntryID & 0xffffff;
        CPDetailInfoPlayer *player = m_player;
        if (m_isQueuedByPath)
            player->requestMetadata(this, m_queuedMediumID, m_queuedPath, allMetadata);
        else
            player->requestMetadata(this, offset + 1, allMetadata);
    }
}
