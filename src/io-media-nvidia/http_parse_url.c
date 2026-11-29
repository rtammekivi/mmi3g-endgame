/* asmtree-cflags: -gcc=2.95 -O2 -fno-force-mem */
/* asmtree-syms: memset=0x08045954 memccpy=0x08045654 strchr=0x08045d50 strstr=0x080456cc strcpy=0x08044fb8 strcat=0x080455a0 atoi=0x08045ca8 */
void *memset(void *d, int c, unsigned n);
void *memccpy(void *d, const void *s, int c, unsigned n);
char *strchr(const char *s, int c);
char *strstr(const char *s, const char *n);
char *strcpy(char *d, const char *s);
char *strcat(char *d, const char *s);
int atoi(const char *s);

extern const char s_dslash[] __asm__("s_082a3540");
extern const char s_slash[] __asm__("s_082a3544");

int FUN_0808c2c0(const char *url, char *host, char *path, int *portp)
{
	char buf[256];
	int port;
	char *p = 0;

	memset(buf, 0, 256);
	port = 80;
	if (!memccpy(buf, url, 0, 256))
		buf[255] = 0;
	while ((p = strchr(buf, ',')) != 0)
		*p = 0;
	p = strstr(buf, s_dslash);
	if (!p)
		p = buf;
	else
		p += 2;
	if (!strchr(p, '/'))
		strcat(buf, s_slash);
	strcpy(host, p);
	p = strchr(p, '/');
	if (path)
		strcpy(path, p);
	p = strchr(host, ':');
	if (p) {
		if (strchr(host, '/') < p)
			*strchr(host, '/') = 0;
		else {
			port = atoi(p + 1);
			*p = 0;
		}
	}
	p = strchr(host, '/');
	if (p)
		*p = 0;
	*portp = port;
	if (*host)
		return 0;
	return -1;
}
