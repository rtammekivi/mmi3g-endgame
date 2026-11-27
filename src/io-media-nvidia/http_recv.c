/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: TimerTimeout=0x08045dd4 recv=0x080458dc */
int TimerTimeout(int id, int flags, void *notify, unsigned long long *ntime, unsigned long long *otime);
int recv(int fd, void *buf, int len, int flags);

int FUN_0808c220(char *buf, int len, int fd)
{
	int total = 0;
	unsigned long long t;
	int n;

	while (len > 0) {
		t = 2000000000;
		TimerTimeout(0, 80, 0, &t, 0);
		n = recv(fd, buf + total, len, 0);
		if (n <= 0)
			break;
		len -= n;
		total += n;
	}
	return total;
}
