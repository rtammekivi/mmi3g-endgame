#include "gf_priv.h"

int iod_msg(int fd, struct _io_msg *msg, int len, void *reply, int rlen, int type)
{
    int rc;

    msg->type = _IO_MSG;
    msg->subtype = type;
    msg->mgrid = _IOMGR_DISPLAY;
    msg->combine_len = len;
    if ((rc = MsgSend_r(fd, msg, len, reply, rlen)) < 0)
        rc = GF_ERR_IODISPLAY;
    return rc;
}

int iod_register(gf_dev_t gdev, char **dll, char **options, char **hooks)
{
    iod_msg_t msg;
    iod_reply_t reply;
    int nmapped = 0;
    int prot = PROT_READ | PROT_WRITE;
    iod_region_t *region;
    int fd;
    int err;
    int i;

    msg.reg.version = IOD_REGISTER_VERSION;
    msg.reg.owner = __tls()->owner;
    if ((err = iod_msg(gdev->fd, &msg.hdr, sizeof msg.reg, &reply, sizeof reply.reg, IOD_REGISTER)) != GF_ERR_OK)
        return err;

    gdev->nregions = reply.reg.nregions;
    gdev->adapter.pci_vendor_id = reply.reg.pci_vendor_id;
    gdev->adapter.pci_device_id = reply.reg.pci_device_id;
    gdev->adapter.pci_index = reply.reg.pci_index;
    gdev->need_io_privity = reply.reg.need_io_privity;

    if ((gdev->regions = calloc(1, gdev->nregions * sizeof(iod_region_t) + reply.reg.strsize)) == NULL) {
        err = GF_ERR_MEM;
        goto fail;
    }
    *dll = (char *)(gdev->regions + gdev->nregions);
    err = iod_msg(gdev->fd, &msg.hdr, sizeof msg.hdr, *dll, reply.reg.strsize, IOD_GET_STRINGS);
    *options = *dll + strlen(*dll) + 1;
    *hooks = *options + strlen(*options) + 1;
    if (err != GF_ERR_OK)
        goto fail;

    for (i = 0, region = gdev->regions; i < gdev->nregions; i++) {
        if ((fd = shm_open(reply.reg.regions[i].name, O_RDWR, 0)) == -1)
            goto fail_shm;
        region->size = lseek(fd, 0, SEEK_END);
        if (reply.reg.regions[i].flags & IOD_REGION_NOCACHE)
            prot |= PROT_NOCACHE;
        region->ptr = mmap(NULL, region->size, prot, MAP_SHARED, fd, 0);
        close(fd);
        if (region->ptr == MAP_FAILED)
            goto fail_shm;
        region++;
        nmapped++;
    }
    return GF_ERR_OK;

fail_shm:
    err = GF_ERR_SHMEM;
fail:
    for (i = 0, region = gdev->regions; i < nmapped; i++, region++)
        munmap(region->ptr, region->size);
    free(gdev->regions);
    iod_msg(gdev->fd, &msg.hdr, sizeof msg.hdr, NULL, 0, IOD_UNREGISTER);
    return err;
}

void iod_unregister(gf_dev_t gdev)
{
    iod_msg_t msg;
    iod_region_t *region;
    int i;

    for (i = 0, region = gdev->regions; i < gdev->nregions; i++, region++)
        munmap(region->ptr, region->size);
    free(gdev->regions);
    iod_msg(gdev->fd, &msg.hdr, sizeof msg.hdr, NULL, 0, IOD_UNREGISTER);
}

int iod_query(int fd, unsigned *ndisplays)
{
    iod_msg_t msg;
    iod_reply_t reply;
    int err;

    if ((err = iod_msg(fd, &msg.hdr, sizeof msg.hdr, &reply, sizeof reply.query, IOD_QUERY)) == GF_ERR_OK)
        *ndisplays = reply.query.ndisplays;
    return err;
}

int iod_wait_idle(int fd)
{
    iod_msg_t msg;

    return iod_msg(fd, &msg.hdr, sizeof msg.hdr, NULL, 0, IOD_WAIT_IDLE);
}

int iod_vcap_update(int fd, int index, gf_vcap_state_t *state, int wait_idle)
{
    iod_msg_t msg;

    msg.vcap.index = index;
    msg.vcap.wait_idle = wait_idle;
    msg.vcap.state = *state;
    return iod_msg(fd, &msg.hdr, sizeof msg.vcap, NULL, 0, IOD_VCAP_UPDATE);
}

int iod_mem_info(int fd, unsigned *total, unsigned *free)
{
    iod_msg_t msg;
    iod_reply_t reply;
    int err;

    if ((err = iod_msg(fd, &msg.hdr, sizeof msg.hdr, &reply, sizeof reply.meminfo, IOD_MEM_INFO)) == GF_ERR_OK) {
        *total = reply.meminfo.total;
        *free = reply.meminfo.free;
    }
    return err;
}
