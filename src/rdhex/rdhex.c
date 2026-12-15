#ifdef __USAGE

%C is an executable for reading IntegerValues from the devices

Call:
%C -D DeviceName [-a] [-N ByteCount] [-v] &

Options:
 -D           Devicename
 -N           ByteCount
 -v           switches verbose mode on;
 -a           use binary value on ascii interface (depreciated)

Example:
 Read from dev-sysregs devices:
 rdhex -D /dev/sysregs/FpgaVersDay                    --or--
 rdhex -a -D /dev/sysregs/FpgaVersDay -N 1            --or--
 rdhex -a -D /dev/sysregs/IntLvlMask  -N 2  -v        --or--
 rdhex -a -D /dev/sysregs/FpgaVersDay -N 1  -v &

-----------------------------------------------------------------
On doing "rdhex -D /dev/sysregs/FpgaVersDay"
internally "rdhex" basically does:

 #include "sysregs/sysregs.h"
 int fd;
 uint32_t value;
 fd = open( "/dev/sysregs/FpgaVersDay", O_RDONLY );
 retVal = SysRegsRead( fd, &value );
 if( retVal != EOK )
 {
    printf( "Devctl failed <%s>\n", strerror(retVal) );
 }
 close( fd );
-----------------------------------------------------------------
#endif

#include <errno.h>
#include <fcntl.h>
#include <stdint.h>
#include <devctl.h>

#include "rdhex.h"

#define DCMD_SYSREGS_READ __DIOF(_DCMD_MISC, 1, uint32_t)

static inline int SysRegsRead(int fd, uint32_t *value)
{
    uint32_t tmp = 0;
    int ret;

    ret = devctl(fd, DCMD_SYSREGS_READ, &tmp, sizeof(tmp), NULL);
    if (ret == EOK)
        *value = tmp;
    return ret;
}

static struct {
    int fd;
    unsigned long nbytes;
    char verbose;
    int ascii;
} opts;

int options(int argc, char *argv[])
{
    int ret = 1;
    int errors = 0;
    int c;

    opts.nbytes = 0;
    opts.verbose = 0;
    opts.ascii = 0;
    opts.fd = -1;
    while ((c = getopt(argc, argv, "D:N:va")) != -1) {
        switch (c) {
        case 'D':
            if (opts.fd == -1) {
                opts.fd = open(optarg, O_RDONLY);
                if (opts.fd == -1)
                    printf("Can't open device: '%s',  Exit with failure \n", optarg);
                else if (opts.verbose)
                    printf("Opened '%s' successfully\n", optarg);
            } else {
                printf("Additional device <%s> ignored\n", optarg);
            }
            break;
        case 'N':
            opts.nbytes = strtoul(optarg, NULL, 0);
            break;
        case 'v':
            opts.verbose++;
            break;
        case 'a':
            opts.ascii = 1;
            break;
        default:
            printf("Unknown option -%c\n", (char)c);
            errors++;
            break;
        }
    }
    if (opts.fd == -1 || (opts.ascii && opts.nbytes == 0) || errors) {
        puts("No Device (option -D), no Bytes to read (option -N) or Invalid option");
        puts("Call:\n rdhex -D DeviceName -N ByteCount [-v]\n");
        ret = 0;
    }
    return ret;
}

int main(int argc, char *argv[])
{
    uint32_t value;
    int ret;

    if (!options(argc, argv)) {
        puts("Error parsing options");
        return 1;
    }
    if (opts.verbose) {
        hb_process_started();
        hb_info("Label: %s QNX: %s Built: %s", hb_get_info("PLABEL"), hb_get_info("QNX_LABEL"), hb_get_info("DATE"));
    }
    value = 0;
    if (opts.ascii) {
        ret = read(opts.fd, &value, opts.nbytes);
        if (opts.verbose)
            printf("Read bytes= %d of %d bytes from read (Val:0x%08X)\n", ret, opts.nbytes, value);
    } else {
        int err = SysRegsRead(opts.fd, &value);

        if (err != EOK)
            printf("Devctl failed <%s>\n", strerror(err));
        if (opts.verbose)
            printf("Read value 0x%08X\n", value);
    }
    printf("0x%08X\n", value);
    if (opts.fd != -1)
        close(opts.fd);
    if (opts.verbose)
        hb_process_terminated();
    return 0;
}
