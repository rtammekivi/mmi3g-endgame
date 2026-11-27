/*-
 * Copyright (c) 1982, 1986, 1990 The Regents of the University of California.
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 * 3. All advertising materials mentioning features or use of this software
 *    must display the following acknowledgement:
 *      This product includes software developed by the University of
 *      California, Berkeley and its contributors.
 * 4. Neither the name of the University nor the names of its contributors
 *    may be used to endorse or promote products derived from this software
 *    without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE REGENTS AND CONTRIBUTORS ``AS IS'' AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED.  IN NO EVENT SHALL THE REGENTS OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
 * OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
 * OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
 * SUCH DAMAGE.
 *
 *      @(#)ioctl.h     7.19 (Berkeley) 6/26/91
 */

#ifndef __IOCTL_H_INCLUDED
#define __IOCTL_H_INCLUDED

#if defined(__WATCOMC__) && !defined(_ENABLE_AUTODEPEND)
 #pragma read_only_file;
#endif

#ifndef __PLATFORM_H_INCLUDED
#include <sys/platform.h>
#endif

#ifndef __TYPES_H_INCLUDED
 #include <sys/types.h>
#endif

#ifndef	__SOCKIO_H_INCLUDED
#include <sys/sockio.h>
#endif

#include <_pack64.h>




struct ttysize {
    unsigned short      ts_lines;
    unsigned short      ts_cols;
    unsigned short      ts_xxx;
    unsigned short      ts_yyy;
};
#include <_packpop.h>

#define TIOCGSIZE       TIOCGWINSZ
#define TIOCSSIZE       TIOCSWINSZ

#define FREAD			0x0001
#define FWRITE			0x0002

#define TIOCM_DTR       0x0001
#define TIOCM_RTS       0x0002
#define TIOCM_CTS       0x1000
#define TIOCM_DSR       0x2000
#define TIOCM_RI        0x4000
#define TIOCM_RNG       TIOCM_RI
#define TIOCM_CD        0x8000
#define TIOCM_CAR       TIOCM_CD
#define TIOCM_LE        0x0100
#define TIOCM_ST        0x0200
#define TIOCM_SR        0x0400






#define IOCPARM_MASK    0x3fff
#define IOCPARM_LEN(x)  (((x) >> 16) & IOCPARM_MASK)
#define IOCBASECMD(x)   ((x) & ~(IOCPARM_MASK << 16))
#define IOCGROUP(x)     (((x) >> 8) & 0xff)

#define IOCPARM_MAX     NBPG
#define IOC_VOID        0x00000000
#define IOC_OUT         0x40000000
#define IOC_IN          0x80000000
#define IOC_INOUT       (IOC_IN|IOC_OUT)
#define IOC_DIRMASK     0xc0000000

#define _IOC(inout,group,num,len) \
        (inout | ((len & IOCPARM_MASK) << 16) | ((group) << 8) | (num))
#define _IO(g,n)        _IOC(IOC_VOID,  (g), (n), 0)
#define _IOR(g,n,t)     _IOC(IOC_OUT,   (g), (n), sizeof(t))
#define _IOW(g,n,t)     _IOC(IOC_IN,    (g), (n), sizeof(t))
#define _IOWR(g,n,t)    _IOC(IOC_INOUT, (g), (n), sizeof(t))


#define TCGETA          _IOR('T', 1, struct termio)
#define TCSETA          _IOW('T', 2, struct termio)
#define TCSETAW         _IOW('T', 3, struct termio)
#define TCSETAF         _IOW('T', 4, struct termio)
#define TCSBRK          _IOW('T',  5, int)
#define TCXONC          _IOW('T',  6, int)
#define TCFLSH          _IOW('T',  7, int)
#define TCGETS          _IOR('T', 13, struct termios)
#define TCSETS          _IOW('T', 14, struct termios)
#define TCSETSW         _IOW('T', 15, struct termios)
#define TCSETSF         _IOW('T', 16, struct termios)


#define TIOCHPCL        _IO('t',  2)
#define TIOCGETP        _IOR('t', 8, struct sgttyb)
#define TIOCSETP        _IOW('t', 9, struct sgttyb)
#define TIOCSETN        _IOW('t',10, struct sgttyb)

#define TIOCSINUSE      TIOCEXCL

#define TIOCEXCL        _IO('t', 13)
#define TIOCNXCL        _IO('t', 14)

#define TIOCFLUSH       _IOW('t', 16, int)
#define TIOCSETC        _IOW('t', 17, struct tchars)
#define TIOCGETC        _IOR('t', 18, struct tchars)

#define TIOCGETA        _IOR('t', 19, struct termios)
#define TIOCSETA        _IOW('t', 20, struct termios)
#define TIOCSETAW       _IOW('t', 21, struct termios)
#define TIOCSETAF       _IOW('t', 22, struct termios)


#define TIOCDRAIN       _IO('t',  94)


#define TIOCSCTTY       _IO('t',  97)



#define TIOCSWINSZ      _IOW('t', 103, struct winsize)
#define TIOCGWINSZ      _IOR('t', 104, struct winsize)

#define TIOCMGET        _IOR('t', 106, int)
#define TIOCMBIC        _IOW('t', 107, int)
#define TIOCMBIS        _IOW('t', 108, int)
#define TIOCMSET        _IOW('t', 109, int)
#define TIOCSTART       _IO('t',  110)
#define TIOCSTOP        _IO('t',  111)
#if 0
#define TIOCPKT         _IOW('t', 112, int)
#define         TIOCPKT_DATA            0x00
#define         TIOCPKT_FLUSHREAD       0x01
#define         TIOCPKT_FLUSHWRITE      0x02
#define         TIOCPKT_STOP            0x04
#define         TIOCPKT_START           0x08
#define         TIOCPKT_NOSTOP          0x10
#define         TIOCPKT_DOSTOP          0x20
#define         TIOCPKT_IOCTL           0x40
#endif
#define TIOCNOTTY       _IO('t', 113)
#define TIOCSTI         _IOW('t', 114, char)
#define TIOCOUTQ        _IOR('t', 115, int)
#define TIOCGLTC        _IOR('t', 116, struct ltchars)
#define TIOCSLTC        _IOW('t', 117, struct ltchars)
#define TIOCSPGRP       _IOW('t', 118, int)
#define TIOCGPGRP       _IOR('t', 119, int)
#define TIOCCDTR        _IO('t', 120)
#define TIOCSDTR        _IO('t', 121)
#define TIOCCBRK        _IO('t', 122)
#define TIOCSBRK        _IO('t', 123)
#define TIOCLGET        _IOR('t', 124, int)
#define TIOCLSET        _IOW('t', 125, int)


#define TIOCSETPGRP     _IOW('t', 130, int)
#define TIOCGETPGRP     _IOR('t', 131, int)


#define         UIOCCMD(n)      _IO('u', n)

#define FIOCLEX         _IO('f', 1)
#define FIONCLEX        _IO('f', 2)
#define FIOGETOWN       _IOR('f', 123, int)
#define FIOSETOWN       _IOW('f', 124, int)
#define FIOASYNC        _IOW('f', 125, int)
#define FIONBIO         _IOW('f', 126, int)
#define FIONREAD        _IOR('f', 127, int)

__BEGIN_DECLS

int     ioctl(int __fd, int __cmd, ...);

__END_DECLS

#endif


