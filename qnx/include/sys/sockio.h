/*-
 * Copyright (c) 1982, 1986, 1990, 1993, 1994
 *	The Regents of the University of California.  All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 * 3. Neither the name of the University nor the names of its contributors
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
 *	@(#)sockio.h	8.1 (Berkeley) 3/28/94
 */







#ifndef	__SOCKIO_H_INCLUDED
#define	__SOCKIO_H_INCLUDED

#ifndef __IOCTL_H_INCLUDED
#include <sys/ioctl.h>
#endif

#ifndef _NET_IF_H_INCLUDED
#include <net/if.h>
#endif


#define	SIOCSHIWAT	 _IOW('s',  0, int)
#define	SIOCGHIWAT	 _IOR('s',  1, int)
#define	SIOCSLOWAT	 _IOW('s',  2, int)
#define	SIOCGLOWAT	 _IOR('s',  3, int)
#define	SIOCATMARK	 _IOR('s',  7, int)
#define	SIOCSPGRP	 _IOW('s',  8, int)
#define	SIOCGPGRP	 _IOR('s',  9, int)

#define	SIOCADDRT	 _IOW('r', 10, struct ortentry)
#define	SIOCDELRT	 _IOW('r', 11, struct ortentry)

#define	SIOCSIFADDR	 _IOW('i', 12, struct ifreq)
#define	OSIOCGIFADDR	_IOWR('i', 13, struct ifreq)
#define	SIOCGIFADDR	_IOWR('i', 33, struct ifreq)

#define	SIOCSIFDSTADDR	 _IOW('i', 14, struct ifreq)
#define	OSIOCGIFDSTADDR	_IOWR('i', 15, struct ifreq)
#define	SIOCGIFDSTADDR	_IOWR('i', 34, struct ifreq)

#define	SIOCSIFFLAGS	 _IOW('i', 16, struct ifreq)
#define	SIOCGIFFLAGS	_IOWR('i', 17, struct ifreq)

#define	OSIOCGIFBRDADDR	_IOWR('i', 18, struct ifreq)
#define	SIOCGIFBRDADDR	_IOWR('i', 35, struct ifreq)
#define	SIOCSIFBRDADDR	 _IOW('i', 19, struct ifreq)

#define	OSIOCGIFCONF	_IOWR('i', 20, struct ifconf)
#define	SIOCGIFCONF	_IOWR('i', 36, struct ifconf)

#define	OSIOCGIFNETMASK	_IOWR('i', 21, struct ifreq)
#define	SIOCGIFNETMASK	_IOWR('i', 37, struct ifreq)
#define	SIOCSIFNETMASK	 _IOW('i', 22, struct ifreq)

#define	SIOCGIFMETRIC	_IOWR('i', 23, struct ifreq)
#define	SIOCSIFMETRIC	 _IOW('i', 24, struct ifreq)

#define	SIOCDIFADDR	 _IOW('i', 25, struct ifreq)

#define	SIOCAIFADDR	 _IOW('i', 26, struct ifaliasreq)
#define SIOCGIFALIAS	_IOWR('i', 27, struct ifaliasreq)

#define SIOCALIFADDR	 _IOW('i', 28, struct if_laddrreq)
#define SIOCGLIFADDR	_IOWR('i', 29, struct if_laddrreq)

#define SIOCDLIFADDR	 _IOW('i', 31, struct if_laddrreq)


#define	SIOCADDMULTI	 _IOW('i', 49, struct ifreq)
#define	SIOCDELMULTI	 _IOW('i', 50, struct ifreq)

#define	SIOCGETVIFCNT	_IOWR('u', 51, struct sioc_vif_req)
#define	SIOCGETSGCNT	_IOWR('u', 52, struct sioc_sg_req)

#define	SIOCSIFMEDIA	_IOWR('i', 53, struct ifreq)
#define	SIOCGIFMEDIA	_IOWR('i', 54, struct ifmediareq)

#define	SIOCSIFGENERIC	 _IOW('i', 57, struct ifreq)
#define	SIOCGIFGENERIC	_IOWR('i', 58, struct ifreq)

#define SIOCSIFPHYADDR	 _IOW('i', 70, struct ifaliasreq)
#define	SIOCGIFPSRCADDR	_IOWR('i', 71, struct ifreq)
#define	SIOCGIFPDSTADDR	_IOWR('i', 72, struct ifreq)
#define SIOCDIFPHYADDR	 _IOW('i', 73, struct ifreq)
#define	SIOCSLIFPHYADDR	 _IOW('i', 74, struct if_laddrreq)
#define	SIOCGLIFPHYADDR	_IOWR('i', 75, struct if_laddrreq)

#define	SIOCSIFMTU	 _IOW('i', 127, struct ifreq)
#define	SIOCGIFMTU	_IOWR('i', 126, struct ifreq)

#define	SIOCSIFASYNCMAP  _IOW('i', 125, struct ifreq)
#define	SIOCGIFASYNCMAP _IOWR('i', 124, struct ifreq)

#define SIOCSDRVSPEC     _IOW('i', 123, struct ifdrv)

#define SIOCGDRVSPEC    _IOWR('i', 123, struct ifdrv)


#define	SIOCIFCREATE	 _IOW('i', 122, struct ifreq)
#define	SIOCIFDESTROY	 _IOW('i', 121, struct ifreq)
#define	SIOCIFGCLONERS	_IOWR('i', 120, struct if_clonereq)

#define	SIOCGIFDLT	_IOWR('i', 119, struct ifreq)
#define	SIOCGIFCAP	_IOWR('i', 118, struct ifcapreq)
#define	SIOCSIFCAP	 _IOW('i', 117, struct ifcapreq)

#define SIOCGARP        _IOWR('i',38, struct arpreq)

#define SIOCSARP        _IOW('i', 30, struct arpreq)
#define SIOCDARP        _IOW('i', 32, struct arpreq)


#endif
