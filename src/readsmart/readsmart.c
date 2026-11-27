#include "qnx.h"
#include "hblog.h"

#ifdef __USAGE
readsmart

read S.M.A.R.T. information from a drive (typically a harddisk) 

Options
	
    v       Verbose
    s       Read only the smart status. The status is indicating if a drive failure 
            is about to happen.
    d path  Device to run readsmart on (default /dev/hd0)
#endif

#define DCMD_ATA_IDENTIFY_MODEL 0x40290fed
#define DCMD_ATA_SMART_READ_DATA 0x42000fe9
#define DCMD_ATA_SMART_STATUS 0x40040fea

#define DRIVE_TOSHIBA 1
#define DRIVE_HEJ 2
#define DRIVE_SEAGATE 3

int signals[] = { SIGTERM, SIGINT, SIGHUP, SIGALRM, SIGQUIT, SIGABRT, 0 };
unsigned char hb_slog_level = _SLOG_INFO;
int verbose = 0;

long long raw48(unsigned char *p)
{
    long long v;

    if (p == NULL) {
        return 0;
    } else {
        v = p[0];
        v += p[1] * 256;
        v += p[2] * 256 * 256;
        v += p[3] * 256 * 256 * 256;
        v += p[4] * 256 * 256 * 256 * 256;
        v += p[5] * 256 * 256 * 256 * 256 * 256;
    }
    return v;
}

unsigned int raw32(unsigned char *p)
{
    unsigned int v;

    if (p == NULL) {
        return 0;
    } else {
        v = p[0];
        v += p[1] * 256;
        v += p[2] * 256 * 256;
        v += p[3] * 256 * 256 * 256;
    }
    return v;
}

int raw24(unsigned char *p)
{
    int v;

    if (p == NULL) {
        return 0;
    } else {
        v = p[0];
        v += p[1] * 256;
        v += p[2] * 256 * 256;
    }
    return v;
}

int raw16(unsigned char *p)
{
    int v;

    if (p == NULL) {
        return 0;
    } else {
        v = p[0];
        v += p[1] * 256;
    }
    return v;
}

short raw_temp(unsigned char *p)
{
    short v;

    if (p == NULL) {
        return 0;
    } else {
        v = p[0];
        v += p[1] * 256;
    }
    return v;
}

void sighandler(int sig);
int display_toshiba(unsigned char *data);
int display_hej(unsigned char *data);
int display_seagate(unsigned char *data);
int display_raw(unsigned char *data);

int main(int argc, char *argv[])
{
    int i;
    int fd = -1;
    int status_only = 0;
    char device[1024] = "/dev/hd0";
    unsigned char data[512];
    int status;
    char model[41];
    int drive;

    hb_process_started();
    hb_info("Label: %s QNX: %s Built: %s", hb_get_info("PLABEL"), hb_get_info("QNX_LABEL"), hb_get_info("DATE"));
    for (i = 0; signals[i] != 0; i++) {
        if (signal(signals[i], sighandler) == SIG_ERR)
            hb_error("Could not attach signal %d (entry %d) errno %d <%s>", signals[i], i, errno, strerror(errno));
    }
    while ((i = getopt(argc, argv, "vsd:")) != -1) {
        switch (i) {
        case 'v':
            verbose++;
            break;
        case 's':
            status_only = 1;
            break;
        case 'd':
            strncpy(device, optarg, 1024);
            break;
        default:
            exit(0);
        }
    }
    fd = open(device, O_RDONLY);
    if (fd == -1) {
        fprintf(stderr, "Could not open:  %s, (%s)\n", device, strerror(errno));
        exit(1);
    }
    memset(model, 0, 41);
    if (i = devctl(fd, DCMD_ATA_IDENTIFY_MODEL, model, 41, NULL) == -1) {
        perror("readsmart: devctl error reading model number");
        exit(1);
    }
    printf("Found Model %40s\n", model);
    if (!strncmp(model, "TOSHIBA MK2028GAC", 17))
        drive = DRIVE_TOSHIBA;
    else if (!strncmp(model, "HEJ4230", 6))
        drive = DRIVE_HEJ;
    else if (!strncmp(model, "SEAGATE", 7))
        drive = DRIVE_SEAGATE;
    else {
        fprintf(stderr, "readsmart: Unsupported drive model detected (%s)", model);
        exit(1);
    }
    if (!status_only) {
        printf("S.M.A.R.T. Attribute Values\n");
        printf("===========================\n\n");
        memset(data, 0, 512);
        if (i = devctl(fd, DCMD_ATA_SMART_READ_DATA, data, 512, NULL) == -1) {
            perror("readsmart:  devctl error");
            exit(1);
        }
        if (sleep(1) != 0)
            printf("readsmart: sleep was interrupted by signal\n");
        memset(data, 0, 512);
        if (i = devctl(fd, DCMD_ATA_SMART_READ_DATA, data, 512, NULL) == -1) {
            perror("readsmart:  devctl error");
            exit(1);
        }
        switch (drive) {
        case DRIVE_TOSHIBA:
            display_toshiba(data);
            break;
        case DRIVE_HEJ:
            display_hej(data);
            break;
        case DRIVE_SEAGATE:
            display_seagate(data);
            break;
        default:
            perror("readsmart: intenal error #1, unknown drive, terminating...");
            exit(1);
        }
        if (verbose > 0)
            display_raw(data);
    } else {
        printf("S.M.A.R.T. Status\n");
        printf("=================\n\n");
        memset(&status, 0, 4);
        if (i = devctl(fd, DCMD_ATA_SMART_STATUS, &status, 4, NULL) == -1) {
            perror("readsmart:  devctl error");
            exit(1);
        }
        if (status == 1) {
            printf("Drive is OK\n");
            hb_process_terminated();
            return 0;
        } else {
            printf("Impending drive Failure predicted!!!\n");
            hb_process_terminated();
            return 1;
        }
    }
    hb_process_terminated();
    return 0;
}

void terminate(int code);

void sighandler(int sig)
{
    hb_slogf(HB_SLOG_CODE(8), _SLOG_INFO, "Got Signal (%d)", sig);
    terminate(0);
}

void terminate(int code)
{
    hb_process_terminated();
    exit(code);
}

int display_toshiba(unsigned char *data)
{
    int i;

    printf("Off-line data collection status  %5d     Self-test execution status    %5d\n", data[362], data[363]);
    printf("Off-line data collection time    %5d     Off-line data collection cap. %5d\n\n", data[364], data[367]);
    printf("SMART capability  0x%04x\n\n", data[368]);
    for (i = 2; i < 362; i += 12) {
        switch (data[i]) {
        case 0x01:
            printf("Read Error Rate................... %lld\n", raw48(&data[i + 5]));
            break;
        case 0x02:
            printf("Throughput Performance............ %lld\n", raw48(&data[i + 5]));
            break;
        case 0x03:
            printf("Spin Up Time...................... %lld\n", raw48(&data[i + 5]));
            break;
        case 0x04:
            printf("Start/Stop Count.................. %lld\n", raw48(&data[i + 5]));
            break;
        case 0x05:
            printf("Reallocated Sector Count.......... %lld\n", raw48(&data[i + 5]));
            break;
        case 0x07:
            printf("Seek Error Rate................... %lld\n", raw48(&data[i + 5]));
            break;
        case 0x08:
            printf("Seek Time Performance............. %lld\n", raw48(&data[i + 5]));
            break;
        case 0x09:
            printf("Power-on Hours.................... %lld hours\n", raw48(&data[i + 5]));
            break;
        case 0x0a:
            printf("Spin Retry Count.................. %lld\n", raw48(&data[i + 5]));
            break;
        case 0x0c:
            printf("Power Cycles...................... %lld\n", raw48(&data[i + 5]));
            break;
        case 0xc0:
            printf("Power-off Retract Count........... %lld \n", raw48(&data[i + 5]));
            break;
        case 0xc1:
            printf("Load Cycle Count.................. %lld\n", raw48(&data[i + 5]));
            break;
        case 0xc2:
            printf("Temperature - current............. %d degrees celsius\n", raw_temp(&data[i + 5]));
            printf("            - maximum ............ %d degrees celsius\n", raw_temp(&data[i + 7]));
            printf("            - minimum ............ %d degrees celsius\n", raw_temp(&data[i + 9]));
            break;
        case 0xc4:
            printf("Re-allocated Sector Count......... %lld\n", raw48(&data[i + 5]));
            break;
        case 0xc5:
            printf("Current Pending Sector Count...... %lld\n", raw48(&data[i + 5]));
            break;
        case 0xc6:
            printf("Offline Scan Uncorr. Sector Count. %lld\n", raw48(&data[i + 5]));
            break;
        case 0xc7:
            printf("CRC Error Count................... %lld\n", raw48(&data[i + 5]));
            break;
        case 0xdc:
            printf("Disk Shift........................ %lld\n", raw48(&data[i + 5]));
            break;
        case 0xde:
            printf("Loaded Hours...................... %lld hours\n", raw48(&data[i + 5]));
            break;
        case 0xdf:
            printf("Load Retry Count.................. %lld\n", raw48(&data[i + 5]));
            break;
        case 0xe0:
            printf("Load Friction..................... %lld\n", raw48(&data[i + 5]));
            break;
        case 0xe2:
            printf("Load in Time...................... %lld\n", raw48(&data[i + 5]));
            break;
        case 0xf0:
            printf("Write Head........................ %lld\n", raw48(&data[i + 5]));
            break;
        }
    }
    return 0;
}

int display_hej(unsigned char *data)
{
    int i;

    printf("SMART capability ............................. 0x%04x\n", raw16(&data[368]));
    printf("Off-line data collection capability .......... 0x%02x\n", data[367]);
    printf("Off-line data collection status .............. 0x%02x\n", data[362]);
    printf("Self-test execution status ................... 0x%02x\n", data[363]);
    printf("Device Error Logging capability .............. %s\n", data[370] ? "Yes" : "No");
    printf("\n");
    for (i = 2; i < 362; i += 12) {
        switch (data[i]) {
        case 1:
            printf("Read Error Rate .................................... %d\n", raw32(&data[i + 5]));
            printf("Error count in a data collection (1000 reads) ...... %d\n", raw16(&data[i + 9]));
            break;
        case 2:
            printf("Throughput Performance ............................. %d\n", raw16(&data[i + 5]));
            break;
        case 3:
            printf("Spin Up Time ....................................... %d\n", raw32(&data[i + 5]));
            break;
        case 4:
            printf("Start/Stop Count (Spin-up count).................... %d\n", raw32(&data[i + 5]));
            break;
        case 5:
            printf("Re-assigned sector count (G-List) .................. %d\n", raw32(&data[i + 5]));
            break;
        case 7:
            printf("Seek Error Rate - Seek Count ....................... %d\n", raw16(&data[i + 5]));
            printf("                - Specific dummy write count ....... %d\n", raw16(&data[i + 7]));
            break;
        case 8:
            printf("Seek Time Performance (avg. seek time of read) ..... %d usec\n", raw16(&data[i + 5]) * 10);
            break;
        case 9:
            printf("Power-on Hours ..................................... %d minutes (%02d:%02d)\n", raw32(&data[i + 5]),
                   raw32(&data[i + 5]) / 60, raw32(&data[i + 5]) - raw32(&data[i + 5]) / 60 * 60);
            break;
        case 10:
            printf("Spin Retry Count ................................... %d\n", raw32(&data[i + 5]));
            break;
        case 12:
            printf("Power Cycles ....................................... %d\n", raw32(&data[i + 5]));
            break;
        case 191:
            printf("Shock Sense Error Rate - Total Shock fault count ... %d\n", raw32(&data[i + 5]));
            printf("                       - in a sampling ............. %d\n", raw16(&data[i + 9]));
            break;
        case 192:
            printf("Emergency re-tract count ........................... %d \n", raw32(&data[i + 5]));
            break;
        case 193:
            printf("Load Cycle Count - total load count ................ %d\n", raw24(&data[i + 5]));
            printf("                 - total unload count .............. %d\n", raw24(&data[i + 8]));
            break;
        case 194:
            printf("Temperature - current .............................. %d degrees Celsius\n", raw_temp(&data[i + 5]));
            printf("            - Highest-ever ......................... %d degrees Celsius\n", raw_temp(&data[i + 7]));
            printf("            - Lowest-ever .......................... %d degrees Celsius\n", raw_temp(&data[i + 9]));
            break;
        case 195:
            printf("ECC on-the fly count - total ....................... %d\n", raw32(&data[i + 5]));
            printf("                     - in a sampling ............... %d\n", raw16(&data[i + 9]));
            break;
        case 196:
            printf("Re-allocated Sector Count .......................... %d\n", raw32(&data[i + 5]));
            break;
        case 197:
            printf("Current Pending Sector Count ....................... %d\n", raw32(&data[i + 5]));
            break;
        case 198:
            printf("Offline Scan - Uncorrectable Sector Count .......... %d\n", raw32(&data[i + 5]));
            printf("             - in a set of scanning ................ %d\n", raw16(&data[i + 9]));
            break;
        case 199:
            printf("CRC Error Count - total ............................ %d\n", raw32(&data[i + 5]));
            printf("                - in a sampling .................... %d\n", raw16(&data[i + 9]));
            break;
        case 200:
            printf("Write Pre AMP Error Count .......................... %d\n", raw32(&data[i + 5]));
            break;
        case 201:
            printf("Total Thermal Asperity Error Count ................. %d\n", raw32(&data[i + 5]));
            break;
        case 223:
            printf(" Load/Unload Retry Count - Load retry count......... %d\n", raw24(&data[i + 5]));
            printf("                         - Unload retry count ...... %d\n", raw24(&data[i + 8]));
            break;
        case 230:
            printf("Head flying hours .................................. %d minutes\n", raw32(&data[i + 5]));
            break;
        case 231:
            printf("HDA temperature at write - last write comand ....... %d degrees Celsius\n", raw_temp(&data[i + 5]));
            printf("                         - Highest-ever ............ %d degrees Celsius\n", raw_temp(&data[i + 7]));
            printf("                         - Lowest-ever ............. %d degrees Celsius\n", raw_temp(&data[i + 9]));
            break;
        case 250:
            printf("Read Error Retry Rate - Read operation count ....... %d\n", raw32(&data[i + 5]));
            printf("                      - Specific dummy write count . %d\n", raw16(&data[i + 9]));
            break;
        default:
            if (verbose > 0)
                printf("Unsupported S.M.A.R.T. Attribute %d detected\n", i);
            break;
        }
    }
    return 0;
}

int display_seagate(unsigned char *data)
{
    printf("displaySeagate not supported yet\n");
    return 0;
}

int display_raw(unsigned char *data)
{
    int i;
    int j;

    printf("Raw S.M.A.R.T. Data\n");
    printf("========================================================\n");
    for (i = 0; i < 16; i++) {
        printf("0x%04x : ", i * 16);
        for (j = 0; j < 16; j++)
            printf("%02x ", data[i * 16 + j]);
        printf("\n");
    }
    printf("\n");
    return 0;
}
