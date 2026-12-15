#ifdef __USAGE
%C - Generic flash tool (uses devf-*, fs-etfs-*) for hardware access)

%C [-v[vvv]] [-p device] [-a address] -e size
%C [-v[vvv]] [-p device] [-a address] -f file [-x] [-i fid] [-s seq]


Options:

 -a address start address in hex the file should be flashed to
 -d         if set, all necessary sectors will be erased
 -e size    erase size number of bytes
 -f file    name of the file to be flashed
 -l step    [obsolete/not supported: stepwidth of progress procentage]
 -p device  path to raw flash device   (default: /dev/fs0; NAND is /dev/etfs1)
 -x         do not verify data written
 -v         increase verbosity
 
Options specific to NAND flash:

 -i fid     file ID                    (default: 0)
 -s seq     sequence number            (default: 0)

Example:

%C -a 80000 -d -f w221-b1_2.ifs         OR
%C -a 0x80000 -d -f w221-b1_2.ifs

This call flashes the file w221-b1_2.ifs starting at address 0x80000.
All sectors/blocks the file covers are erased before.

%C -p /dev/etfs1 -a 80000 -f rneg_6426.ifs         OR
%C -p /dev/etfs1 -a 0x80000 -f rneg_6426.ifs

This call flashes the file rneg_6426.ifs into NAND flash starting
at address 0x80000. All blocks the file covers are erased before.

%C -a 80000 -e 20000                    OR
%C -a 0x80000 -e 0x20000

Erases the flash from address 0x80000 until 0xA0000.
All sectors/blocks covered by the range given are erased completely.
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <alloca.h>
#include <devctl.h>
#include <sys/stat.h>

#undef putchar

extern void err(int, const char *, ...) __attribute__((__noreturn__));
extern void errx(int, const char *, ...) __attribute__((__noreturn__));

#define BUFSIZE 0x20000

struct f3s_info {
    unsigned unit;
    unsigned size;
    unsigned sectorsize;
    unsigned flags;
};

struct f3s_erase {
    unsigned status;
    unsigned offset;
    unsigned size;
};

struct etfs_info {
    unsigned hdr[4];
    unsigned numblks;
    unsigned clusters2blk;
    unsigned clustersize;
    unsigned rest[35];
};

struct etfs_trans {
    unsigned fid;
    unsigned cluster;
    unsigned short nclusters;
    unsigned char tacode;
    unsigned char dacode;
    unsigned sequence;
};

#define DCMD_F3S_ERASE __DIOT(_DCMD_MEM, 0, struct f3s_erase)
#define DCMD_F3S_PARTINFO __DIOTF(_DCMD_MEM, 3, struct f3s_info)
#define DCMD_ETFS_INFO __DIOF(_DCMD_MEM, 0x69, struct etfs_info)

struct {
    unsigned addr;
    int erase;
    unsigned esize;
    char *file;
    char *device;
    int verbose;
    int noverify;
    unsigned fid;
    unsigned seq;
} opts = { 0, 0, 0, NULL, "/dev/fs0", 0, 0, 0, 0 };

const char _QNX_info[256] =
    "NAME=flashit\0"
    "DATE=2007/07/13_13-04-17_UTC\0"
    "HOST=OEKAN22I\0"
    "USER=BAchauer\0"
    "PLABEL=PL_qnx_flashit_07285A\0"
    "QNX_VERSION=632\0"
    "QNX_LABEL=RL_qnx_os_632a_PSP3_07283A\0"
    "GCC_VERSION=3.4.4\0"
    "CPU=sh";

static const char spinner[] = "|/-\\";

static char srcbuf[BUFSIZE];
static char devbuf[BUFSIZE];


static const char *get_info(const char *key)
{
    size_t len;
    const char *p;
    const char *end;

    if (key != NULL) {
        len = strlen(key);
        p = _QNX_info;
        end = p + sizeof(_QNX_info);
        while (p < end && *p) {
            if (!strncmp(p, key, len) && p[len] == '=')
                return p + len + 1;
            p += strlen(p) + 1;
        }
    }
    return "?";
}

static int etfs_write(int srcfd, int devfd, struct etfs_info *info, unsigned addr, unsigned size, int verbose,
                      unsigned fid, unsigned seq)
{
    unsigned csize = info->clustersize;
    unsigned cpb = info->clusters2blk;
    unsigned blksize = csize * cpb;
    unsigned rawsize = csize + 16;
    char *buf = alloca(csize + 16);
    struct etfs_trans *trans = (struct etfs_trans *)(buf + info->clustersize);
    unsigned nclusters = (size + csize - 1) / csize;
    unsigned i;
    unsigned last;
    int n;

    printf("*** %s%s", srcfd < 0 ? "erasing" : "programming", verbose ? ":" : " ... ");
    if (verbose)
        printf(" 0x%08X .. 0x%08X [%08X] ", addr, addr + size - 1, (addr + size + blksize - 1) / blksize * blksize - 1);
    i = 0;
    addr = addr / csize * rawsize;
    lseek(devfd, addr, SEEK_SET);
    while (i < nclusters) {
        memset(buf, 0xff, rawsize);
        if (srcfd >= 0) {
            n = read(srcfd, buf, csize);
            if (n <= 0) {
                if (n != 0)
                    return errno;
                srcfd = -1;
            } else {
                last = (i + cpb) / cpb * cpb;
                if (last > nclusters)
                    last = nclusters;
                trans->fid = fid;
                trans->cluster = i;
                trans->nclusters = last - i;
                trans->tacode = 0;
                trans->dacode = 0;
                trans->sequence = seq;
            }
        }
        n = write(devfd, buf, rawsize);
        if (n == rawsize) {
            i++;
            addr += rawsize;
            if (i % 128 == 0) {
                if (verbose)
                    putchar('.');
                else
                    printf("%c\b", spinner[(i >> 4) & 3]);
                fflush(stdout);
            }
        } else {
            if (n == 0)
                return ENOSPC;
            putchar('B');
            fflush(stdout);
            i = i / info->clusters2blk * info->clusters2blk;
            lseek(srcfd, i * csize, SEEK_SET);
            addr = addr / rawsize / info->clusters2blk * info->clusters2blk;
            addr += info->clusters2blk;
            addr *= rawsize;
            lseek(devfd, addr, SEEK_SET);
        }
    }
    return 0;
}

static int etfs_verify(int srcfd, int devfd, struct etfs_info *info, unsigned addr, unsigned size, int verbose,
                       unsigned fid, unsigned seq)
{
    unsigned csize = info->clustersize;
    unsigned cpb = info->clusters2blk;
    unsigned rawsize = csize + 16;
    char *buf = alloca(csize + 16);
    struct etfs_trans *trans = (struct etfs_trans *)(buf + info->clustersize);
    char *dbuf = alloca(rawsize);
    struct etfs_trans *dtrans = (struct etfs_trans *)(dbuf + info->clustersize);
    unsigned nclusters = (size + csize - 1) / csize;
    unsigned i;
    unsigned last;
    int n;

    printf("*** verifying%s  ", opts.verbose ? ":" : " ... ");
    if (opts.verbose)
        printf(" 0x%08X .. 0x%08X            ", addr, addr + size - 1);
    lseek(srcfd, 0, SEEK_SET);
    i = 0;
    addr = addr / csize * rawsize;
    lseek(devfd, addr, SEEK_SET);
    while (i < nclusters) {
        memset(buf, 0xff, rawsize);
        n = read(srcfd, buf, csize);
        if (n > 0) {
            last = (i + cpb) / cpb * cpb;
            if (last > nclusters)
                last = nclusters;
            trans->fid = fid;
            trans->cluster = i;
            trans->nclusters = last - i;
            trans->tacode = 0;
            trans->dacode = 0;
            trans->sequence = seq;
        } else {
            if (n != 0)
                return errno;
            srcfd = -1;
        }
        n = read(devfd, dbuf, rawsize);
        if (n != rawsize) {
            if (n == 0)
                return ENOSPC;
        } else if (dtrans->tacode != 7) {
            if (dtrans->dacode == 1) {
                dtrans->dacode = 0;
                putchar('c');
                fflush(stdout);
            }
            if (memcmp(buf, dbuf, rawsize))
                return ENXIO;
            i++;
            addr += rawsize;
            if (i % 128 == 0) {
                if (verbose)
                    putchar('.');
                else
                    printf("%c\b", spinner[(i >> 4) & 3]);
                fflush(stdout);
            }
            continue;
        }
            putchar('B');
            fflush(stdout);
            i = i / info->clusters2blk * info->clusters2blk;
            lseek(srcfd, i * csize, SEEK_SET);
            addr = addr / rawsize / info->clusters2blk * info->clusters2blk;
            addr += info->clusters2blk;
            addr *= rawsize;
            lseek(devfd, addr, SEEK_SET);
    }
    return 0;
}

int main(int argc, char *argv[])
{
    struct stat st;
    struct f3s_info finfo;
    struct etfs_info einfo;
    struct f3s_erase erase;
    int srcfd = -1;
    int devfd;
    unsigned fsize;
    int done;
    int c;

    while ((c = getopt(argc, argv, "a:bde:f:i:l:p:s:vx")) != -1) {
        switch (c) {
        case 'a':
            opts.addr = strtoul(optarg, NULL, 16);
            break;
        case 'b':
        case 'l':
            if (opts.verbose)
                printf("Option -%c unsupported\n", c);
            break;
        case 'd':
            opts.erase = 1;
            break;
        case 'e':
            opts.esize = strtoul(optarg, NULL, 16);
            break;
        case 'f':
            opts.file = optarg;
            break;
        case 'i':
            opts.fid = strtoul(optarg, NULL, 16);
            break;
        case 'p':
            opts.device = optarg;
            break;
        case 's':
            opts.seq = strtoul(optarg, NULL, 16);
            break;
        case 'v':
            opts.verbose++;
            break;
        case 'x':
            opts.noverify = 1;
            break;
        default:
            errx(1, "unknown option");
        }
    }
    if ((opts.file != NULL && opts.esize != 0) || (opts.file == NULL && opts.esize == 0))
        errx(1, "invalid or missing option(s)");
    if (opts.verbose)
        printf("Label: %s QNX: %s Built: %s\n", get_info("PLABEL"), get_info("QNX_LABEL"), get_info("DATE"));
    fsize = opts.esize;
    if (opts.file != NULL) {
        if ((srcfd = open(opts.file, O_RDONLY)) < 0)
            err(1, "can't open %s", opts.file);
        if (fstat(srcfd, &st))
            err(1, "can't stat %s (?)", opts.file);
        fsize = st.st_size;
    }
    if ((devfd = open(opts.device, O_RDWR)) < 0)
        err(1, "can't open %s", opts.device);
    if (devctl(devfd, DCMD_F3S_PARTINFO, &finfo, sizeof(finfo), NULL) == EOK) {
        unsigned addr = opts.addr;

        if (finfo.sectorsize == 0)
            errx(1, "sector size is zero (?)");
        if ((addr + fsize) > finfo.size)
            errx(1, "address+size larger than total flash size");
        if (opts.verbose) {
            printf("%s\n--------\n", opts.device);
            printf("Flash size: 0x%08x [= %d x 0x%x]\n", finfo.size, finfo.size / finfo.sectorsize, finfo.sectorsize);
            printf("Base addr:  0x%08x\n", addr);
            printf("File size:  0x%08x (%d)\n", fsize, fsize);
            printf("End addr:   0x%08x\n", (addr + fsize));
        }
        if (opts.file == NULL || opts.erase) {
            unsigned ss = finfo.sectorsize;
            int ret;
            unsigned spin;
            int verbose = opts.verbose;
            unsigned start = addr / ss * ss;

            printf("*** erasing%s", verbose ? ":" : " ... ");
            if (verbose)
                printf("     0x%08X .. 0x%08X [%08X] ", start, (addr + fsize) - 1, ((addr + fsize) + ss - 1) / ss * ss - 1);
            erase.size = ss;
            erase.status = 0;
            spin = 0;
            for (erase.offset = start; erase.offset < (addr + fsize); erase.offset += ss) {
                if ((ret = devctl(devfd, DCMD_F3S_ERASE, &erase, sizeof(erase), NULL)) != EOK) {
                    errno = ret;
                    err(1, "DCMD_F3S_ERASE failed");
                }
                if (verbose)
                    putchar('.');
                else
                    printf("%c\b", spinner[spin++ & 3]);
                fflush(stdout);
            }
            puts(" ");
        }
        if (opts.file != NULL && fsize != 0) {
            int verbose = opts.verbose;
            unsigned spin;
            unsigned left;
            unsigned n;
            int nread;

            left = fsize;
            printf("*** programming%s", verbose ? ":" : " ... ");
            if (verbose)
                printf(" 0x%08X .. 0x%08X            ", addr, (addr + fsize) - 1);
            if (lseek(devfd, addr, SEEK_SET) != addr)
                err(1, "can't seek to 0x%x (?)", addr);
            spin = 0;
            do {
                n = left > BUFSIZE ? BUFSIZE : left;
                if ((nread = read(srcfd, srcbuf, n)) <= 0)
                    err(1, "can't read %d bytes (?)", n);
                left -= nread;
                done = 0;
                do {
                    int ret;

                    if ((ret = write(devfd, srcbuf + done, nread - done)) <= 0)
                        err(1, "can't write %d bytes (?)", nread - done);
                    done += ret;
                } while (done < nread);
                if (verbose)
                    putchar('.');
                else
                    printf("%c\b", spinner[spin++ & 3]);
                fflush(stdout);
            } while (left != 0);
            puts(" ");
        }
        if (fsize != 0 && !opts.noverify) {
            int verbose = opts.verbose;
            unsigned spin;
            unsigned left;
            unsigned n;
            int nread;

            left = fsize;
            printf("*** verifying%s  ", verbose ? ":" : " ... ");
            if (verbose)
                printf(" 0x%08X .. 0x%08X            ", addr, (addr + fsize) - 1);
            if (srcfd >= 0 && lseek(srcfd, 0, SEEK_SET) != 0)
                err(1, "can't rewind (?)");
            if (lseek(devfd, addr, SEEK_SET) != addr)
                err(1, "can't seek to 0x%x (?)", addr);
            if (srcfd < 0)
                memset(srcbuf, 0xff, BUFSIZE);
            spin = 0;
            do {
                n = left > BUFSIZE ? BUFSIZE : left;
                nread = n;
                if (srcfd >= 0 && (nread = read(srcfd, srcbuf, n)) <= 0)
                    err(1, "can't read %d bytes from src (?)", n);
                if (read(devfd, devbuf, nread) != nread)
                    err(1, "can't read %d bytes from dev (?)", nread);
                left -= nread;
                if (memcmp(srcbuf, devbuf, nread))
                    errx(1, "FAILED!!!");
                if (verbose)
                    putchar('.');
                else
                    printf("%c\b", spinner[spin++ & 3]);
                fflush(stdout);
            } while (left != 0);
            puts(" ");
        }
    } else {
        unsigned blksize;
        int ret;
        unsigned addr;

        if (devctl(devfd, DCMD_ETFS_INFO, &einfo, sizeof(einfo), NULL) != EOK)
            errx(1, "%s: not a flash raw partition (neither F3S nor ETFS)", opts.device);
        blksize = einfo.clusters2blk * einfo.clustersize;
        addr = opts.addr;
        if (addr / blksize * blksize != addr)
            errx(1, "address not at block boundary");
        if (fsize + addr > einfo.numblks * blksize)
            errx(1, "address+size larger than total flash size");
        if (opts.verbose) {
            printf("%s\n--------\n", opts.device);
            printf("Flash size: 0x%08x [= %d x 0x%x]\n", einfo.numblks * einfo.clustersize * einfo.clusters2blk,
                   einfo.numblks, einfo.clusters2blk * einfo.clustersize);
            printf("Base addr:  0x%08x\n", addr);
            printf("File size:  0x%08x (%d)\n", fsize, fsize);
            printf("End addr:   0x%08x\n", fsize + addr);
        }
        if ((ret = etfs_write(srcfd, devfd, &einfo, addr, fsize, opts.verbose, opts.fid, opts.seq)) != 0)
            errx(1, "FAILED! [%s]", strerror(ret));
        puts(" ");
        if (srcfd >= 0 && !opts.noverify) {
            if ((ret = etfs_verify(srcfd, devfd, &einfo, addr, fsize, opts.verbose, opts.fid, opts.seq)) != 0)
                errx(1, "FAILED! [%s]", strerror(ret));
            puts(" ");
        }
    }
    if (close(devfd))
        err(1, "could not close %s (?)", opts.device);
    if (srcfd >= 0 && close(srcfd))
        err(1, "could not close %s (?)", opts.file);
    return 0;
}
