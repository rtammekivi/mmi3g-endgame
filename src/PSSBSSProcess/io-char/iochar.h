

#ifndef IOCHAR_H
#define IOCHAR_H

#include <termios.h>
#include <atomic.h>
#include <errno.h>
#include <sys/slog.h>

struct ttydev_entry;

#define IOFUNC_ATTR_T		struct ttydev_entry
#include <sys/iofunc.h>
#include <sys/pm.h>
#include <ps/ps.h>

#ifndef __PLATFORM_H_INCLUDED
#include <sys/platform.h>
#endif


__BEGIN_DECLS

#define EVENT_QUEUED		0x0000001
#define EVENT_SIGBRK		0x0000002
#define EVENT_SIGHUP		0x0000004
#define EVENT_TTO			0x0000008
#define EVENT_READ			0x0000010
#define EVENT_WRITE			0x0000020
#define EVENT_DRAIN			0x0000040
#define EVENT_TIMEOUT		0x0000080
#define EVENT_NOTIFY_INPUT	0x0000100
#define EVENT_NOTIFY_OUTPUT	0x0000200
#define EVENT_NOTIFY_OBAND	0x0000400
#define EVENT_CARRIER		0x0000800
#define EVENT_SIGQUIT		0x0004000
#define EVENT_SIGSUSP		0x0008000

#define OHW_PAGED			0x0001000
#define IHW_PAGED			0x0002000
#define OSW_PAGED			0x0001000
#define ISW_PAGED			0x0002000
#define EDIT_INSERT			0x0010000
#define EDIT_PREFIX			0x0020000
#define OBAND_DATA			0x0040000
#define LOSES_TX_INTR		0x0080000
#define TIMER_ACTIVE		0x0100000
#define TIMER_KEEP			0x0200000
#define NOTTY				0x0400000
#define NL_INSERT			0x0800000
#define ISAPTY				0x1000000
#define DEV_ACTIVE			0x2000000
#define LITERAL				0x4000000
#define FIRST_TIME_ALONE	0x8000000

#define  OSW_PAGED_OVERRIDE  0x0000001

enum {
	TTI_BREAK    = 0x100,
	TTI_OVERRUN  = 0x200,
	TTI_FRAME    = 0x300,
	TTI_PARITY   = 0x400,
	TTI_CARRIER  = 0x500,
	TTI_HANGUP   = 0x600,
	TTI_OHW_STOP = 0x700,
	TTI_OHW_CONT = 0x800,
	TTI_OSW_STOP = 0x900,
	TTI_OSW_CONT = 0xa00,
	TTI_QUIT     = 0xb00,
	TTI_SUSP     = 0xc00,
	TTI_INTR     = 0xd00
	};

enum {
	TTO_DATA,
	TTO_STTY,
	TTO_CTRL,
	TTO_EVENT,
	TTO_LINESTATUS
	};

enum {
	TTC_INIT_PROC,
	TTC_INIT_CC,
	TTC_INIT_START,
	TTC_INIT_RAW,
	TTC_INIT_EDIT,
	TTC_INIT_ATTACH,
	TTC_SET_OPTION,
	TTC_TIMER_QUEUE,
	TTC_INIT_PTY,
	TTC_INIT_TTYNAME,
	TTC_TTY_DETACH,
	TTC_INIT_POWER
	};

#define NUMBER_DEV_FROM_INODE	0x80000000
#define NUMBER_DEV_1_BASED		0x40000000
#define NUMBER_DEV_FROM_USER	0x20000000
#define INODE_DEV_FROM_USER		0x01000000
#define USE_GENERIC_CLASS		0x00800000

#if 0
#define dev_lock(dev)		(InterruptLock(&(dev)->lock))
#define dev_unlock(dev)		(InterruptUnlock(&(dev)->lock))
#else
#define dev_lock(dev)		(InterruptLock(&ttyctrl.lock))
#define dev_unlock(dev)		(InterruptUnlock(&ttyctrl.lock))
#endif

#define IO_CHAR_COMMON_OPTIONS	"eEfFsSC:I:O:o:"
#define IO_CHAR_SERIAL_OPTIONS	IO_CHAR_COMMON_OPTIONS "b:"
#define IO_CHAR_DEFAULT_BITSIZE 12
#define IO_CHAR_PMM_NAME_MAX	256
#define IO_CHAR_USEC_PER_SEC 	1000000

#define SET_INODE_NUMBER(x)		((x) & 0x3ff)
#define GET_INODE_NUMBER(x)		((x) & 0x3ff)
#define SET_NAME_NUMBER(x)		(((x) & 0x3ff) << 10)
#define GET_NAME_NUMBER(x)		(((x) >> 10) & 0x3ff)

#define PWR_INIT_DRVREG			0x0000001
#define PWR_INIT_DRVPSTORE		0x0000002
#define PWR_INIT_DRVSAVE		0x0000004
#define PWR_INIT_DRVOVERRIDE	0x0000008
#define PWR_INIT_DRVNOFLOWCTL	0x0000010
#define PWR_INIT_NOPMM			0x0001000

#define PWR_WAITING_DRAIN		0x0000001
#define PWR_FLOW_PAGED			0x0000002
#define PWR_EVENT_DEVCTL		0x0001000
#define PWR_EVENT_DEVWAKEUP		0x0002000

#define PM_MODE_HW_NONE			0x0000000
#define PM_MODE_HW_TX			0x0000001
#define PM_MODE_HW_RX			0x0000002
#define PM_MODE_HW_CTRL			0x0000004
#define PM_MODE_HW_REGREAD		0x0000008
#define PM_MODE_HW_REGWRITE		0x0000010
#define PM_MODE_HW_ALL 			0xFFFFFFF
#define PM_MODE_HW_RXTX			(PM_MODE_HW_RX | PM_MODE_HW_TX)
#define PM_MODE_HW_REG 			(PM_MODE_HW_REGREAD | PM_MODE_HW_REGWRITE)
#define PM_MODE_HW_DRAIN		(PM_MODE_HW_REGREAD | PM_MODE_HW_TX)
#define PM_MODE_HW_OFF 			PM_MODE_HW_NONE
#define PM_MODE_HW_ACTIVE		PM_MODE_HW_ALL

#define OBUF_SAFETY   5

typedef struct ttyinit_entry {
	_Paddr64t		port;
	unsigned		port_shift;
	unsigned		intr;
	int				baud;
	int				isize;
	int				osize;
	int				csize;
	int				c_cflag;
	int				c_iflag;
	int				c_lflag;
	int				c_oflag;
	int				fifo;
	int				clk;
	int				div;
	char			name[TTY_NAME_MAX];
	char			*pmm_parent;
	unsigned		pmflags;
	int				verbose;
	int				highwater;
} TTYINIT;

typedef struct pm_dev {
    struct pm_dev   		*next;
	struct ttydev_entry 	*dev;
} PM_DEV;

typedef struct ttybuf_entry {
	int			 	cnt;
	int			 	size;
	unsigned char	*buff;
	unsigned char	*head;
	unsigned char	*tail;
} TTYBUF;

typedef struct chario_entry {
	dispatch_t		*dpp;
	int				coid;
	int				timerid;
	int 			pm_pulse;
	unsigned		max_devs;
	unsigned		num_devs;
	struct sigevent	event;
	struct sigevent	timer;
	struct ttydev_entry	*timer_list;
	unsigned		num_events;
	struct ttydev_entry	**event_queue;
	intrspin_t		lock;
	PM_DEV  		*pm_dev_list;
	unsigned		flags;
} TTYCTRL;

typedef struct ttywait_entry {
	struct ttywait_entry 	*next;
	int			rcvid;
	int			scoid;
	int			coid;
	int			offset;
} TTYWAIT;

typedef struct ttyinitpty_entry {
	TTYWAIT *(*wait_add)(TTYWAIT **, resmgr_context_t *, int);
} TTYINITPTY;

typedef struct psdata_entry {
	int						c_cflag;
	int						c_iflag;
	int						c_lflag;
	int						c_oflag;
    cc_t			 		c_cc[NCCS];
	int			 			baud;
} PSDATA;

typedef struct ttyinitpower_entry {
	pmd_setpower_t          setpower;
	void 					(*devstate)(struct ttydev_entry *ttydev);
	pmd_mode_attr_t         *modes;
	int                     nmodes;
	pm_power_mode_t         init_mode;
	char					*pmm_parent;
	uint64_t 				psunique;
	void 					*psdata;
	size_t 					pssize;
} TTYINITPOWER;

typedef struct ttypstore_entry {
	ps_handle_t 			*hdl;
	int						instance;
	void 					*data;
	size_t 					size;
} TTYPSTORE;

typedef struct ttypower_entry {
	pmd_attr_t              pmd;
	struct sigevent 		event;
	pmd_setpower_t 			iochar_setpower;
	pmd_setpower_t 			driver_setpower;
	void 					(*devstate)(struct ttydev_entry *ttydev);
	pmd_mode_attr_t 		*modes;
	int 					nmodes;
	pm_power_mode_t 		init_mode;
	unsigned 				init_flags;
	volatile unsigned 		flags;
	char					*pmm_parent;
	char					pmm_name[IO_CHAR_PMM_NAME_MAX];
	ps_objid_t 				psid;
	TTYPSTORE				*pschar;
	TTYPSTORE				*psdev;
} TTYPOWER;

typedef struct ttydev_entry {
	iofunc_attr_t			attr;
	iofunc_mount_t			mount;
	TTYPOWER 				power;
	TTYWAIT					*waiting_read;
	TTYWAIT					*waiting_write;
	TTYWAIT					*waiting_drain;
	TTYWAIT					*waiting_devctl;
	int						c_cflag;
	int						c_iflag;
	int						c_lflag;
	int						c_oflag;
	volatile unsigned		flags;
	volatile unsigned		xflags;
	volatile unsigned		eflags;
	volatile unsigned		lflags;
	int						verbose;
	int						bcnt;
	int						fwdcnt;
	struct ttydev_entry		*timer;
	int			 			timeout;
	int			 			timeout_reset;
	union {

		uint64_t			tmrs;
		struct {
			char 			drn_tmr;
			char 			tx_tmr;
			char 			brk_tmr;
			char 			dtr_tmr;
			char 			spare_tmr;
			char 			rsvd1;
			char 			rsvd2;
			char 			rsvd3;
		}	s;
	} 		un;
	pid_t					brkpgrp;
	pid_t			 		huppid;
    cc_t			 		c_cc[NCCS];
	unsigned char		 	fifo;
	unsigned char		 	fwd;
	unsigned char		 	prefix_cnt;
	unsigned char		 	oband_data;
	int			 			highwater;
	int			 			baud;
	struct winsize			winsize;
	TTYBUF	 				obuf;
	TTYBUF	 				ibuf;
	TTYBUF	 				cbuf;
	iofunc_notify_t		 	notify[3];
	struct ttydev_entry		*extra;
	TTYWAIT					*waiting_open;
	int						id;
	void					*reserved3;
	int						(*io_devctlext)(resmgr_context_t *ctp, io_devctl_t *msg, iofunc_ocb_t *ocb);
	char			 		name[TTY_NAME_MAX];
	} TTYDEV;

extern int  drain_check(TTYDEV *dev, uintptr_t *cnt);

extern int	ttc(int type, void *ptr, int arg);
extern int 	tti(TTYDEV *dev, unsigned c);
extern int 	tto(TTYDEV *dev, int action, int arg) __asm__("FUN_0816028c");
extern void kick(TTYDEV *dev);
extern void tx_inject(TTYDEV *dev, unsigned char c);
extern void *_smalloc(size_t size) __asm__("FUN_0823c9e0");
extern void _sfree(void *ptr, size_t size) __asm__("FUN_0823c9a0");
extern int slogf(int code, int severity, const char *fmt, ...) __asm__("FUN_0823d060");
extern int iochar_regdrv_power(TTYDEV *dev, TTYINITPOWER *init, unsigned flags);
extern int devctl_wait_power(resmgr_context_t *ctp, TTYDEV *dev, int nonblock, uint32_t drvflag);
extern void iochar_send_event(TTYDEV *dev);

extern resmgr_io_funcs_t		iochar_io_funcs __asm__("d_083eb244");
extern resmgr_connect_funcs_t	iochar_connect_funcs __asm__("d_083eb2b0");
extern TTYCTRL ttyctrl __asm__("d_083d4e04");

__END_DECLS

#endif

