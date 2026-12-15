struct stat {
    char _opaque[72];
};

int printf(const char *format, ...);
int sprintf(char *s, const char *format, ...);
int system(const char *cmd);
int stat(const char *path, struct stat *buf);

int main(int argc, char *argv[])
{
    struct stat st;
    char cmd[256];
    char *src;

    if (argc < 4) {
        printf("Usage %s Source1 Source2 Destination\n");
        return -1;
    }
    if (stat(argv[1], &st) == 0) {
        src = argv[1];
    } else if (stat(argv[2], &st) == 0) {
        src = argv[2];
    } else {
        return -1;
    }
    sprintf(cmd, "ln -f -Ps %s %s", src, argv[3]);
    system(cmd);
    return 0;
}
