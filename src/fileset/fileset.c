#include "qnx.h"

#define MAX_FILES 256

struct chkent {
    time_t mtime;
    off_t size;
    char name[56];
};

struct check {
    unsigned crc;
    unsigned nfiles;
    unsigned spare[2];
    struct chkent files[MAX_FILES];
};

int fsys_type(int fd);
int copy_paddr(int fd, off64_t off, int len, paddr64_t paddr, int write);
int copy_files(char *src, char *dst, struct check *chk, int cmd);
int copy_file(char *src, char *dst, struct chkent *ent, int cmd);
int makedir(char *dir);
int check_load(char *fname, struct check *chk);
int check_save(char *fname, struct check *chk);
int check_build(char *dir, struct check *chk, char *chkfile, char **patterns);
unsigned crc32(void *buf, int len);

char *usage =
    "fileset [options] save   prmdir tmpdir\n"
    "fileset [options] load   prmdir tmpdir\n"
    "fileset [options] test   prmdir tmpdir\n"
    "Options:\n"
    " -b dir      Use this dir as a backup on load if check file is bad/missing\n"
    " -c fname    Use fname for check file (default: _FILESET_).\n"
    " -p pattern  Patterns (up to 16 -p's) to define a file set (default: \"*\").\n"
    " -v          Be verbose. Each v increases verbosity.\n"
    " -x          Check for file changes before saving.  Default is always copy.\n"
    " -6          Limit DMA so it does not cross a 64K boundary.\n";

int validate_save = 0;
int Verbose;
int Makedir;
int X86;
int Cmd;
char *Backup;
char *Chkfile;
char *Pattern[16];
struct check Check;

int main(int argc, char *argv[])
{
    int c;
    int ret = 0;
    int npat;
    char path[1024];
    struct stat st;
    char *flush = calloc(1, 0x8000);

    if (Verbose)
        printf("Flushed SH4 cache.\n");
    Pattern[npat = 0] = "*";
    Verbose = 0;
    Chkfile = "_FILESET_";
    while ((c = getopt(argc, argv, "b:c:mp:v6x")) != -1) {
        switch (c) {
        case 'b':
            Backup = optarg;
            break;
        case 'c':
            Chkfile = optarg;
            break;
        case 'm':
            Makedir++;
            break;
        case 'p':
            Pattern[npat++] = optarg;
            break;
        case 'v':
            Verbose++;
            break;
        case 'x':
            validate_save = 1;
            break;
        case '6':
            X86++;
            break;
        default:
            exit(EINVAL);
        }
    }
    if (argc - optind != 3) {
        printf("%s", usage);
        exit(EINVAL);
    }
    switch (Cmd = tolower(argv[optind][0])) {
    case 's':
        sprintf(path, "%s/%s", argv[optind + 1], Chkfile);
        if (stat(path, &st) == -1 || check_load(path, &Check) != 0) {
            if ((ret = check_build(argv[optind + 2], &Check, Chkfile, Pattern)) != 0)
                exit(ret);
        }
        unlink(path);
        if (Makedir && (ret = makedir(argv[optind + 1])) != 0)
            exit(ret);
        if ((ret = copy_files(argv[optind + 2], argv[optind + 1], &Check, Cmd)) != 0)
            exit(ret);
        if ((ret = check_save(path, &Check)) != 0)
            exit(ret);
        break;
    case 'l':
    case 't':
        while (argv[optind + 1]) {
            sprintf(path, "%s/%s", argv[optind + 1], Chkfile);
            if ((ret = check_load(path, &Check)) != 0) {
                if (Verbose && Backup)
                    printf("Load from backup %s\n", Backup);
            } else {
                if (Cmd == 't')
                    break;
                if (Makedir && (ret = makedir(argv[optind + 2])) != 0)
                    exit(ret);
                if ((ret = copy_files(argv[optind + 1], argv[optind + 2], &Check, Cmd)) == 0)
                    break;
            }
            argv[optind + 1] = Backup;
            Backup = NULL;
        }
        exit(ret);
        break;
    }
    exit(0);
}

int fsys_type(int fd)
{
    struct fs_paddrs paddrs;
    struct fs_directio dio;

    paddrs.offset = -1;
    if (devctl(fd, DCMD_FSYS_PADDRS, &paddrs, sizeof(paddrs), NULL) == 0)
        return 0;
    memset(&dio, 0, sizeof(dio));
    dio.flags = DIRECTIO_READ;
    if (devctl(fd, DCMD_FSYS_DIRECT_IO, &dio, sizeof(dio), NULL) == 0)
        return 1;
    return 2;
}

int copy_paddr(int fd, off64_t off, int len, paddr64_t paddr, int write)
{
    int done = 0;
    int n;
    int ret;
    struct fs_directio dio;

    while (len > 0) {
        if (X86) {
            n = 0x10000 - ((paddr + done) & 0xffff);
            if (n == 0x10000)
                n -= 512;
            n = n > 0x10000 ? 0x10000 : n;
        } else {
            n = 0x10000;
        }
        n = len > n ? n : len;
        n = (n + 511) & ~511;
        dio.flags = write ? DIRECTIO_WRITE : DIRECTIO_READ;
        dio.offset = off + done;
        dio.nbytes = n;
        dio.paddr = paddr + done;
        dio.reserved = 0;
        if (Verbose > 2)
            fprintf(stderr, "      %lld,%d to PADDR %llx\n", off + done, n, paddr + done);
        if ((ret = devctl(fd, DCMD_FSYS_DIRECT_IO, &dio, sizeof(dio), NULL)) != 0) {
            fprintf(stderr, "DIO %lld,%d %llx - %s\n", off + done, n, paddr + done, strerror(ret));
            return ret;
        }
        done += n;
        len -= n;
    }
    return 0;
}

int copy_files(char *src, char *dst, struct check *chk, int cmd)
{
    int i;
    int ret;
    char path[1024];

    for (i = 0; i < chk->nfiles; i++) {
        if ((ret = copy_file(src, dst, &chk->files[i], cmd)) != 0) {
            for (; i >= 0; i--) {
                sprintf(path, "%s/%s", dst, chk->files[i].name);
                if (Verbose)
                    printf("Remove %s\n", path);
                unlink(path);
            }
            return ret;
        }
    }
    return 0;
}

int copy_file(char *src, char *dst, struct chkent *ent, int cmd)
{
    char path[1024];
    int fdin;
    int fdout;
    int typein;
    int typeout;
    int nread;
    int i;
    int nvec;
    int ret;
    off64_t off;
    struct fs_paddrs paddrs;
    struct stat st;
    off64_t size;

    sprintf(path, "%s/%s", src, ent->name);
    if ((fdin = open(path, O_RDONLY)) == -1) {
        fprintf(stderr, "Unable to open %s - %s\n", path, strerror(errno));
        return errno;
    }
    typein = fsys_type(fdin);
    if (fstat(fdin, &st) == -1) {
        fprintf(stderr, "Unable to stat %s/%s - %s\n", src, ent->name, strerror(ret));
        return errno;
    }
    if (cmd == 's') {
        if (st.st_size == ent->size && st.st_mtime == ent->mtime && validate_save) {
            if (Verbose)
                printf("Skip %s/%s to %s/%s (%d %d)\n", src, ent->name, dst, ent->name, typein, typeout);
            close(fdin);
            return 0;
        }
        ent->size = st.st_size;
        ent->mtime = st.st_mtime;
    } else if (st.st_size != ent->size || st.st_mtime != ent->mtime) {
        fprintf(stderr, "File %s does not match check file.\n", path);
        close(fdin);
        return EINVAL;
    }
    sprintf(path, "%s/%s", dst, ent->name);
    if ((fdout = open(path, O_RDWR | O_CREAT, 0666)) == -1) {
        close(fdin);
        fprintf(stderr, "Unable to open %s - %s\n", path, strerror(errno));
        return errno;
    }
    typeout = fsys_type(fdout);
    if (Verbose)
        printf("Copy %s/%s to %s/%s (%d %d)\n", src, ent->name, dst, ent->name, typein, typeout);
    if (typein + typeout == 1) {
        int n;

        size = st.st_size;
        if (size == 0) {
            close(fdin);
            close(fdout);
            return 0;
        }
        if (typeout != 0 || devctl(fdout, DCMD_FSYS_PREALLOC, &size, sizeof(size), NULL) != 0) {
            devctl(fdout, DCMD_FSYS_PREGROW_FILE, &size, sizeof(size), NULL);
            if (ftruncate64(fdout, size) == -1) {
                fprintf(stderr, "Unable to truncate %s/%s to %lld - %s\n", src, ent->name, size, strerror(ret));
                return errno;
            }
        }
        for (off = 0, nvec = 1; nvec;) {
            paddrs.offset = off;
            paddrs.mode = typein == 0 ? 1 : 2;
            if ((ret = devctl(typein == 0 ? fdin : fdout, DCMD_FSYS_PADDRS, &paddrs, sizeof(paddrs), &nvec)) != 0) {
                fprintf(stderr, "Unable to get paddrs - %s\n", strerror(ret));
                return ret;
            }
            if (Verbose > 1)
                printf("   Nvec %d\n", nvec);
            for (i = 0; i < nvec; i++) {
                n = size - off > paddrs.vec[i].nbytes ? paddrs.vec[i].nbytes : size - off;
                if (Verbose > 1)
                    printf("   %lld,%d to PADDR %llx\n", off, n, paddrs.vec[i].paddr);
                if ((ret = copy_paddr(typein == 1 ? fdin : fdout, off, n, paddrs.vec[i].paddr, typeout == 1)) != 0)
                    return ret;
                off += paddrs.vec[i].nbytes;
            }
        }
    } else {
        char *buf;

        buf = alloca(0x10000);
        while ((nread = read(fdin, buf, 0x10000)) > 0) {
            if (write(fdout, buf, nread) != nread) {
                fprintf(stderr, "Error on write %s/%s - %s\n", dst, ent->name, strerror(ret));
                return EIO;
            }
        }
    }
    if (Cmd == 's')
        fsync(fdout);
    close(fdin);
    close(fdout);
    {
        struct utimbuf ut;

        ut.modtime = st.st_mtime;
        ut.actime = st.st_atime;
        utime(path, &ut);
    }
    return 0;
}

int makedir(char *dir)
{
    struct stat st;
    char *p;

    if (stat(dir, &st) != -1 && S_ISDIR(st.st_mode))
        return 0;
    if (Verbose)
        printf("Creating destination dir %s\n", dir);
    for (p = dir + (*dir == '/'); p;) {
        if ((p = strchr(p, '/')))
            *p = '\0';
        if (stat(dir, &st) == -1 && mkdir(dir, 0666) == -1) {
            fprintf(stderr, "Unable to create dir %s\n", dir);
            return errno;
        }
        if (p)
            *p++ = '/';
    }
    return 0;
}

int check_load(char *fname, struct check *chk)
{
    int fd;
    int n;

    if ((fd = open(fname, O_RDONLY)) == -1) {
        fprintf(stderr, "Unable to open %s - %s\n", fname, strerror(errno));
        return errno;
    }
    n = read(fd, chk, sizeof(*chk));
    if (chk->nfiles == 0 || chk->nfiles > MAX_FILES || n != chk->nfiles * sizeof(struct chkent) + 16
        || crc32(&chk->nfiles, n - 4) != chk->crc) {
        fprintf(stderr, "%s - Invalid or 'zero list' check file.\n", fname);
        return EINVAL;
    }
    close(fd);
    return 0;
}

int check_save(char *fname, struct check *chk)
{
    int fd;
    int n;

    if (chk->nfiles == 0) {
        errno = EINVAL;
        fprintf(stderr, "Zero file list, nothing to backup! (%d)\n", errno);
        return errno;
    }
    if (Verbose)
        printf("Creating chkfile %s\n", fname);
    if ((fd = open(fname, O_WRONLY | O_CREAT | O_TRUNC, 0666)) == -1) {
        fprintf(stderr, "Unable to create %s - %s\n", fname, strerror(errno));
        return errno;
    }
    fsync(fd);
    n = chk->nfiles * sizeof(struct chkent) + 16;
    chk->crc = crc32(&chk->nfiles, n - 4);
    if (write(fd, chk, n) != n) {
        fprintf(stderr, "Unable to write check file - %s\n", strerror(errno));
        return errno;
    }
    fsync(fd);
    close(fd);
    return 0;
}

int check_build(char *dir, struct check *chk, char *chkfile, char **patterns)
{
    struct dirent *de;
    DIR *d;
    int i = 0;

    if ((d = opendir(dir)) == NULL) {
        fprintf(stderr, "Unable to open %s - %s\n", dir, strerror(errno));
        return errno;
    }
    while ((de = readdir(d)) != NULL) {
        i = 0;
        if (strcmp(de->d_name, ".") == 0 || strcmp(de->d_name, "..") == 0)
            continue;
        if (strcmp(de->d_name, chkfile) == 0)
            continue;
        for (; patterns[i]; i++) {
            if (fnmatch(patterns[i], de->d_name, 0) == 0)
                break;
        }
        if (patterns[i] == NULL)
            continue;
        if (chk->nfiles >= MAX_FILES) {
            fprintf(stderr, "More than %d files.\n", MAX_FILES);
            return ENFILE;
        }
        strcpy(chk->files[chk->nfiles].name, de->d_name);
        chk->nfiles++;
    }
    if (chk->nfiles == 0) {
        fprintf(stderr, "No files to backup found in %s\n", dir);
        return ENOENT;
    }
    return 0;
}

static const unsigned crctab32[256] = {
    0x00000000, 0x04c11db7, 0x09823b6e, 0x0d4326d9, 0x130476dc, 0x17c56b6b,
    0x1a864db2, 0x1e475005, 0x2608edb8, 0x22c9f00f, 0x2f8ad6d6, 0x2b4bcb61,
    0x350c9b64, 0x31cd86d3, 0x3c8ea00a, 0x384fbdbd, 0x4c11db70, 0x48d0c6c7,
    0x4593e01e, 0x4152fda9, 0x5f15adac, 0x5bd4b01b, 0x569796c2, 0x52568b75,
    0x6a1936c8, 0x6ed82b7f, 0x639b0da6, 0x675a1011, 0x791d4014, 0x7ddc5da3,
    0x709f7b7a, 0x745e66cd, 0x9823b6e0, 0x9ce2ab57, 0x91a18d8e, 0x95609039,
    0x8b27c03c, 0x8fe6dd8b, 0x82a5fb52, 0x8664e6e5, 0xbe2b5b58, 0xbaea46ef,
    0xb7a96036, 0xb3687d81, 0xad2f2d84, 0xa9ee3033, 0xa4ad16ea, 0xa06c0b5d,
    0xd4326d90, 0xd0f37027, 0xddb056fe, 0xd9714b49, 0xc7361b4c, 0xc3f706fb,
    0xceb42022, 0xca753d95, 0xf23a8028, 0xf6fb9d9f, 0xfbb8bb46, 0xff79a6f1,
    0xe13ef6f4, 0xe5ffeb43, 0xe8bccd9a, 0xec7dd02d, 0x34867077, 0x30476dc0,
    0x3d044b19, 0x39c556ae, 0x278206ab, 0x23431b1c, 0x2e003dc5, 0x2ac12072,
    0x128e9dcf, 0x164f8078, 0x1b0ca6a1, 0x1fcdbb16, 0x018aeb13, 0x054bf6a4,
    0x0808d07d, 0x0cc9cdca, 0x7897ab07, 0x7c56b6b0, 0x71159069, 0x75d48dde,
    0x6b93dddb, 0x6f52c06c, 0x6211e6b5, 0x66d0fb02, 0x5e9f46bf, 0x5a5e5b08,
    0x571d7dd1, 0x53dc6066, 0x4d9b3063, 0x495a2dd4, 0x44190b0d, 0x40d816ba,
    0xaca5c697, 0xa864db20, 0xa527fdf9, 0xa1e6e04e, 0xbfa1b04b, 0xbb60adfc,
    0xb6238b25, 0xb2e29692, 0x8aad2b2f, 0x8e6c3698, 0x832f1041, 0x87ee0df6,
    0x99a95df3, 0x9d684044, 0x902b669d, 0x94ea7b2a, 0xe0b41de7, 0xe4750050,
    0xe9362689, 0xedf73b3e, 0xf3b06b3b, 0xf771768c, 0xfa325055, 0xfef34de2,
    0xc6bcf05f, 0xc27dede8, 0xcf3ecb31, 0xcbffd686, 0xd5b88683, 0xd1799b34,
    0xdc3abded, 0xd8fba05a, 0x690ce0ee, 0x6dcdfd59, 0x608edb80, 0x644fc637,
    0x7a089632, 0x7ec98b85, 0x738aad5c, 0x774bb0eb, 0x4f040d56, 0x4bc510e1,
    0x46863638, 0x42472b8f, 0x5c007b8a, 0x58c1663d, 0x558240e4, 0x51435d53,
    0x251d3b9e, 0x21dc2629, 0x2c9f00f0, 0x285e1d47, 0x36194d42, 0x32d850f5,
    0x3f9b762c, 0x3b5a6b9b, 0x0315d626, 0x07d4cb91, 0x0a97ed48, 0x0e56f0ff,
    0x1011a0fa, 0x14d0bd4d, 0x19939b94, 0x1d528623, 0xf12f560e, 0xf5ee4bb9,
    0xf8ad6d60, 0xfc6c70d7, 0xe22b20d2, 0xe6ea3d65, 0xeba91bbc, 0xef68060b,
    0xd727bbb6, 0xd3e6a601, 0xdea580d8, 0xda649d6f, 0xc423cd6a, 0xc0e2d0dd,
    0xcda1f604, 0xc960ebb3, 0xbd3e8d7e, 0xb9ff90c9, 0xb4bcb610, 0xb07daba7,
    0xae3afba2, 0xaafbe615, 0xa7b8c0cc, 0xa379dd7b, 0x9b3660c6, 0x9ff77d71,
    0x92b45ba8, 0x9675461f, 0x8832161a, 0x8cf30bad, 0x81b02d74, 0x857130c3,
    0x5d8a9099, 0x594b8d2e, 0x5408abf7, 0x50c9b640, 0x4e8ee645, 0x4a4ffbf2,
    0x470cdd2b, 0x43cdc09c, 0x7b827d21, 0x7f436096, 0x7200464f, 0x76c15bf8,
    0x68860bfd, 0x6c47164a, 0x61043093, 0x65c52d24, 0x119b4be9, 0x155a565e,
    0x18197087, 0x1cd86d30, 0x029f3d35, 0x065e2082, 0x0b1d065b, 0x0fdc1bec,
    0x3793a651, 0x3352bbe6, 0x3e119d3f, 0x3ad08088, 0x2497d08d, 0x2056cd3a,
    0x2d15ebe3, 0x29d4f654, 0xc5a92679, 0xc1683bce, 0xcc2b1d17, 0xc8ea00a0,
    0xd6ad50a5, 0xd26c4d12, 0xdf2f6bcb, 0xdbee767c, 0xe3a1cbc1, 0xe760d676,
    0xea23f0af, 0xeee2ed18, 0xf0a5bd1d, 0xf464a0aa, 0xf9278673, 0xfde69bc4,
    0x89b8fd09, 0x8d79e0be, 0x803ac667, 0x84fbdbd0, 0x9abc8bd5, 0x9e7d9662,
    0x933eb0bb, 0x97ffad0c, 0xafb010b1, 0xab710d06, 0xa6322bdf, 0xa2f33668,
    0xbcb4666d, 0xb8757bda, 0xb5365d03, 0xb1f740b4
};

unsigned crc32(void *buf, int len)
{
    unsigned crc = 0;
    unsigned char *p;
    unsigned char *end = (p = buf) + len;

    while (p < end)
        crc = (crc << 8) ^ crctab32[(crc >> 24) ^ *p++];
    return crc;
}
