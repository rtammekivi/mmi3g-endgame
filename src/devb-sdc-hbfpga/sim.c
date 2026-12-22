#include <atomic.h>
#include <errno.h>
#include <gulliver.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/neutrino.h>
#include "log.h"
#include "pcidma.h"
#include "sdc_card.h"
#include "sim.h"

#define DCMD_SDC_INFO 0x40601a73
#define DCMD_SDC_SERIAL 0x41000c0b

typedef struct {
    int type;
    uint16_t mid;
    uint16_t oemid;
    uint32_t speed;
    char name[64];
    uint32_t serial;
    uint32_t rev;
    uint32_t write_protect;
} sdc_devinfo_t;

extern sdc_ext_t sdc_ext;

int sdc_detach(void)
{
    if (sdc_ext.hba[0] != NULL)
        sdc_free_hba(sdc_ext.hba[0]);
    return 0;
}

int sdc_poll(hba_t *hba)
{
    sdc_io(hba);
    return 0;
}

int sdc_scsi_reset(hba_t *hba)
{
    simq_scsi_reset(hba->simq);
    xpt_async(1, hba->path, -1, -1, NULL, 0);
    return 1;
}

int sdc_reset_dev(hba_t *hba)
{
    simq_reset_dev(hba->simq);
    xpt_async(0x10, hba->path, -1, -1, NULL, 0);
    return 1;
}

int sdc_rel_simq(hba_t *hba)
{
    simq_rel_simq(hba->simq);
    MsgSendPulse(hba->coid, options.priority, 1, 0);
    return 1;
}

int sdc_term_io(hba_t *hba)
{
    return 4;
}

int sdc_path_inq(hba_t *hba, ccb_path_inq_t *ccb)
{
    sdc_ext_t *ext = hba->sdc->ext;

    ccb->version = 0x25;
    ccb->initiator = 7;
    ccb->inquiry = 0;
    ccb->target_mode = 0;
    ccb->misc = 0;
    ccb->engines = 0;
    ccb->reserved28 = 1;
    ccb->async_flags = 50;
    ccb->vendor_flags[0] = 0x22;
    ccb->vendor_flags[2] = 0x80;
    ccb->vendor_flags[3] = 1;
    if (ext->dma != NULL)
        ccb->vendor_flags[0] |= 4;
    strcpy(ccb->vendor, "QSSL SDC");
    return 1;
}

int sdc_action(hba_t *hba, ccb_t *ccb)
{
    int status;

    if (ccb->target != 0) {
        ccb->status = 0x39;
        return 1;
    }
    if (ccb->flags & 0x560000) {
        ccb->status = 0x11;
        return 1;
    }
    status = 1;
    switch (ccb->function) {
    case 0x00:
        break;
    case 0x01:
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x81:
        status = 0;
        break;
    case 0x80:
        status = 6;
        break;
    case 0x30:
    case 0x31:
        status = 0x3a;
        break;
    case 0x13:
        status = sdc_term_io(hba);
        break;
    case 0x02:
    case 0x05:
    case 0x06:
        status = 6;
        break;
    case 0x04:
        status = sdc_rel_simq(hba);
        break;
    case 0x03:
        status = sdc_path_inq(hba, (ccb_path_inq_t *)ccb);
        break;
    default:
        status = 6;
        break;
    }
    if (status != 0)
        ccb->status = status;
    else {
        ccb->status = status;
        simq_ccb_enqueue(hba->simq, ccb);
        MsgSendPulse(hba->coid, options.priority, 1, 0);
    }
    return 0;
}

void sdc_sense(hba_t *hba, int key, int asc, int ascq)
{
    ccb_t *ccb = hba->sdc->hw.ccb;
    uint8_t *sptr = ccb->sense;

    ccb->status = 4;
    ccb->scsi_status = 2;
    if (sptr != NULL) {
        memset(sptr, 0, 20);
        sptr[0] = 0x70;
        sptr[2] = key;
        sptr[12] = asc;
        sptr[13] = ascq;
        ccb->status |= 0x80;
    } else
        LOG(0, _SLOG_INFO, "%s: sptr==NULL", __FUNCTION__);
}

void sdc_test_unit_ready(hba_t *hba)
{
    sdc_t *sdc = hba->sdc;
    ccb_t *ccb = sdc->hw.ccb;

    if (!(sdc->flags & 2)) {
        sdc_sense(hba, 2, 0x3a, 0);
        return;
    }
    if (sdc->changed & 1) {
        atomic_clr_value(&sdc->changed, 1);
        sdc_sense(hba, 6, 0x28, 0xff);
        return;
    }
    ccb->status = 1;
    ccb->scsi_status = 0;
}

void sdc_inquiry(hba_t *hba)
{
    sdc_t *sdc = hba->sdc;
    ccb_t *ccb = sdc->hw.ccb;
    sdc_inquiry_t *inq = ccb->data;

    memset(inq, 0, 0x60);
    inq->device_type = 0;
    inq->removable = 0;
    inq->version = 1;
    inq->additional_length = 32;
    strcpy(inq->vendor, sdc_vend_id(sdc));
    strcpy(inq->revision, sdc_prod_rev(sdc));
    inq->vendor_specific[0] = sdc_vend_spc(sdc);
    ccb->status = 1;
    ccb->scsi_status = 0;
}

void sdc_start_stop(hba_t *hba)
{
    ccb_t *ccb = hba->sdc->hw.ccb;

    if (ccb->cdb[4] < 2) {
        ccb->status = 1;
        ccb->scsi_status = 0;
    } else
        sdc_sense(hba, 5, 0x24, 0);
}

void sdc_read_capacity(hba_t *hba)
{
    sdc_t *sdc = hba->sdc;
    ccb_t *ccb = sdc->hw.ccb;
    sdc_capacity_t *cap = ccb->data;
    uint32_t last;
    uint32_t size;

    if (!(sdc->flags & 2)) {
        sdc_sense(hba, 2, 0, 0);
        return;
    }
    last = sdc_size(sdc) - 1;
    size = sdc_blk_size(sdc);
    last = ENDIAN_BE32(last);
    size = ENDIAN_BE32(size);
    cap->last_block = last;
    cap->block_size = size;
    ccb->status = 1;
    ccb->scsi_status = 0;
}

void sdc_read_write(hba_t *hba)
{
    sdc_t *sdc = hba->sdc;
    ccb_t *ccb = sdc->hw.ccb;
    int write;
    uint32_t blkno;
    uint32_t len;
    int rc = 0;

    write = ccb->cdb[0] == 0x2a;
    if (!(sdc->flags & 2)) {
        sdc_sense(hba, 2, 0x3a, 0);
        return;
    }
    ccb->status = 1;
    ccb->scsi_status = 0;
    blkno = ENDIAN_BE32(UNALIGNED_RET32(&ccb->cdb[2]));
    len = dx_from_CCB(&sdc->dx, ccb);
    if (len == -1) {
        LOG_ERROR("%s: dx_from_CCB failed", __FUNCTION__);
        sdc_sense(hba, 3, 0, 0);
        return;
    }
    rc = sdc_txf_mr(sdc, blkno, len % 512 ? len / 512 + 1 : len / 512, write);
    if (rc != 0) {
        LOG_ERROR("sdc_read_write: sdc_txf_mr() failed");
        sdc_sense(hba, 3, 0, 0);
    }
}

void sdc_io(hba_t *hba)
{
    sdc_t *sdc = hba->sdc;
    sdc_info_t *info = &sdc->info;
    ccb_t *ccb = sdc->hw.ccb;

    switch (ccb->cdb[0]) {
    case 0x35:
        ccb->status = 1;
        ccb->scsi_status = 0;
        break;
    case 0x00:
        sdc_test_unit_ready(hba);
        break;
    case 0x12:
        sdc_inquiry(hba);
        break;
    case 0x1b:
        sdc_start_stop(hba);
        break;
    case 0x25:
        sdc_read_capacity(hba);
        break;
    case 0x28:
        sdc_read_write(hba);
        break;
    case 0x2a:
        if (info->write_protect) {
            LOG(2, _SLOG_DEBUG1, "%s: write protected! deny SC_WRITE10", __FUNCTION__);
            sdc_sense(hba, 7, 0, 0);
        } else
            sdc_read_write(hba);
        break;
    default:
        sdc_sense(hba, 5, 0x24, 0);
        break;
    }
}

static inline void sdc_devinfo(hba_t *hba, ccb_devctl_t *ccb)
{
    sdc_info_t *info = &hba->sdc->info;
    sdc_devinfo_t *dev = ccb->data;

    memset(dev, 0, ccb->size);
    if (info->type == SDC_CARD_SD || info->type == SDC_CARD_SDHC)
        dev->type = 1;
    else if (info->type == SDC_CARD_MMC || info->type == SDC_CARD_6)
        dev->type = 2;
    else
        dev->type = 0;
    dev->mid = info->mid;
    dev->oemid = info->oemid;
    dev->speed = info->speed;
    strncpy(dev->name, info->name, sizeof(dev->name));
    dev->serial = info->serial;
    dev->rev = info->rev;
    dev->write_protect = info->write_protect != 0;
    ccb->result = 0;
    ccb->status = 1;
}

static inline void sdc_dsn(hba_t *hba, ccb_devctl_t *ccb)
{
    sdc_info_t *info = &hba->sdc->info;
    char *dsn = ccb->data;

    memset(dsn, 0, ccb->size);
    ccb->result = 0;
    snprintf(dsn, ccb->size, "%.2X-%.2X-%.5s-%.2X-%.8X", info->mid, info->oemid, info->name, info->rev, info->serial);
    LOG(0, _SLOG_INFO, "%s: %s", __FUNCTION__, dsn);
    ccb->status = 1;
}

void sdc_start_ccb(hba_t *hba)
{
    sdc_t *sdc = hba->sdc;
    ccb_t *ccb;

    if (sdc->hw.ccb != NULL && !(simq_ccb_state(sdc->hw.ccb, 0xffff) >> 15 & 1))
        return;
    ccb = simq_ccb_dequeue(hba->simq);
    sdc->hw.ccb = ccb;
    if (ccb == NULL)
        return;
    switch (ccb->function) {
    case 0x01:
        sdc_io(hba);
        break;
    case 0x81:
        switch (((ccb_devctl_t *)ccb)->dcmd) {
        case DCMD_SDC_INFO:
            sdc_devinfo(hba, (ccb_devctl_t *)ccb);
            break;
        case DCMD_SDC_SERIAL:
            sdc_dsn(hba, (ccb_devctl_t *)ccb);
            break;
        default:
            ccb->status = 4;
            ccb->scsi_status = 2;
            break;
        }
        break;
    default:
        ccb->status = 4;
        ccb->scsi_status = 2;
        break;
    }
    if (ccb->status != 0) {
        sdc->hw.ccb = NULL;
        simq_post_ccb(hba->simq, ccb);
    }
}

static inline int sdc_init_dma(sdc_t *sdc)
{
    sdc_ext_t *ext = sdc->ext;

    LOG(0, _SLOG_INFO, "DMA channel %d used", options.dma_channel);
    if (ThreadCtl(_NTO_TCTL_IO, 0) == -1) {
        LOG_ERROR("failed to get IO Privity (needed for DMA)");
        return -1;
    }
    if (ext->dma != NULL)
        pciDma_release(ext->dma);
    ext->dma = pciDma_alloc(options.dma_channel);
    if (ext->dma == NULL) {
        LOG_ERROR("could not allocate DMA channel %d [%d]", options.dma_channel, errno);
        pciDma_fini();
        return -1;
    }
    return 0;
}

void *sdc_driver_thread(void *arg)
{
    hba_t *hba = arg;
    sdc_t *sdc = hba->sdc;
    struct _pulse pulse;
    iov_t iov;
    int rcvid;

    LOG(0, _SLOG_INFO, "== driver thread starting ...");
    if (options.dma_channel != -1 && sdc_init_dma(sdc) != 0) {
        LOG_ERROR("DMA channel %d could not be initialized", options.dma_channel);
        return NULL;
    }
    sdc_set_state(&hba->state, 1);
    SETIOV(&iov, &pulse, sizeof(pulse));
    LOG(0, _SLOG_INFO, "== driver thread: entering handler loop ...");
    for (;;) {
        rcvid = MsgReceivev(hba->chid, &iov, 1, NULL);
        if (rcvid == -1) {
            LOG_ERROR("== driver thread: MsgReceive failed [%s]", strerror(errno));
            delay(50);
            continue;
        }
        switch (pulse.code) {
        case 1:
            sdc_start_ccb(hba);
            continue;
        case 3:
            continue;
        case 2:
        case 4:
        case 5:
            LOG(0, _SLOG_DEBUG1, "== driver thread: got 0x%x", pulse.code);
        default:
            if (rcvid != 0)
                MsgReplyv(rcvid, ENOTSUP, &iov, 1);
            break;
        }
    }
}

void sdc_trace(int dir, const char *function, const char *format, ...)
{
    static int indent;
    char buf[1024];
    char *p;
    va_list ap;

    if (dir < 0)
        indent = max(indent + dir, 0);
    p = buf + indent * 2;
    if (indent != 0 && dir == 0)
        p -= 2;
    if (p > buf)
        memset(buf, ' ', p - buf);
    sprintf(p, "%s %s%s", dir > 0 ? "->" : dir < 0 ? "<-" : "--", function, format);
    if (dir > 0)
        indent += dir;
    va_start(ap, format);
    vslogf(_SLOG_SETCODE(20002, 2299), _SLOG_DEBUG2, buf, ap);
    va_end(ap);
}
