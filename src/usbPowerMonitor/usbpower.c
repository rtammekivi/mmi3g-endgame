#include "usbPowerMonitor.h"

void ocb_free(IOFUNC_OCB_T *ocb)
{
    if (ocb != NULL) {
        TAILQ_REMOVE(&dev_attr.ocbs, ocb, link);
        if (ocb != NULL) {
            free(ocb);
            ocb = NULL;
        }
        dev_attr.nocbs--;
    }
}

int io_close_ocb(resmgr_context_t *ctp, void *reserved, RESMGR_OCB_T *ocb)
{
    pthread_cond_destroy(&ocb->cond);
    pthread_mutex_destroy(&ocb->mutex);
    return iofunc_close_ocb_default(ctp, reserved, &ocb->hdr);
}

int io_unblock(resmgr_context_t *ctp, io_pulse_t *msg, RESMGR_OCB_T *ocb)
{
    int status;

    if ((status = iofunc_unblock_default(ctp, msg, &ocb->hdr)) != _RESMGR_DEFAULT)
        return status;
    pthread_cond_signal(&ocb->cond);
    return _RESMGR_NOREPLY;
}

int io_devctl(resmgr_context_t *ctp, io_devctl_t *msg, RESMGR_OCB_T *ocb)
{
    int nbytes;
    int status;
    void *data;

    if ((status = iofunc_devctl_default(ctp, msg, &ocb->hdr)) != _RESMGR_DEFAULT)
        return status;
    nbytes = 0;
    status = 0;
    data = _DEVCTL_DATA(msg->i);
    switch ((unsigned)msg->i.dcmd) {
    case DCMD_USB_GET_POWER_STATUS:
        dbg_slogf(USBPM_SLOG_CODE, _SLOG_CRITICAL, 1, "%s: devctl( GET_USB_POWER_STATUS ) received!\n", __progname);
        *(uint32_t *)data = overcurrent_status();
        nbytes = sizeof(int);
        break;
    case DCMD_USB_POWER_ON:
        dbg_slogf(USBPM_SLOG_CODE, _SLOG_CRITICAL, 1, "%s: devctl( POWER_ON_USB ) received!\n", __progname);
        usb_power_on();
        nbytes = 0;
        break;
    case DCMD_USB_POWER_OFF:
        dbg_slogf(USBPM_SLOG_CODE, _SLOG_CRITICAL, 1, "%s: devctl( POWER_OFF_USB ) received!\n", __progname);
        usb_power_off();
        nbytes = 0;
        break;
    case DCMD_USB_OVERCURRENT_DETECT:
        dbg_slogf(USBPM_SLOG_CODE, _SLOG_CRITICAL, 1, "%s: devctl( OVERCURRENT_DETECT ) received!\n", __progname);
        iofunc_attr_unlock(&ocb->hdr.attr->attr);
        pthread_mutex_lock(&ocb->mutex);
        if ((status = pthread_cond_wait(&ocb->cond, &ocb->mutex)) != 0)
            dbg_slogf(USBPM_SLOG_CODE, _SLOG_CRITICAL, 1, "%s: pthread_cond_wait failed: %d - %s\n", __progname,
                      status, strerror(status));
        nbytes = sizeof(struct usb_power_status);
        memset(data, 0, nbytes);
        memcpy(data, &ocb->status, nbytes);
        pthread_mutex_unlock(&ocb->mutex);
        iofunc_attr_lock(&ocb->hdr.attr->attr);
        break;
    default:
        return ENOSYS;
    }
    memset(&msg->o, 0, sizeof(msg->o));
    msg->o.ret_val = status;
    msg->o.nbytes = nbytes;
    SETIOV(ctp->iov, &msg->o, sizeof(msg->o) + nbytes);
    return _RESMGR_NPARTS(1);
}

void usb_power_on(void)
{
    uint32_t ohci1 = 0;
    uint32_t ohci2 = 0;
    uint32_t ehci = 0;

    if (!registers_mapped)
        map_registers();
    ohci1 = in32(ohci1_port);
    ohci2 = in32(ohci2_port);
    ehci = in32(ehci_port);
    ohci1 &= ~0x200;
    ohci1 |= 0x100;
    ohci2 &= ~0x200;
    ohci2 |= 0x100;
    ehci |= 0x1000;
    out32(ohci1_port, ohci1);
    out32(ohci2_port, ohci2);
    out32(ehci_port, ehci);
}

void usb_power_off(void)
{
    uint32_t ohci1 = 0;
    uint32_t ohci2 = 0;
    uint32_t ehci = 0;

    if (!registers_mapped)
        map_registers();
    ohci1 = in32(ohci1_port);
    ohci2 = in32(ohci2_port);
    ehci = in32(ehci_port);
    ohci1 &= ~0x100;
    ohci1 |= 0x200;
    ohci2 &= ~0x100;
    ohci2 |= 0x200;
    ehci &= ~0x1000;
    out32(ohci1_port, ohci1);
    out32(ohci2_port, ohci2);
    out32(ehci_port, ehci);
}

int io_open(resmgr_context_t *ctp, io_open_t *msg, RESMGR_HANDLE_T *handle, void *extra)
{
    return iofunc_open_default(ctp, msg, &handle->attr, extra);
}

IOFUNC_OCB_T *ocb_calloc(resmgr_context_t *ctp, IOFUNC_ATTR_T *attr)
{
    IOFUNC_OCB_T *ocb;
    int err = 0;
    pthread_mutexattr_t mattr;

    if ((ocb = calloc(1, sizeof(*ocb))) == NULL)
        return NULL;
    if ((err = pthread_mutexattr_init(&mattr)) != 0)
        dbg_slogf(USBPM_SLOG_CODE, _SLOG_CRITICAL, 1, "%s: pthread_mutexattr_init:<%s>", __progname, strerror(err));
    if ((err = pthread_mutexattr_settype(&mattr, PTHREAD_MUTEX_ERRORCHECK)) != 0)
        dbg_slogf(USBPM_SLOG_CODE, _SLOG_CRITICAL, 1, "%s: pthread_mutexattr_settype:<%s>", __progname, strerror(err));
    if ((err = pthread_mutex_init(&ocb->mutex, &mattr)) != 0)
        dbg_slogf(USBPM_SLOG_CODE, _SLOG_CRITICAL, 1, "%s: pthread_mutex_init() failed! [%s]\n", __progname,
                  strerror(err));
    if ((err = pthread_cond_init(&ocb->cond, NULL)) != 0)
        dbg_slogf(USBPM_SLOG_CODE, _SLOG_CRITICAL, 1, "%s: pthread_cond_init() failed! [%s]\n", __progname,
                  strerror(err));
    TAILQ_INSERT_TAIL(&attr->ocbs, ocb, link);
    dev_attr.nocbs++;
    return ocb;
}

void pci_dump(struct pci_dev_info *info);

int pci_init(void)
{
    unsigned idx;
    int ret = 0;
    void *hdl;
    int phdl;
    struct pci_dev_info info;
    uint32_t base = 0;

    phdl = pci_attach(0);
    if (phdl == -1) {
        fprintf(stderr, "%s: Unable to initialize PCI\n", __progname);
        return 1;
    }
    memset(&info, 0, sizeof(info));
    idx = 0;
    info.VendorId = 0x1131;
    info.DeviceId = 0x1561;
    hdl = pci_attach_device(NULL, PCI_INIT_ALL | PCI_SEARCH_VENDEV | PCI_SHARE, idx, &info);
    if (hdl == NULL) {
        fprintf(stderr, "%s: Unable to attach to PCI device: %s\n", __progname, strerror(errno));
        ret = 1;
    } else {
        if (verbose > 3)
            pci_dump(&info);
        base = info.CpuBaseAddress[0];
        ohci1_base = base;
        if (verbose > 2)
            printf("OHCI first function address : 0x%08x\n", ohci1_base);
        pci_detach_device(hdl);
        info.DevFunc = (info.DevFunc >> 3) << 3 | 1;
        hdl = pci_attach_device(NULL, PCI_INIT_ALL | PCI_SEARCH_BUSDEV | PCI_SHARE, idx, &info);
        if (hdl == NULL) {
            fprintf(stderr, "%s: Unable to attach to PCI device: %s\n", __progname, strerror(errno));
            ret = 1;
        } else {
            if (verbose > 3)
                pci_dump(&info);
            base = info.CpuBaseAddress[0];
            ohci2_base = base;
            if (verbose > 2)
                printf("OHCI second function address : 0x%08x\n", ohci2_base);
            pci_detach_device(hdl);
            info.DevFunc = (info.DevFunc >> 3) << 3 | 2;
            hdl = pci_attach_device(NULL, PCI_INIT_ALL | PCI_SEARCH_BUSDEV | PCI_SHARE, idx, &info);
            if (hdl == NULL) {
                fprintf(stderr, "%s: Unable to locate adapter: %s\n", __progname, strerror(errno));
                ret = 1;
            } else {
                if (verbose > 3)
                    pci_dump(&info);
                base = info.CpuBaseAddress[0];
                ehci_base = base;
                if (verbose > 2)
                    printf("EHCI function address : 0x%08x\n", ehci_base);
                pci_detach_device(hdl);
            }
        }
    }
    if (phdl != 0)
        pci_detach(phdl);
    return ret;
}

void pci_dump(struct pci_dev_info *info)
{
    if (info != NULL) {
        printf("\nDeviceId            : %x\n", info->DeviceId);
        printf("VendorId              : %x\n", info->VendorId);
        printf("SubsystemId           : %x\n", info->SubsystemId);
        printf("SubsystemVendorId     : %x\n", info->SubsystemVendorId);
        printf("BusNumber             : %x\n", info->BusNumber);
        printf("DevFunc               : %x\n", info->DevFunc);
        printf("Dev Number            : %x\n", info->DevFunc >> 3);
        printf("Function Number       : %x\n", info->DevFunc & 7);
        printf("Revision              : %x\n", info->Revision);
        printf("Class                 : %x\n", info->Class);
        printf("Irq                   : %x\n", info->Irq);
        printf("CpuIoTranslation      : %llx\n", info->CpuIoTranslation);
        printf("CpuMemTranslation     : %llx\n", info->CpuMemTranslation);
        printf("CpuIsaTranslation     : %llx\n", info->CpuIsaTranslation);
        printf("CpuBmstrTranslation   : %llx\n", info->CpuBmstrTranslation);
        printf("PciBaseAddress        : %llx\n", info->PciBaseAddress[0]);
        printf("CpuBaseAddress        : %llx\n", info->CpuBaseAddress[0]);
        printf("PciRom                : %llx\n", info->PciRom);
        printf("CpuRom                : %llx\n", info->CpuRom);
        printf("RomSize               : %x\n", info->RomSize);
    }
}

void map_registers(void)
{
    int len = 4;

    ohci1_port_phys = ohci1_base + OHCI_PORT_STATUS;
    ohci1_port = mmap_device_io(len, ohci1_port_phys);
    ohci2_port_phys = ohci2_base + OHCI_PORT_STATUS;
    ohci2_port = mmap_device_io(len, ohci2_port_phys);
    ehci_port_phys = ehci_base + EHCI_PORT_STATUS;
    ehci_port = mmap_device_io(len, ehci_port_phys);
    if (ohci1_port != 0 && ohci2_port != 0 && ehci_port != 0)
        registers_mapped = 1;
}

void unmap_registers(void)
{
    munmap_device_io(ohci1_port, 4);
    munmap_device_io(ohci2_port, 4);
    munmap_device_io(ehci_port, 4);
    registers_mapped = 0;
}
