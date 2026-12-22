#define OPTIONS_OWNER
#include <atomic.h>
#include <errno.h>
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/neutrino.h>
#include "log.h"
#include "sdc_card.h"
#include "sim.h"

extern sdc_ext_t sdc_ext;

int driver_priority = 0;
static struct sigevent isr_event;

int sdc_create_thread(pthread_t *tid, void *(*start)(void *), void *arg, int prio)
{
    struct sched_param param;
    pthread_attr_t attr;

    param.sched_priority = prio;
    pthread_attr_init(&attr);
    pthread_attr_setschedpolicy(&attr, SCHED_RR);
    pthread_attr_setschedparam(&attr, &param);
    pthread_attr_setinheritsched(&attr, PTHREAD_EXPLICIT_SCHED);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
    pthread_attr_setstacksize(&attr, 0x2000);
    return pthread_create(tid, &attr, start, arg);
}

void sdc_wait_state(int *state, unsigned value)
{
    pthread_sleepon_lock();
    while (*state < value)
        pthread_sleepon_wait(state);
    pthread_sleepon_unlock();
}

void sdc_set_state(int *state, int value)
{
    pthread_sleepon_lock();
    *state = value;
    pthread_sleepon_broadcast(state);
    pthread_sleepon_unlock();
}

const struct sigevent *sdc_isr(void *area, int id)
{
    InterruptMask(options.irq, id);
    return &isr_event;
}

static inline void sdc_send_event(struct sigevent *event)
{
    MsgSendPulse(event->sigev_coid, event->sigev_priority, event->sigev_code, event->sigev_value.sival_int);
}

void *sdc_isr2(void *arg)
{
    sdc_ext_t *ext = arg;
    sdc_regs_t *regs;
    int id;
    int rc;

    LOG(0, _SLOG_INFO, "== interrupt thread starting ...");
    SIGEV_INTR_INIT(&isr_event);
    id = InterruptAttach(options.irq, sdc_isr, ext, sizeof(*ext), _NTO_INTR_FLAGS_TRK_MSK);
    LOG(0, _SLOG_INFO, "== [DIT] attached IRQ #%d", options.irq);
    sdc_set_state(&ext->state, 1);
    LOG(0, _SLOG_INFO, "== interrupt thread: entering handler loop ...");
    for (;;) {
        InterruptWait(0, NULL);
        regs = ext->regs;
        if (sdcCardDetect(regs)) {
            LOG(0, _SLOG_DEBUG1, "==> CardDetect Interrupt");
            sdc_send_event(&ext->event);
        } else if (sdcCmdRdy(regs)) {
            LOG(5, _SLOG_DEBUG1, "==> CmdRdy Interrupt");
            while ((rc = pthread_mutex_lock(&ext->cmd_event.mutex)) == EAGAIN)
                ;
            if (rc != 0)
                LOG_ERROR("%s: pthread_mutex_lock(): %s", __FUNCTION__, strerror(errno));
            ext->cmd_event.state = 1;
            if (pthread_cond_signal(&ext->cmd_event.cond) != 0)
                LOG_ERROR("%s: pthread_cond_signal(): %s", __FUNCTION__, strerror(errno));
            if (pthread_mutex_unlock(&ext->cmd_event.mutex) != 0)
                LOG_ERROR("%s: pthread_mutex_unlock(): %s", __FUNCTION__, strerror(errno));
        }
        InterruptUnmask(options.irq, id);
    }
}

void *sdc_monitor_thread(void *arg)
{
    sdc_ext_t *ext = arg;
    struct _pulse pulse;
    sdc_regs_t *regs;
    iov_t iov;
    int rcvid;
    int rc;

    LOG(0, _SLOG_INFO, "== monitor thread starting ...");
    sdcCardDetect_Disable(ext->regs);
    sdcDumpRegs(__FUNCTION__, ext->regs);
    sdc_create_thread(NULL, sdc_isr2, ext, options.priority + 1);
    sdc_wait_state(&ext->state, 1);
    rc = ext->state <= 0;
    if (!rc)
        rc = sdc_enumerate(ext, 0);
    sdc_set_state(&ext->state, rc ? -1 : 2);
    if (rc)
        return NULL;
    SETIOV(&iov, &pulse, sizeof(pulse));
    regs = ext->regs;
    sdcCardDetect_Enable(regs);
    LOG(0, _SLOG_INFO, "== [DMT] entering pulse handler loop ...");
    for (;;) {
        rcvid = MsgReceivev(ext->chid, &iov, 1, NULL);
        if (rcvid == -1)
            continue;
        if (pulse.code == 0x7f) {
            LOG(0, _SLOG_DEBUG1, "== monitor thread: got 0x%x", pulse.code);
            if (sdc_enumerate(ext, 1) != 0)
                LOG(0, _SLOG_WARNING, "could not re-enumerate devices after card-changed event");
            sdcCardDetect_Enable(regs);
            LOG(0, _SLOG_DEBUG1, "== monitor thread: done.");
        } else {
            LOG(0, _SLOG_DEBUG1, "== monitor thread: got 0x%x (UNEXPECTED)", pulse.code);
            if (rcvid != 0)
                MsgReplyv(rcvid, ENOTSUP, &iov, 1);
        }
    }
}

int sdc_attach(int arg)
{
    sdc_ext_t *ext = &sdc_ext;
    int rc;

    ext->arg = arg;
    if ((ext->chid = ChannelCreate(_NTO_CHF_DISCONNECT | _NTO_CHF_UNBLOCK)) == -1 ||
        (ext->coid = ConnectAttach(0, 0, ext->chid, _NTO_SIDE_CHANNEL, 0)) == -1) {
        LOG_ERROR("could not create monitor channel/connection: %s", strerror(errno));
        return 1;
    }
    SIGEV_PULSE_INIT(&ext->event, ext->coid, driver_priority, 0x7f, 0);
    pthread_mutex_init(&ext->cmd_event.mutex, NULL);
    pthread_cond_init(&ext->cmd_event.cond, NULL);
    pthread_mutex_init(&ext->dma_mutex, NULL);
    pthread_cond_init(&ext->dma_cond, NULL);
    ext->dma_busy = 0;
    rc = sdc_create_thread(&ext->tid, sdc_monitor_thread, ext, driver_priority);
    if (rc != 0) {
        LOG_ERROR("could not create monitor thread: %s", strerror(rc));
        return 1;
    }
    sdc_wait_state(&ext->state, 2);
    return ext->state < 2;
}

int sdc_sim_init(hba_t *hba)
{
    sdc_t *sdc = hba->sdc;
    int rc;

    if (hba->state != 0)
        return 0;
    if (atomic_set_value(&sdc->flags, 1) & 1)
        return 0;
    if ((hba->chid = ChannelCreate(_NTO_CHF_DISCONNECT | _NTO_CHF_UNBLOCK)) == -1 ||
        (hba->coid = ConnectAttach(0, 0, hba->chid, _NTO_SIDE_CHANNEL, 0)) == -1) {
        LOG_ERROR("could not create driver channel/connection: %s", strerror(errno));
        return 1;
    }
    SIGEV_PULSE_INIT(&sdc->hw.event, hba->coid, options.priority, 2, 0);
    hba->simq = simq_init(hba->coid, hba, 2, 1, 1, 2, 2, 8);
    if (hba->simq == NULL) {
        fprintf(stderr, "simq_init failure\n");
        return 1;
    }
    rc = sdc_create_thread(&hba->tid, sdc_driver_thread, hba, options.priority);
    if (rc != 0) {
        LOG_ERROR("could not create driver thread: %s", strerror(rc));
        return 1;
    }
    sdc_wait_state(&hba->state, 1);
    return hba->state == -1;
}
