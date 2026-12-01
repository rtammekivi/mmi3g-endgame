#include <errno.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

struct s_PrjSpecOcb;
struct s_PrjSpecAttr;
#define IOFUNC_OCB_T struct s_PrjSpecOcb
#define IOFUNC_ATTR_T struct s_PrjSpecAttr
#include <sys/iofunc.h>
#include <sys/dispatch.h>

#include "CAtaDrvUpd.h"
#include "CFlashIt.h"
#include "CHBMediaDrive.h"
#include "CHBMediaDriveVerboseOutput.h"
#include "NDrvUpd.h"
extern "C" {
#include "hbslog.h"
}

struct s_PrjSpecAttr
{
    iofunc_attr_t attr;
    int device;
    int reserved;
};

struct s_PrjSpecOcb
{
    iofunc_ocb_t hdr;
    char *buffer;
    int size;
};

struct SBcaRead
{
    int active;
    int rcvid;
    int nbytes;
    unsigned char data[200];
    short length;
    pthread_t tid;
};

struct SFlashIt
{
    int active;
    int rcvid;
    int nbytes;
    char *fileName;
    pthread_t tid;
};

s_PrjSpecOcb *PrjSpec_ocb_calloc(const resmgr_context_t *ctp, const s_PrjSpecAttr *attr);
void PrjSpec_ocb_free(s_PrjSpecOcb *ocb);
int io_read(resmgr_context_t *ctp, io_read_t *msg, s_PrjSpecOcb *ocb);
int io_write(resmgr_context_t *ctp, io_write_t *msg, s_PrjSpecOcb *ocb);
int io_unblock(const resmgr_context_t *ctp, const _pulse *pulse, const s_PrjSpecOcb *ocb);
void *FlshThread(void *arg);
void *BcaRdThread(void *arg);

char szVersionDate[29] = "'Local Experimantal Version'";
const char *devnames[7] = {"/dev/ddrv/flsh", "/dev/ddrv/cmdd", "/dev/ddrv/updd", "/dev/ddrv/tmpd",
                           "/dev/ddrv/ovtd", "/dev/ddrv/bcad", "/dev/ddrv/state"};
iofunc_funcs_t PrjSpec_ocb_funcs = {_IOFUNC_NFUNCS, (s_PrjSpecOcb * (*)(resmgr_context_t *, s_PrjSpecAttr *))
                                                        PrjSpec_ocb_calloc,
                                    PrjSpec_ocb_free};
iofunc_mount_t PrjSpec_mount = {0, 0, 0, 0, &PrjSpec_ocb_funcs};

int mg_optv;
resmgr_connect_funcs_t connect_funcs;
resmgr_io_funcs_t io_funcs;
dispatch_t *dpp;
resmgr_attr_t rattr;
dispatch_context_t *ctp;
int pathnameID[7];
s_PrjSpecAttr PrjSpecAttrs[7];
CHBMediaDriveVerboseOutput *verboseOutput = &CHBMediaDriveVerboseOutput::getInstance();
int DriveErrorOccured;
CFlashIt Flashit;
CAtaDrvUpd AtaDrvUpd;
SFlashIt sFlshIt;
SBcaRead sBcaRd;

s_PrjSpecOcb *PrjSpec_ocb_calloc(const resmgr_context_t *ctp, const s_PrjSpecAttr *attr)
{
    s_PrjSpecOcb *ocb = (s_PrjSpecOcb *)calloc(1, sizeof(s_PrjSpecOcb));
    if (ocb == 0)
        return 0;
    ocb->hdr.offset = 0;
    ocb->buffer = 0;
    return ocb;
}

void PrjSpec_ocb_free(s_PrjSpecOcb *ocb)
{
    if (ocb->buffer != 0)
        free(ocb->buffer);
    free(ocb);
}

int io_unblock(const resmgr_context_t *ctp, const _pulse *pulse, const s_PrjSpecOcb *ocb)
{
    struct _msg_info info;
    verboseOutput->printF("io_unblock handler called");
    s_PrjSpecAttr *attr = ocb->hdr.attr;
    iofunc_attr_lock((iofunc_attr_t *)attr);
    if (MsgInfo(ctp->rcvid, &info) == -1 || (info.flags & _NTO_MI_UNBLOCK_REQ) == 0) {
        iofunc_attr_unlock((iofunc_attr_t *)attr);
        return _RESMGR_NOREPLY;
    }
    iofunc_attr_unlock((iofunc_attr_t *)attr);
    if (sBcaRd.rcvid == ctp->rcvid && sBcaRd.active != 0) {
        if (pthread_cancel(sBcaRd.tid) == 0) {
            verboseOutput->printF("io_unbl, bca read thread canceled");
            sBcaRd.active = 0;
        } else {
            verboseOutput->printF("io_unbl, bca read thread does not exist ?");
        }
    }
    if (sFlshIt.rcvid == ctp->rcvid && sFlshIt.active != 0) {
        if (pthread_cancel(sFlshIt.tid) == 0) {
            verboseOutput->printF("io_unbl, flash thread canceled");
            if (sFlshIt.fileName != 0) {
                free(sFlshIt.fileName);
                sFlshIt.fileName = 0;
            }
            sFlshIt.active = 0;
        } else {
            verboseOutput->printF("io_unbl, flash thread does not exist ?");
        }
    }
    if ((::ctp == 0) | (pulse == 0))
        return EINVAL;
    return ETIMEDOUT;
}

int options(int argc, char **argv)
{
    char *ataDevice = 0;
    char *updateDevice = 0;
    unsigned short missing = 3;
    int ret = 1;
    int opt;
    mg_optv = 0;
    while (optind < argc) {
        while ((opt = getopt(argc, argv, "A:U:v")) != -1) {
            switch (opt) {
            case 'A':
                if (strncmp(optarg, "/dev/cam", 8) == 0)
                    missing &= 0xfd;
                ataDevice = (char *)malloc(strlen(optarg) + 1);
                strncpy(ataDevice, optarg, strlen(optarg));
                ataDevice[strlen(optarg)] = 0;
                break;
            case 'U':
                if (strncmp(optarg, "/dev/cd", 7) == 0)
                    missing &= 0xfe;
                updateDevice = (char *)malloc(strlen(optarg) + 1);
                strncpy(updateDevice, optarg, strlen(optarg));
                updateDevice[strlen(optarg)] = 0;
                break;
            case 'v':
                mg_optv++;
                break;
            }
        }
    }
    if (missing != 0) {
        if (mg_optv > 0) {
            printf("\n\n%s:  !! WARNING !!\n", "srv-drvflash");
            printf("%s:  No Valide AtapiDevice available...\n", "srv-drvflash");
            printf("%s:  Example Call:\n%s:  ./DriveUpdate -A /dev/cam0/000 -U /dev/cd0 -v\n\n", "srv-drvflash",
                   "srv-drvflash");
        }
    } else {
        verboseOutput->printF("options(): attaching Adev'%s', Udev'%s'", ataDevice, updateDevice);
        ret = AtaDrvUpd.attachAtaDrive(ataDevice, updateDevice);
    }
    if (updateDevice != 0)
        free(updateDevice);
    if (ataDevice != 0)
        free(ataDevice);
    return ret;
}

int main(int argc, char **argv)
{
    if (get_QNX_info("DATE") != 0)
        strncpy(szVersionDate, get_QNX_info("DATE"), 28);
    setvbuf(stdout, 0, _IOLBF, 0);
    sFlshIt.active = 0;
    sFlshIt.rcvid = 0;
    sFlshIt.nbytes = 0;
    sFlshIt.fileName = 0;
    verboseOutput->setUseSLog(true);
    verboseOutput->setEnabled(true);
    verboseOutput->printF("Starting ServiceDriveUpdate [%s]...", szVersionDate);
    verboseOutput->printF("Label: %s QNX: %s Built: %s", get_QNX_info("PLABEL"), get_QNX_info("QNX_LABEL"),
                          szVersionDate);
    if (options(argc, argv) == 1)
        DriveErrorOccured = 1;
    if ((dpp = dispatch_create()) == 0) {
        verboseOutput->printF("ERROR: create disp. struct failed, Terminating DriveUpdate !");
        printf("%s: ERROR: create disp. struct failed, Terminating DriveUpdate !\n", "srv-drvflash");
    } else {
        memset(&rattr, 0, sizeof(rattr));
        iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &connect_funcs, _RESMGR_IO_NFUNCS, &io_funcs);
        io_funcs.read = io_read;
        io_funcs.write = io_write;
        io_funcs.unblock = (int (*)(resmgr_context_t *, io_pulse_t *, s_PrjSpecOcb *))io_unblock;
        int i;
        if (DriveErrorOccured == 0) {
            for (i = 0; i < 7; i++) {
                iofunc_attr_init(&PrjSpecAttrs[i].attr, S_IFCHR | 0666, 0, 0);
                PrjSpecAttrs[i].attr.mount = &PrjSpec_mount;
                PrjSpecAttrs[i].device = i;
                pathnameID[i] = resmgr_attach(dpp, &rattr, devnames[i], _FTYPE_ANY, 0, &connect_funcs, &io_funcs,
                                              &PrjSpecAttrs[i]);
                if (pathnameID[i] == -1) {
                    verboseOutput->printF("ERROR: attach pathname failed, Terminating DriveUpdate !");
                    printf("%s: ERROR: attach pathname failed, Terminating DriveUpdate !\n", "srv-drvflash");
                    return 1;
                }
            }
        } else {
            for (i = 0; i < 2; i++) {
                iofunc_attr_init(&PrjSpecAttrs[i].attr, S_IFCHR | 0666, 0, 0);
                PrjSpecAttrs[i].attr.mount = &PrjSpec_mount;
                PrjSpecAttrs[i].device = i;
                pathnameID[i] = resmgr_attach(dpp, &rattr, devnames[i], _FTYPE_ANY, 0, &connect_funcs, &io_funcs,
                                              &PrjSpecAttrs[i]);
                if (pathnameID[i] == -1) {
                    verboseOutput->printF("ERROR: attach pathname failed, Terminating DriveUpdate !");
                    printf("%s: ERROR: attach pathname failed, Terminating DriveUpdate !\n", "srv-drvflash");
                    return 1;
                }
            }
        }
        ctp = dispatch_context_alloc(dpp);
        while (1) {
            if ((ctp = dispatch_block(ctp)) == 0) {
                verboseOutput->printF("ERROR: disp.block failed, Terminating DriveUpdate !");
                printf("%s: ERROR: disp.block failed, Terminating DriveUpdate !\n", "srv-drvflash");
                break;
            }
            dispatch_handler(ctp);
        }
    }
    return 1;
}

int startBcaRead()
{
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
    if (pthread_create(&sBcaRd.tid, &attr, BcaRdThread, 0) != 0)
        return EIO;
    pthread_setcanceltype(PTHREAD_CANCEL_ASYNCHRONOUS, 0);
    return EOK;
}

int io_read(resmgr_context_t *context, io_read_t *msg, s_PrjSpecOcb *ocb)
{
    int status;
    int nleft;

    int nbytes;
    int *value = NULL;
    bool binary = false;
    int state0;
    int state1;
    int state2;

    if ((status = iofunc_read_verify(context, msg, &ocb->hdr, NULL)) != EOK)
        return status;
    if ((msg->i.xtype & _IO_XTYPE_MASK) != _IO_XTYPE_NONE)
        return ENOSYS;
    int device = ocb->hdr.attr->device;
    if (ocb->buffer == NULL) {
        char *line = (char *)malloc(80);
        char *text = (char *)malloc(260);
        sprintf(text, " ");
        switch (device) {
        case 2:
            binary = true;
            free(line);
            line = NULL;
            free(text);
            value = (int *)malloc(4);
            *value = NDrvUpd::aquireDriveUpdateStateCategory();
            break;
        case 3:
            binary = true;
            free(line);
            line = NULL;
            free(text);
            if (NDrvUpd::aquireDriveTempRdState() <= 0)
                return ENOSYS;
            value = (int *)malloc(4);
            *value = NDrvUpd::aquireDriveTemperature();
            break;
        case 4:
            binary = true;
            free(line);
            line = NULL;
            free(text);
            value = (int *)malloc(4);
            *value = NDrvUpd::aquireDriveOverTempState();
            break;
        case 5:
            if (sBcaRd.active != 0)
                return EBUSY;
            sBcaRd.active = 1;
            sBcaRd.rcvid = context->rcvid;
            sBcaRd.nbytes = msg->i.nbytes;
            if (startBcaRead() == 0)
                return _RESMGR_NOREPLY;
            sBcaRd.rcvid = 0;
            sBcaRd.nbytes = 0;
            sBcaRd.active = 0;
            break;
        case 6:
            sprintf(text, "DriveUpdate ");
            sprintf(line, "[%s]\nDriveStates:\n ", szVersionDate);
            strcat(text, line);
            strcat(text, "Drive Update State         : = ");
            sprintf(line, "0x%X", NDrvUpd::aquireDriveUpdateStateCategory());
            strcat(text, line);
            strcat(text, "\n Drv OcSlots/CurSlt/LdrState: = ");
            state0 = NDrvUpd::aquireAvailableDiscs();
            state0 <<= 8;
            state0 |= NDrvUpd::aquireCurrSlotNum() & 0xff;
            state0 <<= 8;
            state0 |= NDrvUpd::aquireDrvLdrStateBackUp() & 0xff;
            sprintf(line, "0x%0X/", (unsigned char)(state0 >> 16));
            strcat(text, line);
            state1 = NDrvUpd::aquireAvailableDiscs();
            state1 <<= 8;
            state1 |= NDrvUpd::aquireCurrSlotNum() & 0xff;
            state1 <<= 8;
            state1 |= NDrvUpd::aquireDrvLdrStateBackUp() & 0xff;
            sprintf(line, "0x%0X/", (unsigned char)(state1 >> 8));
            strcat(text, line);
            state2 = NDrvUpd::aquireAvailableDiscs();
            state2 <<= 8;
            state2 |= NDrvUpd::aquireCurrSlotNum() & 0xff;
            state2 <<= 8;
            state2 |= NDrvUpd::aquireDrvLdrStateBackUp() & 0xff;
            sprintf(line, "0x%0X", (unsigned char)state2);
            strcat(text, line);
            strcat(text, "\n Drive OverTemperature State: = ");
            sprintf(line, "%d", NDrvUpd::aquireDriveOverTempState());
            strcat(text, line);
            strcat(text, "\n Drive Current Temperature  : = ");
            sprintf(line, "%d", NDrvUpd::aquireDriveTemperature());
            strcat(text, line);
            strcat(text, "\n Validity (valide if > 0)   : = ");
            sprintf(line, "%d", NDrvUpd::aquireDriveTempRdState());
            strcat(text, line);
            sprintf(line, "\n");
            break;
        case 1:
            binary = true;
            free(line);
            line = NULL;
            free(text);
            if (DriveErrorOccured != 0)
                return EIO;
            {
                unsigned int state = AtaDrvUpd.requestAtaDrvLoaderState();
                if (state == 0xfc)
                    return EBUSY;
                if (state != 0xfb) {
                    value = (int *)malloc(4);
                    *value = state;
                }
            }
            break;
        case 0:
            sprintf(line, "Read On '/dev/ddrv/flsh', nothing to return !\n");
            break;
        default:
            sprintf(line, "Read On Unkwon Device\n");
            break;
        }
        if (!binary) {
            strcat(text, line);
            ocb->buffer = text;
            ocb->size = strlen(text) + 1;
        } else if (value == NULL)
            ocb->size = 0;
        else {
            ocb->buffer = (char *)value;
            ocb->size = 4;
        }
        if (line != NULL)
            free(line);
    }
    nleft = ocb->size - ocb->hdr.offset;
    if (msg->i.nbytes < nleft)
        nbytes = msg->i.nbytes;
    else
        nbytes = nleft;
    if (nbytes != 0)
        MsgReply(context->rcvid, nbytes, ocb->buffer + ocb->hdr.offset, ocb->size);
    else
        MsgReply(context->rcvid, 0, NULL, 0);
    ocb->hdr.offset += nbytes;
    register int size __asm__ ("r2") = ocb->size;
    register int left __asm__ ("r3") = size - ocb->hdr.offset;
    if (msg->i.nbytes > 0)
        ocb->hdr.attr->attr.flags |= IOFUNC_ATTR_ATIME;
    if ((left <= 0) & (binary == true) && ocb->buffer != NULL) {
        {
            free(ocb->buffer);
            ocb->buffer = NULL;
            ocb->hdr.offset = 0;
            ocb->size = 0;
        }
    }
    return _RESMGR_NOREPLY;
}

int startFlashIt()
{
    pthread_attr_t attr;
    if (sFlshIt.fileName == 0)
        return EIO;
    pthread_attr_init(&attr);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
    if (pthread_create(&sFlshIt.tid, &attr, FlshThread, 0) != 0)
        return EIO;
    pthread_setcanceltype(PTHREAD_CANCEL_ASYNCHRONOUS, 0);
    return EOK;
}

int io_write(resmgr_context_t *ctp, io_write_t *msg, s_PrjSpecOcb *ocb)
{
    int status;
    if ((status = iofunc_write_verify(ctp, msg, &ocb->hdr, 0)) != EOK)
        return status;
    if ((msg->i.xtype & _IO_XTYPE_MASK) != _IO_XTYPE_NONE)
        return ENOSYS;
    if (msg->i.nbytes >= 0x7e)
        return EINVAL;
    char *buffer = (char *)malloc(msg->i.nbytes + 1);
    if (buffer == 0)
        return EIO;
    buffer[msg->i.nbytes] = 0;
    status = EINVAL;
    int device = ocb->hdr.attr->device;
    resmgr_msgread(ctp, buffer, msg->i.nbytes, sizeof(msg->i));
    switch (device) {
    case 2:
        status = AtaDrvUpd.startAtaDriveUpdate(buffer);
        break;
    case 3:
        status = ENOTSUP;
        break;
    case 4:
        status = ENOTSUP;
        break;
    case 5:
        status = ENOTSUP;
        if (DriveErrorOccured == 0)
            status = AtaDrvUpd.execAtaCmd("d-eload84\r");
        break;
    case 1:
        if (DriveErrorOccured == 0) {
            status = AtaDrvUpd.execAtaCmd(buffer);
        } else {
            status = ENOTSUP;
            if (strncmp(buffer, "d-eject", 4) == 0)
                status = AtaDrvUpd.execAtaCmd(buffer);
        }
        break;
    case 0:
        status = EBUSY;
        if (sFlshIt.active == 0) {
            sFlshIt.fileName = buffer;
            sFlshIt.active = 1;
            sFlshIt.rcvid = ctp->rcvid;
            sFlshIt.nbytes = msg->i.nbytes;
            if ((status = startFlashIt()) == EOK)
                return _RESMGR_NOREPLY;
            sFlshIt.fileName = 0;
            sFlshIt.rcvid = 0;
            sFlshIt.nbytes = 0;
            sFlshIt.active = 0;
        }
        break;
    case 6:
        status = ENOTSUP;
        break;
    }
    free(buffer);
    _IO_SET_WRITE_NBYTES(ctp, msg->i.nbytes);
    if (msg->i.nbytes > 0)
        ocb->hdr.attr->attr.flags |= IOFUNC_ATTR_MTIME | IOFUNC_ATTR_CTIME;
    return status;
}

void *FlshThread(void *arg)
{
    sFlshIt.active = 1;
    if (Flashit.pickOptsAndFlash(sFlshIt.fileName) != 0) {
        verboseOutput->printF("/FlshTh: WARNING: flashing failed !");
        if (sFlshIt.rcvid != 0)
            MsgError(sFlshIt.rcvid, EIO);
    } else if (sFlshIt.rcvid != 0 && MsgReply(sFlshIt.rcvid, sFlshIt.nbytes, 0, 0) == -1) {
        verboseOutput->printF("/FlshTh: WARNING: Can't reply client !");
    }
    free(sFlshIt.fileName);
    sFlshIt.fileName = 0;
    sFlshIt.active = 0;
    return 0;
}

void *BcaRdThread(void *arg)
{
    sBcaRd.active = 1;
    sBcaRd.length = sizeof(sBcaRd.data);
    memset(sBcaRd.data, 0, sizeof(sBcaRd.data));
    if (NDrvUpd::aquireMediaDrivePointer()->getMediaBCAcode(sBcaRd.length, sBcaRd.data) != 1) {
        verboseOutput->printF("/BcaRdTh: WARNING: BCA code read failed !");
        if (sBcaRd.rcvid != 0)
            MsgError(sBcaRd.rcvid, EAGAIN);
    } else if (sBcaRd.rcvid != 0) {
        int nbytes = sBcaRd.nbytes;
        if (nbytes >= sBcaRd.length)
            nbytes = sBcaRd.length;
        else
            verboseOutput->printF("/BcaRdTh: WARNING: reply %d bytes of %d !", nbytes, sBcaRd.length);
        if (MsgReply(sBcaRd.rcvid, nbytes, sBcaRd.data, sBcaRd.length) == -1)
            verboseOutput->printF("/BcaRdTh: WARNING: Can't reply client !");
    }
    sBcaRd.active = 0;
    return 0;
}
