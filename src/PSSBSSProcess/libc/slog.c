/* cflags: -gcc=2.95 -O2 -fno-delayed-branch -msmallpools */
#include <stdio.h>
#include <stdlib.h>
#include <alloca.h>
#include <fcntl.h>
#include <stdarg.h>
#include <unistd.h>
#include <errno.h>
#include <pthread.h>
#include <sys/iomsg.h>
#include <sys/sysmsg.h>
#include <sys/neutrino.h>
#include <sys/slog.h>

extern int slog_fd __asm__("d_083b74c0");
extern pthread_mutex_t slog_mux __asm__("d_083b74c4");

static ssize_t slogsend(iov_t iov[], int nparts, int nbytes)
{

	union {
		io_write_t	wr;
		sys_log_t	log;
	} 						msg;
	ssize_t					len;
	int						tried_proc, ret;

	msg.wr.i.combine_len = sizeof msg.wr.i;
	msg.wr.i.xtype = _IO_XTYPE_NONE;
	msg.wr.i.nbytes = nbytes;
	msg.wr.i.zero = 0;
	SETIOV(iov + 0, &msg.wr.i, sizeof msg.wr.i);

	tried_proc = 0;
	if((ret = pthread_mutex_lock(&slog_mux)) != EOK) {
		errno = ret;
		return -1;
	}
	for( ;; ) { 
		msg.wr.i.type = (slog_fd == SYSMGR_COID) ? _SYS_LOG : _IO_WRITE;
		len = MsgSendv(slog_fd, iov, nparts + 1, 0, 0);
		if(len != -1) break;
		if((errno != ENOSYS) && (errno != EBADF)) break;

		if(slog_fd != SYSMGR_COID) {
			close(slog_fd);
			slog_fd = SYSMGR_COID;
			if(tried_proc) break;
			tried_proc = 1;
		} else {
			slog_fd = open("/dev/slog", O_WRONLY);
			if(slog_fd == -1) break;
		}
	}
	pthread_mutex_unlock(&slog_mux);

	return(len);
}

ssize_t slogb(int opcode, int severity, void *data, int size)
{
	iov_t		iov[3];
	int			buf[_SLOG_HDRINTS];

	buf[0] = severity;
	buf[1] = opcode;
	SETIOV(iov + 1, &buf[0], sizeof buf);
	SETIOV(iov + 2, data, size);

	return(slogsend(iov, 2, GETIOVLEN(iov + 1) + GETIOVLEN(iov + 2)));
}

ssize_t slogi(int opcode, int severity, int nargs, ...)
{
	iov_t		iov[3];
	int			buf[_SLOG_HDRINTS];
	int			i;
	int			data[32];
	va_list		arglist;

	if(nargs >  (sizeof(data)/sizeof(*data))) {
		errno = EINVAL;
		return -1;
	}

	va_start(arglist, nargs);
	for(i = 0 ; i < nargs ; ++i) {
		data[i] = va_arg(arglist, int);
	}
	va_end(arglist);

	buf[0] = severity;
	buf[1] = opcode;
	SETIOV(iov + 1, &buf[0], sizeof buf);
	SETIOV(iov + 2, data, nargs * sizeof(int));

	return(slogsend(iov, 2, GETIOVLEN(iov + 1) + GETIOVLEN(iov + 2)));
}

ssize_t vslogf(int opcode, int severity, const char *fmt, va_list arglist)
{
	iov_t			iov[2];
	int			*buf;
	int			n, avail, tot;
	char			*start;
	va_list			va_new;

		if(__stackavail() < (_SLOG_MAXSIZE + 1024)) {
		va_copy(va_new, arglist);
		avail = vsnprintf(NULL, 0, fmt, va_new);
		va_end(va_new);

		if(avail == -1)
			return -1;

		avail++; 		avail = min(avail, _SLOG_MAXSIZE - _SLOG_HDRINTS * sizeof(int));
		tot = avail + _SLOG_HDRINTS * sizeof(int);
	}
	else {
		tot = _SLOG_MAXSIZE;
		avail = tot - _SLOG_HDRINTS * sizeof(int);
	}

	if((buf = alloca(tot)) == NULL) {
		errno = ENOMEM;
		return -1;
	}

	start = (char *)(&buf[_SLOG_HDRINTS]);

	if((n = vsnprintf(start, avail, fmt, arglist)) == -1)
		return -1;

		n = min(n + 1, avail);

		if(severity & _SLOG_TEXTBIT) {
		start[n - 1] = '\n';   		write(STDERR_FILENO, start, n);
		start[n - 1] = '\0';   	}

	buf[0] = severity | _SLOG_TEXTBIT;
	buf[1] = opcode;
	SETIOV(iov + 1, buf, n + _SLOG_HDRINTS * sizeof(int));

	return(slogsend(iov, 1, GETIOVLEN(iov + 1)));
}

ssize_t slogf(int opcode, int severity, const char *fmt, ...)
{
	ssize_t		ret;
	va_list		arglist;

	va_start(arglist, fmt);
	ret = vslogf(opcode, severity, fmt, arglist);
	va_end(arglist);

	return(ret);
}
