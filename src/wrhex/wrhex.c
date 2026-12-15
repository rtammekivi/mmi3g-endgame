#ifdef __USAGE

%C is an executable for writing desired IntegerValues to dev-sysregs

Call:
%C -D DeviceName [-a] [-V HexValue] [-N ByteCount] [-v] &

Options:
 -D           Devicename
 -V           Hexadecimal WriteValue (0xNNNN)
 -N           ByteCount (only required for ascii mode)
 -v           switches verbose mode on;
 -a           use binary value on ascii interface (depreciated)

Example:
 Write to dev-sysregs devices:
 wrhex -D /dev/sysregs/MicAdcRst -V 0x0001                     --or--
 wrhex -a -D /dev/sysregs/MicAdcRst  -V 0x0001 -N 1            --or--
 wrhex -a -D /dev/sysregs/IntLvlMask -V 0xABCD -N 2  -v        --or--
 wrhex -a -D /dev/sysregs/MicAdcRst  -V 0x0001 -N 1  -v &

-----------------------------------------------------------------
On doing "wrhex -D /dev/sysregs/MicAdcRst -V 0x0001"
internally "wrhex" basically does:

 #include "sysregs/sysregs.h"
 int fd;
 uint32_t value;
 fd = open( "/dev/sysregs/FpgaVersDay", O_WRONLY );
 value = 0x00000001;
 retVal = SysRegsWrite( fd, value );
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

#include "wrhex.h"

#define DCMD_SYSREGS_WRITE __DIOT(_DCMD_MISC, 2, uint32_t)

static inline int SysRegsWrite(int fd, uint32_t value)
{
    uint32_t tmp = value;

    return devctl(fd, DCMD_SYSREGS_WRITE, &tmp, sizeof(tmp), NULL);
}

static struct {
    int fd;
    uint32_t value;
    unsigned long nbytes;
    char verbose;
    int ascii;
} opts;

int options(int argc, char *argv[])
{
    int ret = 1;
    int errors = 0;
    int c;

    opts.fd = -1;
    opts.value = 0;
    opts.nbytes = 0;
    opts.verbose = 0;
    opts.ascii = 0;
    while ((c = getopt(argc, argv, "D:V:N:va")) != -1) {
        switch (c) {
        case 'D':
            if (opts.fd == -1) {
                opts.fd = open(optarg, O_WRONLY);
                if (opts.fd == -1)
                    printf("Can't open device: '%s',  Exit with failure \n", optarg);
                else if (opts.verbose)
                    printf("Opened '%s' successfully\n", optarg);
            } else {
                printf("Additional device <%s> ignored\n", optarg);
            }
            break;
        case 'V':
            opts.value = strtoul(optarg, NULL, 0);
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
        puts("No Device (option -D), no Bytes to write (option -N) or Invalid option");
        puts("Call:\n wrhex -D DeviceName [-V HexValue] -N ByteCount [-v]\n");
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
    value = opts.value;
    if (opts.ascii) {
        ret = write(opts.fd, &value, opts.nbytes);
        if (opts.verbose)
            printf("Written bytes= %d of %d bytes to write (Val:0x%08X)\n", ret, opts.nbytes, opts.value);
    } else {
        ret = SysRegsWrite(opts.fd, value);
        if (ret != EOK)
            printf("Devctl failed <%s>\n", strerror(ret));
        if (opts.verbose)
            printf("Written value = 0x%08X\n", opts.value);
    }
    if (opts.fd != -1)
        close(opts.fd);
    if (opts.verbose)
        hb_process_terminated();
    return 0;
}
