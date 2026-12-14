int open(const char *path, int flags, ...);
int read(int fd, void *buf, unsigned n);
int close(int fd);
int sprintf(char *s, const char *fmt, ...);
void iom_dbg_line(const char *line, int len);

int aa_vip_w(int w, int h);
int aa_vmode_w(int w, int h);
int aa_vip_stale(int w);

int aa_vip_width = 0;

static int vcap_mode(void)
{
    char c = '1';
    int fd = open("/fs/tmpfs/aa_vcap800", 0);
    if (fd >= 0) {
        if (read(fd, &c, 1) != 1)
            c = 0;
        close(fd);
    }
    return c == '1' ? 1 : c == '2' ? 2 : 0;
}

int aa_vip_w(int w, int h)
{
    char line[64];
    int r = vcap_mode() && w > 720 && w <= 800 ? w : 720;
    iom_dbg_line(line, sprintf(line, "vcap %dx%d vip %d\n", w, h, r));
    return r;
}

int aa_vip_stale(int w)
{
    int want = vcap_mode() && w > 720 && w <= 800 ? w : 720;
    return want != (aa_vip_width ? aa_vip_width : 720);
}

int aa_vmode_w(int w, int h)
{
    char line[64];
    int r = vcap_mode() == 2 && w >= 720 && w < 800 ? 800 : w;
    iom_dbg_line(line, sprintf(line, "vmode %dx%d -> %d\n", w, h, r));
    return r;
}
