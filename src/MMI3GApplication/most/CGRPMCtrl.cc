/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CGRPMCtrl18sendJobStateStatusEiiii=0x09041e5c _ZN9CGRPMCtrl12processEventERK10CGRPMEvent=0x09042594 */
#include "CGRPMCtrl.h"

extern const CHBTraceInfo controllerInfo __asm__("d_09d7da18");
extern const char controllerFile[] __asm__("d_09981d8c");
extern const char consumerUnexpectedText[] __asm__("d_09981d38");
extern const char existingJobText[] __asm__("d_09981d5c");
extern const char createdJobText[] __asm__("d_09981da4");
extern const char noJobText[] __asm__("d_09981dd0");
extern const char malformedText[] __asm__("d_09981e0c");
extern const char cannotCreateText[] __asm__("d_09981e40");
extern const char noRequestText[] __asm__("d_09981e6c");
extern const char releaseText[] __asm__("d_09981e98");
extern const char noReleaseText[] __asm__("d_09981ec0");
extern const char releaseAllText[] __asm__("d_09981eec");
extern const char noReleaseAllText[] __asm__("d_09981f08");
extern const char fatalErrorText[] __asm__("d_09981f38");
extern const char notAvailableText[] __asm__("d_09981f78");
extern const char deniedText[] __asm__("d_09981fb8");
extern const char processingText[] __asm__("d_09981ffc");
extern const char waitingText[] __asm__("d_0998203c");
extern const char grantedText[] __asm__("d_09982078");
extern const char revokedText[] __asm__("d_099820b4");
extern const char illegalText[] __asm__("d_099820f0");
extern const char functionText[] __asm__("d_09982130");
extern const char unexpectedText[] __asm__("d_099821b8");
extern const unsigned short invalidApplication __asm__("d_099828ec");

void CGRPMInfoConsumer::processEvent(const CGRPMEvent &event)
{
    CHBTrace trace(&controllerInfo);
    if (event.m_message.m_type == 8)
        m_16->processEvent(event);
    else if (event.m_message.m_type == 12)
        m_16->processConnected(event);
    else if (event.m_message.m_type == 13)
        m_16->processDisconnected(event);
    else
        trace.error(consumerUnexpectedText);
}

void CGRPMCtrl::processRequestResource(const CGRPMEvent &event)
{
    CHBTrace trace(&controllerInfo);
    if (event.m_message.m_type == 8) {
        CGRPMDescriptor *source = m_28->createSource(m_32->type());
        CGRPMDescriptor *sink = m_28->createSink(m_32->type());
        int valid = source != 0 && sink != 0;
        if (valid && m_32->application() != invalidApplication) {
            unsigned size = m_32->descriptor()->m_size;
            if (source->parse(m_32->descriptor()->data(), size)) {
                CSyncJob *job = m_28->findJob(source, m_32->application());
                if (job && (job->state() == 1 || job->state() == 2 || job->state() == 3 || job->state() == 5 || job->state() == 4 || job->state() == 10 || job->state() == 6)) {
                    trace.info(existingJobText, job->id());
                    if (!m_32->setJob(job->id()))
                        hbAssertFailed(183, controllerFile);
                    m_32->setReceiver(event.m_message.m_sender);
                    m_32->send();
                    sendJobStateStatus(job->id(), job->kind(), job->state(), 0);
                    delete source;
                    delete sink;
                } else {
                    job = createJob(source, sink, m_32->application(), m_32->priority());
                    if (job) {
                        int id = job->id();
                        trace.info(createdJobText, id);
                        if (!m_32->setJob(id))
                            hbAssertFailed(212, controllerFile);
                        m_32->setReceiver(event.m_message.m_sender);
                        m_32->send();
                        m_28->submit(job);
                    } else {
                        trace.error(noJobText, m_32->application());
                    }
                }
            } else {
                trace.error(malformedText);
            }
        } else {
            trace.warning(cannotCreateText);
            delete source;
            delete sink;
            m_32->setOpType(6);
            if (m_32->application() == invalidApplication)
                m_32->setData(1);
            else
                m_32->setData(3);
            m_32->setReceiver(event.message().m_sender);
            m_32->send();
        }
    } else {
        hbAssertFailed(160, controllerFile);
        trace.error(noRequestText);
    }
}

void CGRPMCtrl::processReleaseResource(const CGRPMEvent &event)
{
    CHBTrace trace(&controllerInfo);
    const CGRPMMessage &message = event.message();
    if (message.m_type == 8) {
        trace.info(releaseText, m_36->job());
        m_28->release(m_36->job(), m_36->application());
        if (!m_36->setJob(m_36->job()))
            hbAssertFailed(279, controllerFile);
        m_36->setReceiver(message.m_sender);
        m_36->send();
    } else {
        hbAssertFailed(274, controllerFile);
        trace.error(noReleaseText);
    }
}

void CGRPMCtrl::processReleaseAll(const CGRPMEvent &event)
{
    CHBTrace trace(&controllerInfo);
    const CGRPMMessage &message = event.message();
    if (message.m_type == 8) {
        trace.info(releaseAllText);
        m_28->releaseAll(m_40->application());
        if (!m_40->setApplication(m_40->application()))
            hbAssertFailed(300, controllerFile);
        m_40->setReceiver(message.m_sender);
        m_40->send();
    } else {
        hbAssertFailed(294, controllerFile);
        trace.error(noReleaseAllText);
    }
}

void CGRPMCtrl::sendJobStateStatus(int job, int kind, int state, int error)
{
    int status = 5;
    CHBTrace trace(&controllerInfo);
    if (error == 1) {
        trace.warning(fatalErrorText, job);
    } else if (error == 2) {
        status = 7;
        trace.warning(notAvailableText, job);
    } else {
        switch (state) {
        case 0:
            status = 2;
            trace.info(deniedText, job);
            break;
        case 1:
        case 3:
        case 5:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
            status = 0;
            trace.info(processingText, job);
            break;
        case 2:
        case 4:
            status = 3;
            trace.info(waitingText, job);
            break;
        case 6:
            status = 1;
            trace.info(grantedText, job);
            break;
        case 7:
            status = 4;
            trace.info(revokedText, job);
            break;
        default:
            trace.error(illegalText, job);
            job = 0;
            break;
        }
    }
    if (job) {
        if (!m_48->setJob(job))
            hbAssertFailed(446, controllerFile);
        if (!m_48->setKind(kind))
            hbAssertFailed(447, controllerFile);
        if (!m_48->setState(status))
            hbAssertFailed(448, controllerFile);
        m_48->send();
        jobStateSent();
    } else {
        m_32->setOpType(65);
        m_32->setData(1);
        m_32->send();
        trace.warning(functionText);
    }
}

void CGRPMCtrl::processEvent(const CGRPMEvent &event)
{
    CHBTrace trace(&controllerInfo);
    switch (event.m_message.m_functionId) {
    case 0xd80:
        processRequestResource(event);
        break;
    case 0xd81:
        processReleaseResource(event);
        break;
    case 0xd84:
        processReleaseAll(event);
        break;
    case 0xd85:
        processQueryAllocation(event);
        break;
    case 0xd82:
        break;
    default:
        trace.error(unexpectedText);
        break;
    }
}
