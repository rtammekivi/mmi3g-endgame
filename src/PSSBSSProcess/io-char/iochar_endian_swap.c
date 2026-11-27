/* cflags: -gcc=2.95 -O -fno-delayed-branch */
#include <gulliver.h>
#include <sys/dcmd_chr.h>
#include "iochar.h"

int iochar_endian_swap(resmgr_context_t *ctp, int dcmd, void *data)
{
	if (ctp->info.flags & _NTO_MI_ENDIAN_DIFF) {
		switch (dcmd) {
		case DCMD_CHR_GETOBAND:
		case ~DCMD_CHR_GETOBAND:
		case DCMD_CHR_GETSIZE:
		case DCMD_CHR_ISATTY:
		case ~DCMD_CHR_ISATTY:
		case DCMD_CHR_ISCHARS:
		case DCMD_CHR_ISSIZE:
		case DCMD_CHR_LINESTATUS:
		case DCMD_CHR_OSCHARS:
		case DCMD_CHR_OSSIZE:
		case DCMD_CHR_PUTOBAND:
		case ~DCMD_CHR_PUTOBAND:
		case ~DCMD_CHR_SERCTL:
		case ~DCMD_CHR_SETSIZE:
		case DCMD_CHR_TCDRAIN:
		case ~DCMD_CHR_TCDRAIN:
		case ~DCMD_CHR_TCFLOW:
		case ~DCMD_CHR_TCFLUSH:
		case DCMD_CHR_TCGETATTR:
		case DCMD_CHR_TCINJECTC:
		case ~DCMD_CHR_TCINJECTC:
		case DCMD_CHR_TCINJECTR:
		case ~DCMD_CHR_TCINJECTR:
		case ~DCMD_CHR_TCSETATTR:
		case ~DCMD_CHR_TCSETATTRD:
		case ~DCMD_CHR_TCSETATTRF:
		case DCMD_CHR_TTYINFO:
			break;
		case DCMD_CHR_TCSETATTR:
		case DCMD_CHR_TCSETATTRD:
		case DCMD_CHR_TCSETATTRF:
		case ~DCMD_CHR_TCGETATTR: {
			struct termios *tios = data;

			ENDIAN_SWAP32(&tios->c_iflag);
			ENDIAN_SWAP32(&tios->c_oflag);
			ENDIAN_SWAP32(&tios->c_cflag);
			ENDIAN_SWAP32(&tios->c_lflag);
			ENDIAN_SWAP32(&tios->c_ispeed);
			ENDIAN_SWAP32(&tios->c_ospeed);
			break;
		}
		case DCMD_CHR_SERCTL:
		case DCMD_CHR_TCFLOW:
		case DCMD_CHR_TCFLUSH:
		case ~DCMD_CHR_ISCHARS:
		case ~DCMD_CHR_ISSIZE:
		case ~DCMD_CHR_LINESTATUS:
		case ~DCMD_CHR_OSCHARS:
		case ~DCMD_CHR_OSSIZE:
			ENDIAN_SWAP32((int *)data);
			break;
		case ~DCMD_CHR_TTYINFO:
			ENDIAN_SWAP32(&((struct _ttyinfo *)data)->opencount);
			break;
		case DCMD_CHR_SETSIZE:
		case ~DCMD_CHR_GETSIZE: {
			struct winsize *ws = data;

			ENDIAN_SWAP16(&ws->ws_row);
			ENDIAN_SWAP16(&ws->ws_col);
			ENDIAN_SWAP16(&ws->ws_xpixel);
			ENDIAN_SWAP16(&ws->ws_ypixel);
			break;
		}
		default:
			return EENDIAN;
		}
	}
	return EOK;
}
