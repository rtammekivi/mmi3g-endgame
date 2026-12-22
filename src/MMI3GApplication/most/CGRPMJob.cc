/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CGRPMJobListC1Ev=0x09033e24 _ZN12CPointerListD2Ev=0x0805f374 _ZN8CGRPMJobC1EP23CResourceDescriptorBaseS1_tiP12CGRPMJobListPS_=0x09045534 _ZN8CGRPMJobD1Ev=0x09045d0c _Znwj=0x0807e738 _ZdlPv=0x0807e414 */
#include "CJobTable.h"

extern const CHBTraceInfo jobInfo __asm__("d_09d7da88");
extern int nextJobId __asm__("d_09a5cc5c");
extern const char jobFile[] __asm__("d_09982e6c");
extern const char createdText[] __asm__("d_09982e7c");
extern const char unknownStateText[] __asm__("d_09982f78");
extern const char subJobStateText[] __asm__("d_09983008");
extern const char jobStateText[] __asm__("d_09983058");
extern const char subJobAliveText[] __asm__("d_0998309c");
extern const char destroyedText[] __asm__("d_099830e8");
extern const char createShadowText[] __asm__("d_0998311c");
extern const char principalOfText[] __asm__("d_09983140");
extern const char shadowText[] __asm__("d_09983190");
extern const char shadowsEndText[] __asm__("d_09983198");
extern const char madeShadowText[] __asm__("d_0998319c");
extern const char noPrincipalText[] __asm__("d_099831ec");
extern const char createSubJobText[] __asm__("d_0998324c");
extern const char removeText[] __asm__("d_09983268");
extern const char removedText[] __asm__("d_099832cc");
extern const char noParentText[] __asm__("d_099832f8");
extern const char noShadowsText[] __asm__("d_0998333c");
extern const char principalInvalidText[] __asm__("d_0998338c");
extern const char freeName[] __asm__("s_09982ec8");
extern const char newName[] __asm__("s_09982ed0");
extern const char waitingName[] __asm__("s_09982edc");
extern const char reservedName[] __asm__("s_09982ee4");
extern const char waitingShadowsName[] __asm__("s_09982eec");
extern const char allocateName[] __asm__("s_09982ef8");
extern const char allocatedName[] __asm__("s_09982f04");
extern const char revokedName[] __asm__("s_09982f10");
extern const char deallocateName[] __asm__("s_09982f24");
extern const char deallocateWaitingName[] __asm__("s_09982f34");
extern const char allocatingName[] __asm__("s_09982f48");
extern const char deallocatingName[] __asm__("s_09982f54");
extern const char deallocatingWaitingName[] __asm__("s_09982f64");
extern const char unknownStateName[] __asm__("s_09982eb8");

const char *jobStateName(int state) __asm__("FUN_0904575c");

class CShadowPriorityCompare {
public:
    int compare(CGRPMJob *left, CGRPMJob *right) __asm__("FUN_09045500");
    int isLess(CGRPMJob *left, CGRPMJob *right) { return compare(left, right) < 0; }
};

extern CShadowPriorityCompare shadowPriorityCompare __asm__("d_09d7da84");

int insertPosition(CGRPMJob *job, CGRPMJobList &jobs, CShadowPriorityCompare &compare) __asm__("FUN_09045e4c");

int CShadowPriorityCompare::compare(CGRPMJob *left, CGRPMJob *right)
{
    int result = 0;
    if (left->m_priority < right->m_priority)
        result = 1;
    else if (left->m_priority > right->m_priority)
        result = -1;
    return result;
}

CGRPMJob *CGRPMJob::self()
{
    return this;
}

CGRPMJob::CGRPMJob(CResourceDescriptorBase *source, CResourceDescriptorBase *sink, unsigned short application, int waitable, CGRPMJobList *jobs, CGRPMJob *parent)
    : m_sink(sink), m_jobs(jobs), m_parent(parent), m_id(nextJobId++), m_state(0), m_application(application), m_source(source), m_priority(0), m_waitable(waitable), m_principal(self()), m_shadows(0)
{
    CHBTrace trace(&jobInfo);
    trace.info(createdText, m_id, m_source->type());
}

int CGRPMJob::id() const
{
    return m_id;
}

CResourceDescriptorBase *CGRPMJob::sink() const
{
    return m_sink;
}

int CGRPMJob::state() const
{
    return m_state;
}

CGRPMJob *CGRPMJob::parent() const
{
    return m_parent;
}

CGRPMJob *CGRPMJob::root() const
{
    CGRPMJob *job = (CGRPMJob *)this;
    while (job && job->parent())
        job = job->parent();
    return job;
}

CGRPMJob *CGRPMJob::topJob() const
{
    CGRPMJob *job = (CGRPMJob *)this;
    while (job && job->parent())
        job = job->parent();
    return job;
}

unsigned CGRPMJob::priority() const
{
    if (isShadow() && m_principal)
        return m_principal->priority();
    return topJob()->m_priority;
}

int CJobPriorityCompare::compare(CGRPMJob *left, CGRPMJob *right)
{
    int result = 0;
    if (left->priority() < right->priority())
        result = 1;
    else if (left->priority() > right->priority())
        result = -1;
    return result;
}

unsigned short CGRPMJob::application() const
{
    return topJob()->m_application;
}

CResourceDescriptorBase *CGRPMJob::source() const
{
    return m_source;
}

int CGRPMJob::isWaitable() const
{
    return m_waitable;
}

void CGRPMJob::setPriority(int priority)
{
    m_priority = priority;
}

const char *jobStateName(int state)
{
    switch (state) {
    case 0:
        return freeName;
    case 1:
        return newName;
    case 2:
        return waitingName;
    case 3:
        return reservedName;
    case 4:
        return waitingShadowsName;
    case 5:
        return allocateName;
    case 6:
        return allocatedName;
    case 7:
        return revokedName;
    case 8:
        return deallocateName;
    case 9:
        return deallocateWaitingName;
    case 10:
        return allocatingName;
    case 11:
        return deallocatingName;
    case 12:
        return deallocatingWaitingName;
    default:
        return unknownStateName;
    }
}

CGRPMJobList &CGRPMJob::jobs()
{
    if ((m_jobs == 0) != isShadow())
        hbAssertFailed(462, jobFile);
    if (!m_principal) {
        hbAssertFailed(465, jobFile);
        m_principal = self();
    }
    if (!m_principal->m_jobs) {
        hbAssertFailed(470, jobFile);
        m_principal->m_jobs = new CGRPMJobList;
    }
    return *m_principal->m_jobs;
}

CGRPMJob *CGRPMJob::createJob(CResourceDescriptorBase *source, CResourceDescriptorBase *sink, unsigned short application, int waitable)
{
    CGRPMJobList *jobs = new CGRPMJobList;
    return new CGRPMJob(source, sink, application, waitable, jobs, 0);
}

void CGRPMJob::setState(int state)
{
    CHBTrace trace(&jobInfo);
    if (state) {
    switch (m_state) {
    case 0:
        if (state != 1)
            hbAssertFailed(565, jobFile);
        break;
    case 1: {
        int invalid = state != 2 && state != 3;
        if (invalid)
            hbAssertFailed(569, jobFile);
        break;
    }
    case 2:
        if (state != 3)
            hbAssertFailed(573, jobFile);
        break;
    case 3: {
        int invalid = state != 5 && state != 2 && state != 4;
        if (invalid)
            hbAssertFailed(577, jobFile);
        break;
    }
    case 4: {
        int invalid = state != 1 && state != 2 && state != 3;
        if (invalid)
            hbAssertFailed(581, jobFile);
        break;
    }
    case 5: {
        int invalid = state != 10 && state != 2;
        if (invalid)
            hbAssertFailed(592, jobFile);
        break;
    }
    case 6: {
        int invalid = state != 7 && state != 8 && state != 9;
        if (invalid)
            hbAssertFailed(596, jobFile);
        break;
    }
    case 7: {
        int invalid = state != 8 && state != 9;
        if (invalid)
            hbAssertFailed(600, jobFile);
        break;
    }
    case 8:
        if (state != 11)
            hbAssertFailed(604, jobFile);
        break;
    case 9: {
        int invalid = state != 12 && state != 8;
        if (invalid)
            hbAssertFailed(608, jobFile);
        break;
    }
    case 10: {
        int invalid = state != 6 && state != 9 && state != 5 && state != 8;
        if (invalid)
            hbAssertFailed(612, jobFile);
        break;
    }
    case 11:
        if (state != 8)
            hbAssertFailed(618, jobFile);
        break;
    case 12: {
        int invalid = state != 2 && state != 11 && state != 5 && state != 9;
        if (invalid)
            hbAssertFailed(622, jobFile);
        break;
    }
    default:
        trace.error(unknownStateText);
        break;
    }
    }
    if (m_parent)
        trace.info(subJobStateText, m_id, root()->id(), m_parent->id(), m_priority, jobStateName(m_state), jobStateName(state));
    else
        trace.info(jobStateText, m_id, root()->id(), m_priority, jobStateName(m_state), jobStateName(state));
    m_source->dump();
    if (isPrincipal() && state == 6 && m_shadows) {
        for (int i = 0; i != m_shadows->count(); i++) {
            if (m_shadows->at(i)->state() == 5)
                m_shadows->at(i)->m_state = 6;
        }
    }
    if (isShadow() && state == 6) {
        CGRPMJob *principal = m_principal;
        if (principal && principal->state() == 5)
            principal->m_state = state;
    }
    m_state = state;
}

CGRPMJob *CGRPMJob::activeShadow()
{
    CGRPMJob *active = 0;
    if (m_shadows) {
        for (int i = 0; i != m_shadows->count(); i++) {
            if (m_shadows->at(i)->state() == 10 || m_shadows->at(i)->state() == 6 || m_shadows->at(i)->state() == 7)
                active = m_shadows->at(i);
        }
    }
    return active;
}

int CGRPMJob::shadowPosition(CGRPMJob *job)
{
    int position = 0;
    if (m_shadows) {
        unsigned priority = job->priority();
        while (position != m_shadows->count() && m_shadows->at(position)->priority() > priority)
            position++;
    }
    return position;
}

CGRPMJob::~CGRPMJob()
{
    CHBTrace trace(&jobInfo);
    delete m_source;
    if (m_shadows && isPrincipal()) {
        if (m_shadows->count())
            hbAssertFailed(107, jobFile);
        delete m_shadows;
        m_shadows = 0;
    }
    if (!isShadow())
        delete m_sink;
    if (m_jobs) {
        for (int i = 0; i != m_jobs->count(); i++) {
            int id = m_jobs->at(i)->id();
            trace.error(subJobAliveText, m_id, id);
            delete m_jobs->at(i);
        }
        delete m_jobs;
        m_jobs = 0;
    }
    m_parent = 0;
    trace.info(destroyedText, m_id);
}

int insertPosition(CGRPMJob *job, CGRPMJobList &jobs, CShadowPriorityCompare &compare)
{
    int position = 0;
    int count = jobs.count();
    while (count > 0) {
        int half = count / 2;
        int middle = position + half;
        if (compare.isLess(job, jobs[middle])) {
            position = middle + 1;
            count = count - half - 1;
        } else {
            count = half;
        }
    }
    return position;
}

CGRPMJob *CGRPMJob::createShadowedSubJob(CResourceDescriptorBase *source, unsigned short application, int waitable, CGRPMJob *parent, CGRPMJob *principal)
{
    CGRPMJob *job = 0;
    CHBTrace trace(&jobInfo);
    trace.info(createShadowText);
    if (!principal->isShadow()) {
        job = new CGRPMJob(source, principal->sink(), application, waitable, 0, parent);
        job->m_principal = principal;
        parent->m_jobs->push((CGRPMJob *)job);
        if (job) {
            if (!principal->m_shadows)
                principal->m_shadows = new CGRPMJobList;
            int position = principal->shadowPosition(job);
            principal->m_shadows->insert(position, job);
            trace.info(principalOfText, principal->id());
            for (int i = 0; i != principal->m_shadows->count(); i++)
                trace.info(shadowText, principal->m_shadows->at(i)->id());
            trace.info(shadowsEndText);
            trace.info(madeShadowText, job->id(), principal->id());
        }
    } else {
        trace.error(noPrincipalText);
    }
    return job;
}

CGRPMJob *CGRPMJob::createSubJob(CResourceDescriptorBase *source, CResourceDescriptorBase *sink, unsigned short application, int waitable, CGRPMJob *const parent)
{
    CHBTrace trace(&jobInfo);
    trace.info(createSubJobText);
    CGRPMJobList *jobs = new CGRPMJobList;
    CGRPMJob *job = new CGRPMJob(source, sink, application, waitable, jobs, parent);
    parent->m_jobs->push((CGRPMJob *)job);
    return job;
}

void CGRPMJob::removeFromParent()
{
    int index = 0;
    CHBTrace trace(&jobInfo);
    if (m_parent) {
        trace.info(removeText, m_id, m_parent->id());
        while (index != m_parent->jobs().count() && m_parent->jobs().at(index) != this)
            index++;
        if (index != m_parent->jobs().count()) {
            m_parent->jobs().remove(index, index);
            trace.info(removedText, m_id, m_parent->id());
        }
        m_parent = 0;
    } else {
        trace.info(noParentText);
    }
}

void CGRPMJob::setApplication(unsigned short application, int detach)
{
    if (detach) {
        removeFromParent();
        m_parent = 0;
    }
    m_application = application;
}

void CGRPMJob::detachFromPrincipal()
{
    CHBTrace trace(&jobInfo);
    if (m_principal) {
        if (!m_principal->m_shadows) {
            hbAssertFailed(334, jobFile);
            trace.error(noShadowsText);
        } else {
            int i = 0;
            while (m_principal->m_shadows->count() != i && m_principal->m_shadows->at(i) != this)
                i++;
            if (m_principal->m_shadows->count() != i)
                m_principal->m_shadows->remove(i, i);
        }
    } else {
        hbAssertFailed(332, jobFile);
        trace.error(principalInvalidText);
    }
}

int CGRPMJob::promoteShadow(int sort)
{
    int promoted = 0;
    if (m_shadows && m_shadows->count()) {
        promoted = 1;
        if (sort) {
            CGRPMJobList *sorted = new CGRPMJobList;
            for (int i = m_shadows->count(); i > 0;) {
                i--;
                int position = insertPosition(m_shadows->at(i), *sorted, shadowPriorityCompare);
                sorted->insert(position, m_shadows->at(i));
            }
            if (sorted->count() != m_shadows->count())
                hbAssertFailed(250, jobFile);
            if (m_shadows->at(0)->priority() < m_shadows->at(m_shadows->count() - 1)->priority())
                hbAssertFailed(251, jobFile);
            delete m_shadows;
            m_shadows = sorted;
        }
        m_shadows->at(0)->becomePrincipal();
    }
    return promoted;
}

void CGRPMJob::becomePrincipal()
{
    if (!isShadow())
        hbAssertFailed(269, jobFile);
    if (m_jobs)
        hbAssertFailed(270, jobFile);
    if (!m_principal) {
        hbAssertFailed(272, jobFile);
        return;
    }
    m_shadows = m_principal->m_shadows;
    m_principal->m_shadows = 0;
    m_jobs = m_principal->m_jobs;
    m_principal->m_jobs = 0;
    int position = shadowPosition(m_principal);
    m_shadows->insert(position, m_principal);
    for (int i = 0; i != m_jobs->count(); i++) {
        if (m_jobs->at(i)->m_parent != m_principal)
            hbAssertFailed(299, jobFile);
        m_jobs->at(i)->m_parent = this;
    }
    for (int i = 0; i != m_shadows->count();) {
        m_shadows->at(i)->m_principal = this;
        if (this == m_shadows->at(i)) {
            m_shadows->remove(i, i);
        } else {
            if (!m_shadows->at(i)->isShadow())
                hbAssertFailed(320, jobFile);
            i++;
        }
    }
}
