/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memset=0x0804b7cc memcpy=0x08049910 __movstrSI12_i4=0x0804d180 _ZN15SotAcdListEntryC1Ev=0x08f3cfd8 _ZN7AcdTrip5startEP13SotNavigation=0x08f3d214 _ZN7AcdTrip7publishEv=0x08f3da24 */
#include "SotNavigation.h"

struct SotAcdSharedMemory {
    char m_0[53832];
    SotAcdMemory m_acd;
};

extern const SotAcdPosition invalidPosition __asm__("d_0943586c");
extern int isChunkReadingDone __asm__("d_09a5c2b8");
extern int lastMessageState __asm__("d_09a5c2bc");
extern int lastUpdateStatus __asm__("d_09a5c2c0");
extern char isPositionSet __asm__("d_09d6fbd0");
extern char isLastPositionSet __asm__("d_09d6fbd8");
extern SotAcdPosition currentPosition __asm__("d_09d6fbe0");
extern SotAcdPosition lastPosition __asm__("d_09d6fbec");

extern const char s_loaded[] __asm__("s_09925ce0");
extern const char s_initialised[] __asm__("s_09925d00");
extern const char s_noMemory[] __asm__("s_09925d20");
extern const char s_newDisc[] __asm__("s_09925d9c");
extern const char s_startReload[] __asm__("s_09925dc0");
extern const char s_resuming[] __asm__("s_09925dd4");
extern const char s_finishReload[] __asm__("s_09925e08");
extern const char s_interrupted[] __asm__("s_09925e40");
extern const char s_externalReload[] __asm__("s_09925e60");
extern const char s_messageState[] __asm__("s_09925e80");
extern const char s_likeChunks[] __asm__("s_09925ea8");
extern const char s_needChunks[] __asm__("s_09925ee0");
extern const char s_likeList[] __asm__("s_09925f18");
extern const char s_needList[] __asm__("s_09925f60");
extern const char s_updateStatus[] __asm__("s_09925fa8");

extern "C" void *memcpy(void *to, const void *from, unsigned int size);
int getSharedRegion(int id, SotAcdSharedMemory **region, unsigned int *size) __asm__("FUN_08e82a30");
int updateStatus(int index) __asm__("FUN_08eb2664");
int startState(AcdTrip *trip, SotNavigation *navigation) __asm__("FUN_08f3dc70");

int AcdTrip::start(SotNavigation *navigation)
{
    SotAcdSharedMemory *shared;
    unsigned int size;
    int state = startState(this, navigation);
    m_warning.m_entry.m_file = 0xff;
    m_warning.m_distance = -1;
    m_lastWarning.m_file = 0xff;
    switch (state) {
    case 0: {
        getSharedRegion(13, &shared, &size);
        SotAcdMemory *memory = &shared->m_acd;
        m_list.load((SotAcdListMemory *)memory);
        m_config.load(memory);
        m_reader.load(memory);
        sotTrace(&sotDebug, s_loaded);
        m_list.trace(1);
        break;
    }
    case 7: {
        getSharedRegion(13, &shared, &size);
        memset(shared, 0, size);
        SotAcdMemory *memory = &shared->m_acd;
        m_list.init((SotAcdListMemory *)memory);
        m_config.init(memory);
        m_reader.init(memory);
        sotTrace(&sotDebug, s_initialised);
        m_list.trace(1);
        state = 0;
        break;
    }
    default:
        sotTrace(&sotError, s_noMemory);
        break;
    }
    return state;
}

void AcdTrip::startReload(const SotAcdPosition *position)
{
    if (m_config.isInserted()) {
        switch (m_reader.state()) {
        case SotAcdCDRead::Finished:
        case SotAcdCDRead::Failed:
            m_reader.restart();
        case SotAcdCDRead::Idle:
        case SotAcdCDRead::NoDisc:
            if (m_config.isNew()) {
                sotTrace(&sotDebug, s_newDisc);
                m_list.clear();
                m_config.clearNew();
            }
            sotTrace(&sotDebug, s_startReload);
            m_list.setPosition(position);
            m_reader.startReload(position);
            m_reader.setComplete(0);
            break;
        }
    }
}

void AcdTrip::readChunks()
{
    SotAcdChunkData data;
    while (m_reader.read(&data) == SotAcdCDRead::ChunkReady && !insertChunk(&data))
        ;
    if (m_reader.state() == SotAcdCDRead::Finished) {
        if (!m_reader.m_isInterrupted)
            m_reader.setComplete(1);
        else
            sotTrace(&sotDebug, s_resuming);
        m_reader.m_isInterrupted = 0;
        if (isChunkReadingDone) {
            sotTrace(&sotDebug, s_finishReload, m_list.count(), m_list.listDistance());
            isChunkReadingDone = 0;
        }
    } else {
        isChunkReadingDone = 1;
    }
    m_config.update();
    if (m_config.isForeignCd()) {
        m_reader.m_isInterrupted = m_reader.isComplete() ^ 1;
        if (m_reader.m_isInterrupted)
            sotTrace(&sotDebug, s_interrupted);
        sotTrace(&sotDebug, s_externalReload);
        m_reader.startExternal();
        return;
    }
    if (m_message.m_state > 2 && m_config.isReady()
        && (m_config.isNew() || !m_reader.isComplete() || m_reader.reloadReason())) {
        m_reader.setReloadReason(0);
        startReload(&m_message.m_position);
    }
}

void AcdTrip::update()
{
    if (!isPositionSet) {
        currentPosition = invalidPosition;
        isPositionSet = 1;
    }
    SotAcdListEntry entry;
    if (lastMessageState != m_message.m_state) {
        sotTrace(&sotDebug, s_messageState, lastMessageState, m_message.m_state);
        lastMessageState = m_message.m_state;
    }
    currentPosition = m_message.m_position;
    if (lastMessageState > 3)
        m_vectorInfo.update(&m_message.m_segment);
    if (m_vectorInfo.isRestricted() && m_reader.isInside(&currentPosition))
        m_vectorInfo.kind();
    if (!m_config.isReady()) {
        switch (m_reader.setReloadReason(m_reader.needsReload(&currentPosition, 7500))) {
        case 1:
            sotTrace(&sotDebug, s_likeChunks);
            break;
        case 2:
            sotTrace(&sotDebug, s_needChunks);
            break;
        }
    }
    switch (m_list.needsReload(&currentPosition)) {
    case 1:
        sotTrace(&sotDebug, s_likeList, currentPosition.m_x, currentPosition.m_y, m_message.m_heading);
        startReload(&currentPosition);
        break;
    case 2:
        sotTrace(&sotDebug, s_needList, currentPosition.m_x, currentPosition.m_y, m_message.m_heading);
        startReload(&currentPosition);
        break;
    }
}

void AcdTrip::publish()
{
    bool isNew = false;
    if (m_navigation->input()->isRead()) {
        isNew = true;
        memcpy(&m_message, m_navigation->input()->position(), sizeof m_message);
    }
    int status = updateStatus(0);
    if (lastUpdateStatus != status) {
        sotTrace(&sotDebug, s_updateStatus, status);
        lastUpdateStatus = status;
    }
    if (status == 3) {
        if (isNew && m_message.m_state > 2) {
            if (!isLastPositionSet) {
                lastPosition = invalidPosition;
                isLastPositionSet = 1;
            }
            normalisePosition(&m_message.m_position);
            if (m_message.m_position.m_x != lastPosition.m_x || m_message.m_position.m_y != lastPosition.m_y) {
                lastPosition = m_message.m_position;
                update();
            }
        }
        if (!m_reader.isTraced())
            m_reader.trace();
        readChunks();
    }
}
