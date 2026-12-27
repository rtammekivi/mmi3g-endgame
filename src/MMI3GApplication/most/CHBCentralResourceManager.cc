/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN12CGRPMJobListC1Ev=0x09033e24 _ZN12CPointerListD2Ev=0x0805f374 _ZN15CDescriptorListC1Ev=0x09046860 _ZN8CGRPMJobD1Ev=0x09045d0c _ZN13CQueueTriggerC1Ei=0x0904ad2c _ZN13CQueueTriggerD1Ev=0x0904ad48 _ZN19CRPMRequestResourceC1EP8CGRPMJobi=0x0904c5a8 _ZN19CRPMReleaseResourceC1EP8CGRPMJobi=0x0904c778 _ZN12CRPMJobErrorC1EP8CGRPMJob=0x0904cb64 _ZN16CSyncSinkRequestC1EtjjRK12CChannelListh=0x09036ff4 _ZN12CChannelListC1ERKS_=0x08085a24 _ZN12CChannelListD1Ev=0x0808588c _ZTV25CHBCentralResourceManager=0x099833ec _ZTV17CResourceRegistry=0x0998349c _ZTV20CSourceManagerClient=0x099834c4 _ZTV17CResourceRequests=0x099834d0 _ZTV19CRPMTimeoutListener=0x099834f8 _ZN20CQueueTriggerHandlerC2Ev=0x09042840 _ZN25CHBCentralResourceManagerC1EPKci=0x09047204 _ZN9CJobIndexC1Ev=0x09046fcc _ZN14CRPMEventQueueC1Ev=0x09046ec0 _ZN19CResourceManagerMapC1Ev=0x090471ec _ZN10CJobIdListC1Ev=0x08073e7c _ZN16CRPMTimerManagerC1EP19CRPMTimeoutListener=0x0904aff8 */
#include "CHBCentralResourceManager.h"
#include "CSyncSinkRequest.h"
#include "CGSyncSinkSRM.h"

extern const CHBTraceInfo managerInfo __asm__("d_09d7da9c");
extern const char managerFile[] __asm__("d_09983504");
extern const char notifyInternalText[] __asm__("d_09983524");
extern const char noRequesterText[] __asm__("d_09983570");
extern const char notReadyText[] __asm__("d_09983598");
extern const char nullManagerText[] __asm__("d_099835e8");
extern const char nothingKnownText[] __asm__("d_09983610");
extern const char validText[] __asm__("d_09983650");
extern const char notValidText[] __asm__("d_09983678");
extern const char validNullText[] __asm__("d_099836a0");
extern const char subJobCountText[] __asm__("d_099836bc");
extern const char subJobWaitingText[] __asm__("d_099836f0");
extern const char trueText[] __asm__("d_09983720");
extern const char falseText[] __asm__("d_09983728");
extern const char subJobResultText[] __asm__("d_09983730");
extern const char timeoutText[] __asm__("d_0998375c");
extern const char timeoutUnknownText[] __asm__("d_0998377c");
extern const char alreadyKnownText[] __asm__("d_099837a0");
extern const char registerNullText[] __asm__("d_099837d8");
extern const char pushText[] __asm__("d_09983800");
extern const char releaseAppText[] __asm__("d_0998384c");
extern const char releaseAllText[] __asm__("d_0998388c");
extern const char unregisterNothingText[] __asm__("d_099838bc");
extern const char unregisterUnknownText[] __asm__("d_099838fc");
extern const char unregisterNullText[] __asm__("d_09983938");
extern const char changeOwnerText[] __asm__("d_09983958");
extern const char changeOwnerTablesText[] __asm__("d_099839a0");
extern const char changeOwnerManagerText[] __asm__("d_099839f0");
extern const char changeOwnerNullText[] __asm__("d_09983a1c");
extern const char queryManagerText[] __asm__("d_09983aec");
extern const char allocatedText[] __asm__("d_09983b18");
extern const char allocatedSizeText[] __asm__("d_09983b30");
extern const char allocatedManagerText[] __asm__("d_09983b50");
extern const char releaseText[] __asm__("d_09983bdc");
extern const char cancelTimerText[] __asm__("d_09983c04");
extern const char releasePushText[] __asm__("d_09983c34");
extern const char resetText[] __asm__("d_09983c50");
extern const char resetJobsText[] __asm__("d_09983c80");
extern const char killText[] __asm__("d_09983cc0");
extern const char killStateText[] __asm__("d_09983ce0");
extern const char killChildrenText[] __asm__("d_09983d08");
extern const char killNullText[] __asm__("d_09983d5c");
extern const char readyText[] __asm__("d_09983d80");
extern const char readyNullText[] __asm__("d_09983da0");
extern const char defaultText[] __asm__("d_09983dd0");
extern const char reservedText[] __asm__("d_09983df4");
extern const char jobSubJobsText[] __asm__("d_09983e30");
extern const char jobRequestsText[] __asm__("d_09983e60");
extern const char requestsQueuedText[] __asm__("d_09983e9c");
extern const char requestsFailedText[] __asm__("d_09983ed0");
extern const char modifiedRequesterText[] __asm__("d_09983f10");
extern const char sizeErrorText[] __asm__("d_09983f38");
extern const char noManagerText[] __asm__("d_09983f5c");
extern const char revokingText[] __asm__("d_09983f90");
extern const char releaseRootText[] __asm__("d_09983fb0");
extern const char notEmptyText[] __asm__("d_09983fdc");
extern const char setRevokingText[] __asm__("d_09984040");
extern const char rootTableText[] __asm__("d_09984088");
extern const char rootManagerText[] __asm__("d_099840c0");
extern const char alreadyReleasedText[] __asm__("d_099840f0");
extern const char noTableText[] __asm__("d_0998413c");
extern const char quantityText[] __asm__("d_099841c0");
extern const char deallocTableText[] __asm__("d_099841f8");
extern const char deallocManagerText[] __asm__("d_09984220");
extern const char deallocNullText[] __asm__("d_09984244");
extern const char faultyText[] __asm__("d_0998426c");
extern const char faultyManagerText[] __asm__("d_0998428c");
extern const char allocText[] __asm__("d_099842b4");
extern const char allocParentText[] __asm__("d_099842d4");
extern const char allocManagerText[] __asm__("d_09984304");
extern const char allocNullText[] __asm__("d_09984324");
extern const char relText[] __asm__("d_0998434c");
extern const char relStateText[] __asm__("d_0998437c");
extern const char relTableText[] __asm__("d_099843b8");
extern const char relFailedText[] __asm__("d_099843e8");
extern const char relVictimText[] __asm__("d_09984410");
extern const char relNullText[] __asm__("d_0998444c");
extern const char requestFailedText[] __asm__("d_09984470");
extern const char requestJobText[] __asm__("d_09984498");
extern const char requestInvalidText[] __asm__("d_099844d4");
extern const char requestNullText[] __asm__("d_0998451c");
extern const char insertText[] __asm__("d_0998453c");
extern const char failedText[] __asm__("d_09984560");
extern const char transferText[] __asm__("d_099845b0");
extern const char queueText[] __asm__("d_09984604");
extern const char eventText[] __asm__("d_09984628");
extern const char waitingStateText[] __asm__("d_09983a4c");
extern const char waitingManagerText[] __asm__("d_09983a9c");
extern const char waitingNullText[] __asm__("d_09983ac0");

void CHBCentralResourceManager::notifyApplication(CGRPMJob *job, int error)
{
    CHBTrace trace(&managerInfo);
    if (job) {
        if (job->application() == invalidApplication) {
            trace.info(notifyInternalText);
        } else {
            if (m_requester)
                m_requester->sendJobStateStatus(job->id(), job->application(), job->state(), error);
            else
                trace.error(noRequesterText);
        }
    }
}

void CHBCentralResourceManager::processJobError(CGRPMJob *job)
{
    if (job) {
        releaseResource(job->root()->id(), 0);
        notifyApplication(job->root(), 1);
    }
}

static inline int isReady(int state)
{
    return state == 5 || state == 8;
}

void CHBCentralResourceManager::triggerManager(CSyncResourceManager *manager, CGRPMJob *job)
{
    CHBTrace trace(&managerInfo);
    int valid = job && manager;
    if (valid) {
        int state = job->state();
        if (isReady(state) || state == 9)
            manager->trigger();
        else
            trace.error(notReadyText, job->id());
    } else {
        trace.error(nullManagerText);
    }
}

int CHBCentralResourceManager::isValidJob(CGRPMJob *job)
{
    int valid = 0;
    CHBTrace trace(&managerInfo);
    if (job) {
        if (!m_jobs.count()) {
            trace.info(nothingKnownText);
        } else if (m_jobs.indexOf((CGRPMJob *)job) != -1) {
            valid = 1;
            trace.info(validText, job->id());
        } else {
            trace.info(notValidText);
        }
    } else {
        trace.error(validNullText);
    }
    return valid;
}

int CHBCentralResourceManager::subJobsAllocated(CGRPMJob *job, int *waiting)
{
    CHBTrace trace(&managerInfo);
    int allocated = 1;
    if (job) {
        int i = 0;
        CGRPMJobList &jobs = job->jobs();
        if (waiting)
            *waiting = 0;
        trace.info(subJobCountText, job->id(), jobs.count());
        if (jobs.count()) {
            for (; i < jobs.count() && allocated; i++) {
                int state = jobs.at(i)->state();
                if (state != 6) {
                    trace.info(subJobWaitingText, jobs.at(i)->id());
                    allocated = 0;
                    if (waiting) {
                        int pending = state == 2 || state == 4;
                        if (pending)
                            *waiting = 1;
                    }
                }
            }
        }
        trace.info(subJobResultText, job->id(), allocated ? trueText : falseText);
    }
    return allocated;
}

CGRPMJob *CHBCentralResourceManager::findSubJob(CGRPMJob *job, int state)
{
    if (job) {
        CGRPMJobList &jobs = job->jobs();
        if (job->state() == state)
            return job;
        for (int i = 0; i < jobs.count(); i++) {
            CGRPMJob *found = findSubJob(jobs.at(i), state);
            if (found)
                return found;
        }
    }
    return 0;
}

CGRPMJob *CHBCentralResourceManager::findJob(int id)
{
    CGRPMJob *job = 0;
    for (int i = 0; i < m_jobs.count(); i++) {
        if (id == m_jobs.at(i)->id())
            job = m_jobs.at(i);
    }
    return job;
}

void CHBCentralResourceManager::onTimeout(int id)
{
    CHBTrace trace(&managerInfo);
    if (findJob(id)) {
        trace.info(timeoutText, id);
        releaseResource(id, 0);
    } else {
        trace.info(timeoutUnknownText, id);
    }
}

void CHBCentralResourceManager::registerJob(CGRPMJob *job)
{
    CHBTrace trace(&managerInfo);
    if (job) {
        if (!m_jobs.isEmpty()) {
            if (m_jobs.indexOf((CGRPMJob *)job) == -1)
                m_jobs.pushUnique(job);
            else
                trace.warning(alreadyKnownText, job->id());
        } else {
            m_jobs.pushUnique(job);
        }
    } else {
        trace.warning(registerNullText);
    }
}

CHBCentralResourceManager::CHBCentralResourceManager(const char *name, int timeout)
    : m_timeout(timeout), m_priorities(0), m_requester(0), m_timers(this)
{
    attach();
}

void CHBCentralResourceManager::setPriorityManager(CPriorityManager *priorities)
{
    if (priorities) {
        m_priorities = priorities;
        CQueueTrigger trigger(0);
        createTriggerMessage(&trigger)->post();
    }
}

void CHBCentralResourceManager::postEvent(CRPMEvent *event)
{
    CHBTrace trace(&managerInfo);
    trace.info(pushText, event ? event->jobId() : 0xffff);
    m_queue.push(event);
    CQueueTrigger trigger(0);
    createTriggerMessage(&trigger)->post();
}

void CHBCentralResourceManager::createSubRequest(CResourceDescriptorBase *source, unsigned short application, CGRPMJob *parent, CGRPMJob *principal)
{
    CGRPMJob *job;
    if (principal) {
        job = CGRPMJob::createShadowedSubJob(source, application, parent->isWaitable(), parent, principal);
    } else {
        CResourceDescriptorBase *sink = createSink(source->type());
        job = CGRPMJob::createSubJob(source, sink, application, parent->isWaitable(), parent);
    }
    registerJob(job);
    postEvent(new CRPMRequestResource(job, 1));
}

void CHBCentralResourceManager::processReleaseAll(unsigned short application)
{
    CHBTrace trace(&managerInfo);
    if (invalidApplication != application) {
        trace.info(releaseAppText, application);
        for (int i = 0; i < m_index.count(); i++) {
            if (m_index.at(i).job && application == m_index.at(i).job->application())
                releaseJob(m_index.at(i).job, 0);
        }
    } else {
        trace.info(releaseAllText);
        releaseAllJobs();
    }
}

void CHBCentralResourceManager::jobFailed(CGRPMJob *job)
{
    if (job)
        postEvent(new CRPMJobError(job));
}

void CHBCentralResourceManager::unregisterJob(CGRPMJob *job)
{
    CHBTrace trace(&managerInfo);
    if (job) {
        if (!m_jobs.count()) {
            trace.warning(unregisterNothingText);
        } else {
            int index = m_jobs.indexOf((CGRPMJob *)job);
            if (index != -1)
                m_jobs.remove(index, index);
            else
                trace.warning(unregisterUnknownText);
        }
    } else {
        trace.error(unregisterNullText);
    }
}

void CHBCentralResourceManager::changeOwner(CGRPMJob *job, unsigned short application)
{
    CHBTrace trace(&managerInfo);
    if (job) {
        CGRPMJobList changed;
        if (job->application() != application) {
            trace.info(changeOwnerText, job->application(), application, job->id());
            CSyncResourceManager *manager = managerFor(job->source()->type());
            if (manager) {
                CJobTable *table = manager->jobTable(job);
                if (table && m_priorities)
                    table->changeJobOwner(job, application, m_priorities, changed);
                else
                    trace.warning(changeOwnerTablesText, table, m_priorities);
            } else {
                trace.info(changeOwnerManagerText);
            }
        }
        CGRPMJobList &jobs = job->jobs();
        for (int i = 0; i < jobs.count(); i++)
            changeOwner(jobs.at(i), application);
    } else {
        trace.info(changeOwnerNullText);
    }
}

void CHBCentralResourceManager::handleWaitingJob(CGRPMJob *job, CGRPMJobList &changed)
{
    CHBTrace trace(&managerInfo);
    if (job) {
        int isReady = 1;
        CGRPMJob *parent = job->parent();
        while (parent) {
            CSyncResourceManager *manager = managerFor(parent->source()->type());
            if (manager) {
                CJobTable *table = manager->jobTable(parent);
                if (!table) {
                    hbAssertFailed(1383, managerFile);
                } else {
                    switch (parent->state()) {
                    case 4:
                        isReady = 0;
                        parent = parent->root();
                        break;
                    case 3:
                        table->setJobState(parent, 4, changed);
                        break;
                    case 5:
                    case 6:
                    case 7:
                    case 10:
                        table->setJobState(parent, 9, changed);
                        isReady = 0;
                        triggerManager(manager, parent);
                        break;
                    case 0:
                    case 1:
                    case 2:
                    case 8:
                    case 9:
                    case 11:
                    case 12:
                        isReady = 0;
                        break;
                    default:
                        trace.error(waitingStateText);
                        break;
                    }
                }
            } else
                trace.error(waitingManagerText);
            parent = parent->parent();
        }
        if (isReady)
            notifyApplication(job->root(), 0);
        if (job->state() == 2) {
            CGRPMJobList &jobs = job->jobs();
            for (int i = 0; i < jobs.count(); i++)
                releaseJob(jobs.at(i), 0);
        }
    } else
        trace.error(waitingNullText);
}

CGRPMJob *CHBCentralResourceManager::jobForQuery(CResourceDescriptorBase *source, unsigned short application)
{
    CHBTrace trace(&managerInfo);
    CSyncResourceManager *manager = managerFor(source->type());
    CGRPMJob *job = 0;
    if (manager)
        job = manager->jobForQuery(source, application);
    else
        trace.warning(queryManagerText);
    return job;
}

int CHBCentralResourceManager::allocatedJobs(int type, CSyncSinkRequestList &list)
{
    CHBTrace trace(&managerInfo);
    trace.info(allocatedText);
    int result = 0;
    if (managerFor(type)) {
        result = 1;
        int i = 0;
        trace.info(allocatedSizeText, m_jobs.count());
        for (; m_jobs.count() > i; i++) {
            CGRPMJob *job = m_jobs.at(i);
            if (type == job->source()->type() && (job->state() == 6 || job->state() == 7)) {
                list.push(new CSyncSinkRequest(job->application(),
                    ((CSyncSinkResourceDescriptor *)job->source())->sourceKey(),
                    ((CSyncSinkResourceDescriptor *)job->source())->key(),
                    CChannelList(((CSyncSinkChannels *)job->sink())->channels()),
                    ((CSyncSinkChannels *)job->sink())->delay()));
            }
        }
    } else {
        trace.info(allocatedManagerText);
    }
    return result;
}

void CHBCentralResourceManager::releaseResource(int id, int wait)
{
    int i = 0;
    CHBTrace trace(&managerInfo);
    trace.info(releaseText, id, wait);
    while (i < m_released.count() && m_released[i] != id)
        i++;
    if (m_released.count() == i) {
        int index = m_index.indexOf(id);
        if (index != -1) {
            CGRPMJob *job = m_index.at(index).job;
            if (job) {
                trace.info(cancelTimerText, job->id());
                m_timers.stop(job->id());
                postEvent(new CRPMReleaseResource(job, wait));
                trace.info(releasePushText);
                m_released.append(job->id());
            }
        }
    }
}

void CHBCentralResourceManager::processReset()
{
    int i = 0;
    CHBTrace trace(&managerInfo);
    trace.info(resetText);
    for (; i < m_managers.count(); i++)
        m_managers.at(i).manager->reset();
    trace.info(resetJobsText);
    for (int removed = 0; removed < m_index.count();) {
        CGRPMJob *job = m_index.at(0).job;
        m_index.remove(0, 0);
        if (isValidJob(job)) {
            unregisterJob(job);
            delete job;
        }
    }
}

void CHBCentralResourceManager::killJob(CGRPMJob *job)
{
    CHBTrace trace(&managerInfo);
    if (job) {
        trace.info(killText, job->id());
        CGRPMJob *parent = job->parent();
        if (!job->jobs().count()) {
            if (parent) {
                if (isValidJob(parent)) {
                    job->removeFromParent();
                    if (!parent->jobs().count() && !parent->state())
                        killJob(parent);
                }
            } else {
                trace.info(killStateText, job->id());
                notifyApplication(job, 0);
                forgetJob(job->id());
            }
            if (isValidJob(job)) {
                unregisterJob(job);
                delete job;
            }
        } else {
            trace.error(killChildrenText, job->id());
        }
    } else {
        trace.error(killNullText);
    }
}

void CHBCentralResourceManager::handleJobReadyForDelete(CGRPMJob *job)
{
    CHBTrace trace(&managerInfo);
    trace.info(readyText);
    if (job) {
        if (job->state())
            hbAssertFailed(1051, managerFile);
        if (job->root() != job && job->root()->state())
            releaseJob(job->root(), 0);
        if (!job->jobs().count()) {
            killJob(job);
        } else {
            CGRPMJobList &jobs = job->jobs();
            for (int i = 0; i < jobs.count(); i++)
                releaseJob(jobs.at(i), 0);
        }
    } else {
        trace.error(readyNullText);
    }
}

void CHBCentralResourceManager::processModifiedJobs(CGRPMJobList &changed, CJobTable *table, int quantityChanged)
{
    CHBTrace trace(&managerInfo);
    if (table) {
        if (changed.count()) {
            CGRPMJobList next;
            CDescriptorList requests;
            int i;
            CSyncResourceManager *manager = 0;
            for (i = 0; i < changed.count(); i++) {
                CGRPMJob *job = changed.at(i);
                int state = job->state();
                int index = next.indexOf((CGRPMJob *)job);
                if (index != -1)
                    next.remove(index, index);
                switch (state) {
                case 0:
                    if (job->isPrincipal()) {
                        trace.info(defaultText, job->id());
                        job->promoteShadow(0);
                        job->detachFromPrincipal();
                    }
                    if (findJob(job->id()))
                        forgetJob(job->id());
                    else if (!job->parent())
                        hbAssertFailed(1159, managerFile);
                    handleJobReadyForDelete(job);
                    break;
                case 2:
                    handleWaitingJob(job, next);
                    break;
                case 3:
                    trace.info(reservedText, job->id(), job->isShadow());
                    trace.info(jobSubJobsText, job->id(), job->jobs().count());
                    manager = managerFor(job->source()->type());
                    if (manager) {
                        if (!job->jobs().count() && !job->isShadow()) {
                            requests.resize(0, (CResourceDescriptorBase *)0);
                            int count = manager->subRequests(job, requests);
                            trace.info(jobRequestsText, job->id(), count, requests.count());
                            if (count != -1) {
                                while (requests.count()) {
                                    CResourceDescriptorBase *&first = requests.at(0);
                                    CGRPMJob *principal = manager->principalFor(job, first);
                                    if (requests.at(0)) {
                                        CResourceDescriptorBase *request = requests.at(0);
                                        createSubRequest(request, job->application(), job, principal);
                                    }
                                    requests.remove(0, 0);
                                }
                                trace.info(requestsQueuedText);
                            } else {
                                trace.info(requestsFailedText);
                                if (m_requester)
                                    m_requester->sendJobStateStatus(job->id(), job->application(), job->state(), 2);
                                else
                                    trace.error(modifiedRequesterText);
                                manager->jobTable(job)->setJobState(job, 0, next);
                                next.push((CGRPMJob *)job);
                                break;
                            }
                        } else {
                            trace.info(sizeErrorText, job->jobs().count());
                        }
                        int waiting = 0;
                        if (!job->jobs().count() || subJobsAllocated(job, &waiting)) {
                            table->setJobState(job, 5, next);
                            triggerManager(manager, job);
                        }
                        if (waiting) {
                            table->setJobState(job, 4, next);
                            handleWaitingJob(job, next);
                        }
                    } else {
                        trace.warning(noManagerText, job->source()->type());
                    }
                    break;
                case 7: {
                    trace.info(revokingText);
                    CGRPMJob *root = job->root();
                    if (root->state() == 1 || root->state() == 2 || root->state() == 4 || root->state() == 3 || root->state() == 5 || root->state() == 10) {
                        releaseResource(root->id(), root->isWaitable());
                        trace.info(releaseRootText);
                    } else if (root->state() == 6 || root->state() == 7) {
                        manager = managerFor(root->source()->type());
                        CGRPMJobList rest;
                        if (manager) {
                            CJobTable *rootTable = manager->jobTable(root);
                            if (rootTable) {
                                rootTable->setJobState(root, 7, rest);
                                if (rest.count())
                                    trace.error(notEmptyText);
                                trace.info(setRevokingText);
                                notifyApplication(root, 0);
                                m_timers.start(root->id(), m_timeout);
                            } else {
                                trace.error(rootTableText);
                            }
                        } else {
                            trace.error(rootManagerText);
                        }
                    } else {
                        trace.info(alreadyReleasedText);
                    }
                    break;
                }
                case 8:
                case 9:
                    if (!quantityChanged)
                        hbAssertFailed(1322, managerFile);
                    manager = managerFor(job->source()->type());
                    triggerManager(manager, job);
                    break;
                }
            }
            changed.resize(0, (CGRPMJob *)0);
            if (next.count())
                processModifiedJobs(next, table, 0);
        }
    } else {
        trace.error(noTableText);
    }
}

void CHBCentralResourceManager::processQuantityChange(CJobTable *table, unsigned quantity)
{
    CHBTrace trace(&managerInfo);
    if (!table) {
        hbAssertFailed(1085, managerFile);
    } else {
        CGRPMJobList changed;
        trace.info(quantityText, quantity);
        if (table->available() != quantity && table->setTotAvailQuant(quantity, changed))
            processModifiedJobs(changed, table, 1);
    }
}

void CHBCentralResourceManager::processDeallocated(CGRPMJob *job)
{
    CHBTrace trace(&managerInfo);
    CGRPMJobList changed;
    if (job) {
        CSyncResourceManager *manager = managerFor(job->source()->type());
        if (manager) {
            CJobTable *table = manager->jobTable(job);
            if (table) {
                if (job->state() == 11) {
                    table->setJobState(job, 0, changed);
                    changed.push((CGRPMJob *)job);
                    processModifiedJobs(changed, table, 0);
                } else if (job->state() == 12) {
                    if (table->setJobState(job, 2, changed)) {
                        if (job->state() == 2)
                            changed.pushUnique(job);
                        processModifiedJobs(changed, table, 0);
                    }
                }
            } else {
                trace.error(deallocTableText);
            }
        } else {
            trace.error(deallocManagerText);
        }
    } else {
        trace.error(deallocNullText);
    }
}

void CHBCentralResourceManager::processFaultyAllocation(CGRPMJob *job)
{
    CHBTrace trace(&managerInfo);
    CGRPMJobList changed;
    CSyncResourceManager *manager = managerFor(job->source()->type());
    trace.warning(faultyText);
    if (manager) {
        CJobTable *table = manager->jobTable(job);
        if (table) {
            if (table->setJobState(job, 6, changed))
                processModifiedJobs(changed, table, 0);
            releaseJob(job->root(), 0);
        }
    } else {
        trace.error(faultyManagerText);
    }
}

void CHBCentralResourceManager::processAllocated(CGRPMJob *job)
{
    CHBTrace trace(&managerInfo);
    CGRPMJobList changed;
    if (job) {
        trace.info(allocText, job->id());
        CSyncResourceManager *manager = managerFor(job->source()->type());
        if (manager) {
            CJobTable *table = manager->jobTable(job);
            if (table) {
                if (table->setJobState(job, 6, changed))
                    processModifiedJobs(changed, table, 0);
                CGRPMJob *parent = job->parent();
                if (parent) {
                    if (subJobsAllocated(parent, 0)) {
                        manager = managerFor(parent->source()->type());
                        if (manager) {
                            table = manager->jobTable(parent);
                            if (table) {
                                if (parent->state() == 4 || parent->state() == 3) {
                                    int waiting = parent->state() == 4;
                                    if (table->setJobState(parent, 5, changed))
                                        processModifiedJobs(changed, table, 0);
                                    if (parent->isPrincipal() && waiting && parent->activeShadow())
                                        principalWaiting(parent);
                                    else
                                        triggerManager(manager, parent);
                                }
                            } else {
                                hbAssertFailed(910, managerFile);
                            }
                        } else {
                            trace.error(allocParentText);
                        }
                    }
                } else {
                    if (findJob(job->id()))
                        notifyApplication(job, 0);
                }
            }
        } else {
            trace.error(allocManagerText);
        }
    } else {
        trace.error(allocNullText);
    }
}

void CHBCentralResourceManager::processRelease(CGRPMJob *job, int wait)
{
    CHBTrace trace(&managerInfo);
    if (job) {
        trace.info(relText, job->id(), wait);
        CGRPMJobList changed;
        CGRPMJob *victim = job;
        if (isValidJob(job)) {
            if (wait) {
                victim = findSubJob(job, 7);
                if (!victim) {
                    victim = job;
                    wait = 0;
                } else {
                    m_released.remove(job->id());
                }
            }
            CSyncResourceManager *manager = managerFor(victim->source()->type());
            int valid = manager && victim;
            if (valid) {
                CJobTable *table = manager->jobTable(victim);
                if (table) {
                    table->dump();
                    int revoked = 0;
                    if (table->relJob(victim, changed, wait, &revoked))
                        processModifiedJobs(changed, table, 0);
                    if (revoked)
                        triggerManager(manager, victim);
                    if (isValidJob(job)) {
                        if (!job->state())
                            handleJobReadyForDelete(job);
                        else
                            trace.info(relStateText, job->id(), job->state());
                    }
                    table->dump();
                } else {
                    trace.warning(relTableText);
                    if (!job->state())
                        handleJobReadyForDelete(job);
                    else
                        trace.error(relFailedText);
                }
            } else {
                trace.error(relVictimText, victim);
            }
        }
    } else {
        trace.error(relNullText);
    }
}

void CHBCentralResourceManager::processRequest(CGRPMJob *job)
{
    CHBTrace trace(&managerInfo);
    CDescriptorList requests;
    CGRPMJobList changed;
    if (job) {
        CSyncResourceManager *manager = managerFor(job->source()->type());
        if (manager) {
            CJobTable *table = manager->jobTable(job);
            if (table && m_priorities) {
                if (table->insJob(job, m_priorities, changed)) {
                    processModifiedJobs(changed, table, 0);
                } else {
                    trace.error(requestFailedText);
                    if (isValidJob(job)) {
                        trace.error(requestJobText, job->id());
                        releaseJob(job->root(), 0);
                    } else {
                        trace.warning(requestInvalidText);
                    }
                }
            } else {
                CGRPMJob *root = job->root();
                notifyApplication(root, 1);
                int id = root->id();
                releaseResource(id, 0);
            }
        }
    } else {
        trace.error(requestNullText);
    }
}

void CHBCentralResourceManager::insertJob(CGRPMJob *job)
{
    CHBTrace trace(&managerInfo);
    if (job) {
        int id = job->id();
        if (m_index.indexOf(id) == -1) {
            if (!m_index.insert(id, job))
                trace.error(insertText);
        }
    }
}

void CHBCentralResourceManager::processDeallocationFailed(CGRPMJob *job)
{
    CHBTrace trace(&managerInfo);
    if (job) {
        trace.warning(failedText, job->application(), job->id());
        notifyApplication(job->root(), 1);
        job->removeFromParent();
        changeOwner(job, invalidApplication);
        trace.info(transferText, job->id());
        insertJob(job);
        releaseJob(job->root(), 0);
    }
}

void CHBCentralResourceManager::processQueue()
{
    CHBTrace trace(&managerInfo);
    trace.info(queueText, m_queue.count());
    while (m_priorities && m_queue.count()) {
        CRPMEvent *event = nextEvent();
        int type = event->type();
        trace.info(eventText, type);
        CGRPMJob *job;
        switch (type) {
        case RPM_REQUEST_RESOURCE:
            job = findJob(event->jobId());
            if (job)
                processRequest(job);
            break;
        case RPM_RELEASE_RESOURCE:
            job = findJob(event->jobId());
            if (job)
                processRelease(job, ((CRPMReleaseResource *)event)->wait());
            break;
        case RPM_ALLOCATED:
            job = findJob(event->jobId());
            if (job)
                processAllocated(job);
            break;
        case RPM_ALLOCATION_FAULTY:
            job = findJob(event->jobId());
            if (job)
                processFaultyAllocation(job);
            break;
        case RPM_ALLOCATION_FAILED:
            job = findJob(event->jobId());
            if (job)
                processAllocationFailed(job);
            break;
        case RPM_DEALLOCATED:
            job = findJob(event->jobId());
            if (job)
                processDeallocated(job);
            break;
        case RPM_RESET:
            processReset();
            break;
        case RPM_DEALLOCATION_FAILED:
            job = findJob(event->jobId());
            if (job)
                processDeallocationFailed(job);
            break;
        case RPM_QUANTITY_CHANGED:
            processQuantityChange(((CRPMQuantityChanged *)event)->table(), ((CRPMQuantityChanged *)event)->quantity());
            break;
        case RPM_RELEASE_ALL:
            processReleaseAll(event->application());
            break;
        case RPM_JOB_ERROR:
            job = findJob(event->jobId());
            if (job)
                processJobError(job);
            break;
        }
        delete event;
    }
}
