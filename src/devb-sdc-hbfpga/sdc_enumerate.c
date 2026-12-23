#define OPTIONS_OWNER
#include <atomic.h>
#include <errno.h>
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <sys/neutrino.h>
#include "log.h"
#include "sdc_card.h"
#include "sim.h"

extern sdc_ext_t sdc_ext;
extern sim_entry_t sdc_sim_entry;
static int sdc_last_error;
static int sdc_error_reported;

static inline void sdc_dereg(sdc_ext_t *ext, hba_t *hba)
{
    sdc_t *sdc = hba->sdc;

    atomic_clr_value(&sdc->flags, 2);
    if (pthread_mutex_lock(&ext->cmd_event.mutex) == 0) {
        if (ext->cmd_event.state == 0) {
            ext->cmd_event.state = -1;
            pthread_cond_signal(&ext->cmd_event.cond);
        }
        pthread_mutex_unlock(&ext->cmd_event.mutex);
    }
    pthread_mutex_lock(&ext->dma_mutex);
    while (ext->dma_busy) {
        LOG(0, _SLOG_INFO, "DMA runs - wait for its end");
        pthread_cond_wait(&ext->dma_cond, &ext->dma_mutex);
    }
    LOG(0, _SLOG_INFO, "DMA finished");
    pthread_mutex_unlock(&ext->dma_mutex);
    sdcSetPower(ext->regs, 0);
    LOG(0, _SLOG_INFO, "stat_poll_stats: min:%d max:%d avg:%d", sdc->hw.min_wait, sdc->hw.max_wait,
        sdc->hw.wait_total / sdc->hw.waits);
    LOG(0, _SLOG_INFO, "** sdc_dereg (%p), pathid=%d", hba, hba->path);
    xpt_bus_deregister(hba->path);
    sdc_notify_launcher(hba, 0, NULL);
    if (hba->tid != -1)
        pthread_cancel(hba->tid);
    if (hba->coid != -1)
        ConnectDetach(hba->coid);
    if (hba->chid != -1)
        ChannelDestroy(hba->chid);
    if (hba->simq != NULL)
        simq_dinit(hba->simq);
    sdc_free_hba(hba);
}

static inline int sdc_alloc_hba(unsigned slot, hba_t **out)
{
    hba_t *new;
    sdc_t *sdc;

    *out = NULL;
    new = sim_alloc_hba(sizeof(sdc_t));
    if (new != NULL) {
        sdc = new->sdc;
        sdc->hw.regs = sdc_ext.regs;
        sdc->hw.min_wait = -1;
        sdc->hw.max_wait = 0;
        sdc->hw.waits = 0;
        sdc->hw.wait_total = 0;
        sdc->slot = slot;
        sdc->ext = &sdc_ext;
        dx_init(&sdc->dx, sdc_ext.dma_va, sdc_ext.dma_pa, sdc_ext.dma_size);
        sdc_ext.hba[slot] = new;
        *out = new;
        goto done;
    }
done:
    return *out == NULL;
}

static inline unsigned sdc_slots(void)
{
    return 1;
}

int sdc_enumerate(sdc_ext_t *ext, int async)
{
    uint32_t changed;
    unsigned slot;
    hba_t *hba;
    hba_t *old;
    sdc_t *sdc;
    int present;
    void *card;
    void *data;

    for (slot = 0; slot < sdc_slots(); slot++) {
        present = sdcCardPresent(ext, slot, &changed);
        if (ext->reinit) {
            ext->reinit = 0;
            changed = 1;
        }
        if (async) {
            if (!changed)
                continue;
            old = ext->hba[slot];
            if (old != NULL) {
                sdc_dereg(ext, old);
                present = sdcCardPresent(ext, slot, &changed);
            } else if (sdc_error_reported) {
                sdc_notify_launcher(NULL, 2, sdcErrorStr(sdc_last_error));
                sdc_error_reported = 0;
            }
        }
        if (!present)
            continue;
        if (sdc_alloc_hba(slot, &hba))
            return 1;
        sdc_last_error = sdcIdentification(hba->sdc);
        if (sdc_last_error != 0) {
            card = (void *)sdcCardPresent(ext, slot, NULL);
            if (card != NULL) {
                uint8_t module;
                unsigned shift;

                module = 0;
                if (__builtin_expect(options.id == 0xffffffff, 0))
                    module = 99;
                else
                    for (shift = 0; shift < 32; shift += 4)
                        module += (options.id >> shift) & 0xf;
                if (options.level >= 0)
                    slogf(_SLOG_SETCODE(20002, 2200 + module), options.severity | _SLOG_ERROR,
                        "%s: sdcIdentification error: %s (%d)", __FUNCTION__, sdcErrorStr(sdc_last_error), sdc_last_error);
                sdc_notify_launcher(hba, 3, sdcErrorStr(sdc_last_error));
                sdc_error_reported = 1;
            } else {
                LOG(0, _SLOG_WARNING, "%s: Card has been removed during initialization (%d)", __FUNCTION__, sdc_last_error);
                sdc_last_error = 0;
                hba->path = hba->path;
                sdc_error_reported = 0;
            }
            sdc_free_hba(hba);
            continue;
        }
        sdc = hba->sdc;
        atomic_set_value(&sdc->flags, 2);
        atomic_set_value(&sdc->changed, 1);
        hba->path = xpt_bus_register(&sdc_sim_entry, hba);
        sdc_notify_launcher(hba, async ? 1 : 5, NULL);
        sdc_ext.max_path = max(sdc_ext.max_path, hba->path);
        data = NULL;
        if (async)
            xpt_async(0x20, hba->path, -1, -1, data, 0);
    }
    return 0;
}
