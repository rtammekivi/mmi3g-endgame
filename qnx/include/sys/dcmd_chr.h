




#ifndef __DCMD_CHR_H_INCLUDED
#define __DCMD_CHR_H_INCLUDED

#ifndef _DEVCTL_H_INCLUDED
 #include <devctl.h>
#endif

#include <_pack64.h>




#define _CMD_IOCTL_TTY			't'







#define DCMD_CHR_TCGETATTR		__DIOF(_CMD_IOCTL_TTY, 19, struct termios)







#define DCMD_CHR_TCSETATTR		__DIOT(_CMD_IOCTL_TTY, 20, struct termios)
#define DCMD_CHR_TCSETATTRD		__DIOT(_CMD_IOCTL_TTY, 21, struct termios)
#define DCMD_CHR_TCSETATTRF		__DIOT(_CMD_IOCTL_TTY, 22, struct termios)







#define DCMD_CHR_TCGETPGRP		__DIOF(_CMD_IOCTL_TTY, 119, pid_t)







#define DCMD_CHR_TCSETPGRP		__DIOT(_CMD_IOCTL_TTY, 118, pid_t)








#define DCMD_CHR_TCGETSID		__DIOF(_DCMD_CHR, 7, pid_t)








#define DCMD_CHR_TCSETSID		__DIOT(_DCMD_CHR, 8, pid_t)







#define DCMD_CHR_TCFLUSH		__DIOT(_CMD_IOCTL_TTY, 16, int)









#define DCMD_CHR_TTYINFO		__DIOF(_DCMD_CHR, 10, struct _ttyinfo)
	struct _ttyinfo {
		int	opencount;
		char ttyname[32];
		} ;







#define DCMD_CHR_TCFLOW			__DIOT('T', 6, int)







#define DCMD_CHR_TCDRAIN		__DION(_CMD_IOCTL_TTY, 94)










#define DCMD_CHR_SERCTL			__DIOT(_DCMD_CHR, 20, int)
	#define _CTL_DTR					0x0001
	#define _CTL_DTR_CHG				0x0010
	#define _CTL_RTS					0x0002
	#define _CTL_RTS_CHG				0x0020
	#define _CTL_BRK					0x0004
	#define _CTL_BRK_CHG				0x0040
	#define _CTL_TIMED					0x0008
	#define _CTL_TIMED_CHG				0x0080
	#define _CTL_MASK					0x0f0f
	#define _CTL_MASK_CHG				0xf0f0
	#define _CTL_DURATION(__duration)	((__duration) << 16)

	#define _SERCTL_DTR					_CTL_DTR
	#define _SERCTL_DTR_CHG				_CTL_DTR_CHG
	#define _SERCTL_RTS					_CTL_RTS
	#define _SERCTL_RTS_CHG				_CTL_RTS_CHG
	#define _SERCTL_BRK					_CTL_BRK
	#define _SERCTL_BRK_CHG				_CTL_BRK_CHG
	#define _SERCTL_LOOP				0x0100
	#define _SERCTL_LOOP_CHG			0x1000
	#define _SERCTL_DURATION(__duration) _CTL_DURATION(__duration)

	#define _CONCTL_BELL				_CTL_TIMED
	#define _CONCTL_BELL_CHG			_CTL_TIMED_CHG
	#define _CONCTL_SCROLL				0x0100
	#define _CONCTL_SCROLL_CHG			0x1000
	#define _CONCTL_NUM					0x0200
	#define _CONCTL_NUM_CHG				0x2000
	#define _CONCTL_CAPS				0x0400
	#define _CONCTL_CAPS_CHG			0x4000
	#define _CONCTL_INVISIBLE			0x0800
	#define _CONCTL_INVISIBLE_CHG		0x8000
	#define _CONCTL_DURATION(__duration) _CTL_DURATION(__duration)








#define DCMD_CHR_LINESTATUS		__DIOF(_CMD_IOCTL_TTY, 106, int)
	#define _LINESTATUS_SER_DTR			0x0001
	#define _LINESTATUS_SER_RTS			0x0002
	#define _LINESTATUS_SER_CTS			0x1000
	#define _LINESTATUS_SER_DSR			0x2000
	#define _LINESTATUS_SER_RI			0x4000
	#define _LINESTATUS_SER_CD			0x8000

	#define _LINESTATUS_CON_SCROLL		0x0001
	#define _LINESTATUS_CON_NUM			0x0002
	#define _LINESTATUS_CON_CAPS		0x0004
	#define _LINESTATUS_CON_SHIFT		0x0010
	#define _LINESTATUS_CON_CTRL		0x0020
	#define _LINESTATUS_CON_ALT			0x0040

	#define _LINESTATUS_PAR_NOERROR		0x0008
	#define _LINESTATUS_PAR_SELECTED	0x0010
	#define _LINESTATUS_PAR_PAPEROUT	0x0020
	#define _LINESTATUS_PAR_NOTACK		0x0040
	#define _LINESTATUS_PAR_NOTBUSY		0x0080






#define DCMD_CHR_PNPTEXT        __DIOF(_DCMD_CHR, 99, char)






#define DCMD_CHR_PARCTL			__DIOT(_DCMD_CHR, 98, int)







#define DCMD_CHR_TCINJECTC		__DIOT(_DCMD_CHR, 22, char *)
#define DCMD_CHR_TCINJECTR		__DIOT(_DCMD_CHR, 23, char *)








#define DCMD_CHR_ISATTY			__DION(_DCMD_CHR, 24)








#define DCMD_CHR_GETOBAND		__DIOF(_DCMD_CHR, 25, char *)
	#define _OBAND_SER_OE			0x01
	#define _OBAND_SER_PE			0x02
	#define _OBAND_SER_FE			0x04
	#define _OBAND_SER_BI			0x08






#define DCMD_CHR_PUTOBAND		__DIOT(_DCMD_CHR, 26, char *)







#define DCMD_CHR_GETSIZE		__DIOF(_CMD_IOCTL_TTY, 104, struct winsize)







#define DCMD_CHR_SETSIZE		__DIOT(_CMD_IOCTL_TTY, 103, struct winsize)







#define DCMD_CHR_ISCHARS		__DIOF('f', 127, unsigned)






#define DCMD_CHR_OSCHARS		__DIOF(_CMD_IOCTL_TTY, 115, unsigned)






#define DCMD_CHR_ISSIZE			__DIOF(_DCMD_CHR, 27, unsigned)






#define DCMD_CHR_OSSIZE			__DIOF(_DCMD_CHR, 28, unsigned)

#include <_packpop.h>

#endif
