/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: printf=0x08048fc4 _ZN12CRBDiagIOSub4Impl9onRequestEiiP15CDiagParametersh=0x093b5268 _ZN16CDiagNotifyEntryC1ERKiRKh=0x093b411c _ZN15CDiagParametersC1Ev=0x08fd61bc _ZN15CDiagParametersD1Ev=0x086f1f08 */
#include "CRBDiagIOSub.h"
#include "diagConvert.h"

extern "C" int printf(const char *format, ...);

extern const char textFile[] __asm__("s_09a266e8");
extern const char textCannotClearNotify[] __asm__("s_09a266d4");
extern const char textNotifyNoAsyncSection[] __asm__("s_09a266f8");

enum { EventNotification = 2 };

CDiagNotifyEntry::CDiagNotifyEntry(const int &id, const unsigned char &count) : m_id(id), m_count(count)
{
}

int CRBDiagIOSub::Impl::clearNotify(CRBDiagExecInfo *execInfo, CDiagParameters *values)
{
    int target = scope(values);
    int identifier = id(values);
    CDiagParameters *parameters = 0;
    copyParameters(values, &parameters);
    if (identifier == -1)
        return ResultOutput;
    int index = AnyIndex;
    if (!m_indexed)
        index = subIndex(values);
    if (!CDiagWrapper::instance()->unregisterClient(target, identifier, index, parameters, this, m_isLocal, m_hasStatus))
        printf(textCannotClearNotify);
    m_notifications.remove(identifier);
    for (unsigned char i = 0; i < SectionCount; i++) {
        if (m_events[i] == EventNotification)
            resume(i);
    }
    delete parameters;
    return waitForStatus(execInfo);
}

int CRBDiagIOSub::Impl::notify(CRBDiagExecInfo *execInfo, CDiagParameters *values, int isGet, int isMultiple)
{
    int target = scope(values);
    int index;
    int identifier = id(values);
    CDiagParameters *parameters = 0;
    copyParameters(values, &parameters);
    m_type = type(values);
    int wasRequested = 0;
    if (m_indexed)
        index = AnyIndex;
    else
        index = subIndex(values);
    if (identifier == -1) {
        delete parameters;
        return ResultOutput;
    }
    unsigned short position = m_notifications.find(identifier);
    if (position != CDiagNotifyMap::NotFound) {
        delete parameters;
        return ResultOutput;
    }
    int isNew = CDiagWrapper::instance()->registerClient(target, identifier, index, parameters, this, m_isLocal);
    if (!isNew) {
        wasRequested = 1;
        if (isGet == 1) {
            CDiagParameters *answer;
            get(execInfo, values, &answer, 0);
        }
    }
    unsigned char count;
    if (m_isLocal || (wasRequested |= isGet == 1))
        count = 1;
    else
        count = 2;
    m_notifications.insert(identifier, count);
    if (!enter(execInfo, EventNotification, isMultiple)) {
        diagError(1800, textNotifyNoAsyncSection);
        delete parameters;
        return ResultError;
    }
    m_isAnswered = 0;
    delete parameters;
    return ResultOutput;
}

inline int isDone(int isCounted)
{
    if (isCounted == 1)
        return 1;
    return 0;
}

int CRBDiagIOSub::Impl::onRequest(int scope, int id, CDiagParameters *parameters, unsigned char operation)
{
    if (!m_block)
        return 1;
    m_timer->stop();
    int isCounted = 0;
    CDiagParameters *converted = createParameters(0, 0);
    if (parameters && parameters->isIndexed()) {
        CDiagParameters first;
        first.append(((const CDiagParameters *)parameters)->parameter(0, DIAG_RAW));
        diagUnpack(&first, m_type, &converted);
        delete m_indexed;
        m_indexed = parameters->clone();
    } else
        diagUnpack(parameters, m_type, &converted);
    if (!m_block)
        hbAssertFailed(395, textFile);
    else if (!m_isAnswered) {
        for (unsigned char i = 0; i < SectionCount; i++) {
            CRBDiagExecInfo *execInfo;
            if (operation == 10) {
                if (m_events[i] != EventNotification)
                    continue;
                execInfo = getExecInfo(i);
            } else {
                if (m_events[i] != 1)
                    continue;
                execInfo = resume(i);
            }
            if (execInfo) {
                switch (operation) {
                case 5:
                    continueEvent(FunctionFileSize, execInfo, converted, m_block);
                    break;
                case 6:
                    continueEvent(FunctionFileRead, execInfo, converted, m_block);
                    break;
                case 2:
                    continueEvent(FunctionGet, execInfo, converted, m_block);
                    break;
                case 27:
                    continueEvent(FunctionDenial, execInfo, converted, m_block);
                    break;
                case 10: {
                    unsigned short position = m_notifications.find(id);
                    if (position == CDiagNotifyMap::NotFound) {
                        delete converted;
                        return 1;
                    }
                    unsigned char count = m_notifications.at(position).m_count;
                    if (count <= 1) {
                        CDiagParameters *identifier = createParameters(0, 0);
                        identifier->append((unsigned)id);
                        continueEvent(FunctionGetId, execInfo, identifier, m_block);
                        continueEvent(FunctionGet, execInfo, converted, m_block);
                        delete identifier;
                        isCounted = 1;
                    } else {
                        count--;
                        m_notifications.remove(id);
                        m_notifications.insert(id, count);
                        isCounted = 1;
                    }
                    break;
                }
                default:
                    continueEvent(FunctionStatus, execInfo, converted, m_block);
                    break;
                }
            }
            if (operation != 10)
                leave(i);
        }
    }
    delete converted;
    if (isDone(isCounted))
        return 0;
    return 1;
}
