#include "usbPowerMonitor.h"

void oc_monitor(void)
{
    uint32_t ohci1 = 0;
    uint32_t ohci2 = 0;
    uint32_t ehci = 0;
    int count = 10;
    IOFUNC_OCB_T *ocb = NULL;
    int overcurrent = 0;
    int err = 0;

    if (!registers_mapped)
        map_registers();
    switch (num_rootports) {
    case 1:
        for (;;) {
            ohci1 = in32(ohci1_port);
            ehci = in32(ehci_port);
            dbg_slogf(USBPM_SLOG_CODE, _SLOG_INFO, 4, "%s: Physical:0x%08x  Virtual:0x%08x  Value:0x%08x\n",
                      __progname, ohci1_base + OHCI_PORT_STATUS, ohci1_port, ohci1);
            dbg_slogf(USBPM_SLOG_CODE, _SLOG_INFO, 4, "%s: Physical:0x%08x  Virtual:0x%08x  Value:0x%08x\n",
                      __progname, ehci_base + EHCI_PORT_STATUS, ehci_port, ehci);
            if ((ohci1 >> 19) & 1 || ehci & 0x20) {
                dbg_slogf(USBPM_SLOG_CODE, _SLOG_CRITICAL, 1, "%s: Overcurrent on USB OHCI-1 / EHCI port!\n",
                          __progname);
                overcurrent = 1;
                TAILQ_FOREACH(ocb, &dev_attr.ocbs, link) {
                    if (ocb->status.overcurrent == 0) {
                        if ((err = pthread_mutex_lock(&ocb->mutex)) != 0) {
                            dbg_slogf(USBPM_SLOG_CODE, _SLOG_CRITICAL, 1,
                                      "%s: oc_monitor(2): mutex lock failed %d <%s>", __progname, err,
                                      strerror(err));
                        } else {
                            ocb->status.port = 0;
                            ocb->status.reserved = 0;
                            ocb->status.overcurrent = 1;
                            if ((err = pthread_cond_signal(&ocb->cond)) != 0)
                                dbg_slogf(USBPM_SLOG_CODE, _SLOG_CRITICAL, 1,
                                          "%s: oc_monitor(2):pthread_cond_signal() failed %d <%s>", __progname,
                                          err, strerror(err));
                            if ((err = pthread_mutex_unlock(&ocb->mutex)) != 0)
                                dbg_slogf(USBPM_SLOG_CODE, _SLOG_CRITICAL, 1,
                                          "%s: oc_monitor(2): mutex unlock failed %d <%s>", __progname, err,
                                          strerror(err));
                        }
                    }
                }
                dbg_slogf(USBPM_SLOG_CODE, _SLOG_CRITICAL, 1, "%s: Resetting overcurrent condition!\n", __progname);
                out32(ohci1_port, 0x80100);
                out32(ehci_port, 0x1020);
                dbg_slogf(USBPM_SLOG_CODE, _SLOG_CRITICAL, 1, "%s: USB ports reenabled and power restored!\n",
                          __progname);
                count--;
                if (count == 0) {
                    count = 10;
                    dbg_slogf(USBPM_SLOG_CODE, _SLOG_CRITICAL, 4, "%s: USB port disabled for %d seconds!\n",
                              __progname, switch_off_interval);
                    sleep(switch_off_interval);
                }
            } else if (overcurrent && (overcurrent ? --overcurrent : overcurrent) == 0) {
                count = 10;
                TAILQ_FOREACH(ocb, &dev_attr.ocbs, link) {
                    if ((err = pthread_mutex_lock(&ocb->mutex)) != 0) {
                        dbg_slogf(USBPM_SLOG_CODE, _SLOG_CRITICAL, 1, "%s: oc_monitor(2): mutex lock failed %d <%s>",
                                  __progname, err, strerror(err));
                    } else {
                        ocb->status.port = 0;
                        ocb->status.reserved = 0;
                        ocb->status.overcurrent = 0;
                        if ((err = pthread_cond_signal(&ocb->cond)) != 0)
                            dbg_slogf(USBPM_SLOG_CODE, _SLOG_CRITICAL, 1,
                                      "%s: oc_monitor(2):pthread_cond_signal() failed %d <%s>", __progname, err,
                                      strerror(err));
                        if ((err = pthread_mutex_unlock(&ocb->mutex)) != 0)
                            dbg_slogf(USBPM_SLOG_CODE, _SLOG_CRITICAL, 1,
                                      "%s: oc_monitor(2): mutex unlock failed %d <%s>", __progname, err,
                                      strerror(err));
                    }
                }
            }
            sleep(poll_interval);
        }
    case 2:
        for (;;) {
            ohci1 = in32(ohci1_port);
            ohci2 = in32(ohci2_port);
            ehci = in32(ehci_port);
            dbg_slogf(USBPM_SLOG_CODE, _SLOG_INFO, 4, "%s: Physical:0x%08x  Virtual:0x%08x  Value:0x%08x\n",
                      __progname, ohci1_base + OHCI_PORT_STATUS, ohci1_port, ohci1);
            dbg_slogf(USBPM_SLOG_CODE, _SLOG_INFO, 4, "%s: Physical:0x%08x  Virtual:0x%08x  Value:0x%08x\n",
                      __progname, ohci2_base + OHCI_PORT_STATUS, ohci2_port, ohci2);
            dbg_slogf(USBPM_SLOG_CODE, _SLOG_INFO, 4, "%s: Physical:0x%08x  Virtual:0x%08x  Value:0x%08x\n",
                      __progname, ehci_base + EHCI_PORT_STATUS, ehci_port, ehci);
            if ((ohci1 >> 19) & 1 || (ohci2 >> 19) & 1 || ehci & 0x20) {
                dbg_slogf(USBPM_SLOG_CODE, _SLOG_INFO, 1,
                          "%s : Overcurrent detcted on USB OHCI-1 / OHCI-2 / EHCI port! \n", __progname);
                overcurrent = 1;
                TAILQ_FOREACH(ocb, &dev_attr.ocbs, link) {
                    if (ocb->status.overcurrent == 0) {
                        if ((err = pthread_mutex_lock(&ocb->mutex)) != 0) {
                            dbg_slogf(USBPM_SLOG_CODE, _SLOG_CRITICAL, 1,
                                      "%s: oc_monitor(2): mutex lock failed %d <%s>", __progname, err,
                                      strerror(err));
                        } else {
                            ocb->status.port = 0;
                            ocb->status.reserved = 0;
                            ocb->status.overcurrent = 1;
                            if ((err = pthread_cond_signal(&ocb->cond)) != 0)
                                dbg_slogf(USBPM_SLOG_CODE, _SLOG_CRITICAL, 1,
                                          "%s: oc_monitor(2):pthread_cond_signal() failed %d <%s>", __progname,
                                          err, strerror(err));
                            if ((err = pthread_mutex_unlock(&ocb->mutex)) != 0)
                                dbg_slogf(USBPM_SLOG_CODE, _SLOG_CRITICAL, 1,
                                          "%s: oc_monitor(2): mutex unlock failed %d <%s>", __progname, err,
                                          strerror(err));
                        }
                    }
                }
                dbg_slogf(USBPM_SLOG_CODE, _SLOG_CRITICAL, 1, "%s: Resetting overcurrent condition!\n", __progname);
                out32(ohci1_port, 0x80100);
                out32(ohci2_port, 0x80100);
                out32(ehci_port, 0x1020);
                dbg_slogf(USBPM_SLOG_CODE, _SLOG_CRITICAL, 1, "%s: USB ports reenabled and power restored!\n",
                          __progname);
                count--;
                if (count == 0) {
                    count = 10;
                    dbg_slogf(USBPM_SLOG_CODE, _SLOG_CRITICAL, 4, "%s: USB port disabled for %d seconds!\n",
                              __progname, switch_off_interval);
                    sleep(switch_off_interval);
                }
            } else if (overcurrent && (overcurrent ? --overcurrent : overcurrent) == 0) {
                count = 10;
                TAILQ_FOREACH(ocb, &dev_attr.ocbs, link) {
                    if ((err = pthread_mutex_lock(&ocb->mutex)) != 0) {
                        dbg_slogf(USBPM_SLOG_CODE, _SLOG_CRITICAL, 1, "%s: oc_monitor(2): mutex lock failed %d <%s>",
                                  __progname, err, strerror(err));
                    } else {
                        ocb->status.port = 0;
                        ocb->status.reserved = 0;
                        ocb->status.overcurrent = 0;
                        if ((err = pthread_cond_signal(&ocb->cond)) != 0)
                            dbg_slogf(USBPM_SLOG_CODE, _SLOG_CRITICAL, 1,
                                      "%s: oc_monitor(2):pthread_cond_signal() failed %d <%s>", __progname, err,
                                      strerror(err));
                        if ((err = pthread_mutex_unlock(&ocb->mutex)) != 0)
                            dbg_slogf(USBPM_SLOG_CODE, _SLOG_CRITICAL, 1,
                                      "%s: oc_monitor(2): mutex unlock failed %d <%s>", __progname, err,
                                      strerror(err));
                    }
                }
            }
            sleep(poll_interval);
        }
    default:
        dbg_slogf(USBPM_SLOG_CODE, _SLOG_CRITICAL, 1, "%s : Invalid 'num_rootports' command line parameter!\n",
                  __progname);
        unmap_registers();
        break;
    }
}
