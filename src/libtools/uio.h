struct uio_rec {
    int type;
    int swap;
    int limit;
    int remain;
    int version;
    int error;
    int fd;
    char *buf;
    int size;
    int pos;
};
