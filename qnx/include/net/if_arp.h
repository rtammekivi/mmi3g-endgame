/*
 * Copyright (c) 1986, 1993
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
 *	@(#)if_arp.h	8.1 (Berkeley) 6/10/93
 */







#ifndef _NET_IF_ARP_H_INCLUDED
#define _NET_IF_ARP_H_INCLUDED

#ifndef __SOCKET_H_INCLUDED
#include <sys/socket.h>
#endif

#ifndef _STDINT_H_INCLUDED
#include <stdint.h>
#endif











struct	arphdr {
	uint16_t ar_hrd;
#define ARPHRD_ETHER 	1
#define ARPHRD_IEEE802 	6
#define ARPHRD_ARCNET 	7
#define ARPHRD_FRELAY 	15
#define ARPHRD_STRIP 	23
#define	ARPHRD_IEEE1394	24
	uint16_t ar_pro;
	uint8_t  ar_hln;
	uint8_t  ar_pln;
	uint16_t ar_op;
#define	ARPOP_REQUEST	1
#define	ARPOP_REPLY	2
#define	ARPOP_REVREQUEST 3
#define	ARPOP_REVREPLY	4
#define	ARPOP_INVREQUEST 8
#define	ARPOP_INVREPLY	9




#ifdef COMMENT_ONLY
	uint8_t  ar_sha[];
	uint8_t  ar_spa[];
	uint8_t  ar_tha[];
	uint8_t  ar_tpa[];
#endif
#define ar_sha(ap) (((caddr_t)((ap)+1))+0)
#define ar_spa(ap) (((caddr_t)((ap)+1))+  (ap)->ar_hln)
#define ar_tha(ap) (((caddr_t)((ap)+1))+  (ap)->ar_hln+(ap)->ar_pln)
#define ar_tpa(ap) (((caddr_t)((ap)+1))+2*(ap)->ar_hln+(ap)->ar_pln)
} __attribute__((__packed__));





struct arpreq {
	struct	sockaddr arp_pa;
	struct	sockaddr arp_ha;
	int	arp_flags;
};

#define	ATF_INUSE	0x01
#define ATF_COM		0x02
#define	ATF_PERM	0x04
#define	ATF_PUBL	0x08
#define	ATF_USETRAILERS	0x10




struct arpstat {
	uint64_t	as_sndtotal;
	uint64_t	as_sndreply;
	uint64_t	as_sndrequest;

	uint64_t	as_rcvtotal;
	uint64_t	as_rcvrequest;
	uint64_t	as_rcvreply;
	uint64_t	as_rcvmcast;
	uint64_t	as_rcvbadproto;
	uint64_t	as_rcvbadlen;
	uint64_t	as_rcvzerotpa;
	uint64_t	as_rcvzerospa;
	uint64_t	as_rcvnoint;
	uint64_t	as_rcvlocalsha;
	uint64_t	as_rcvbcastsha;
	uint64_t	as_rcvlocalspa;
	uint64_t	as_rcvoverperm;
	uint64_t	as_rcvoverint;
	uint64_t	as_rcvover;
	uint64_t	as_rcvlenchg;

	uint64_t	as_dfrtotal;
	uint64_t	as_dfrsent;
	uint64_t	as_dfrdropped;

	uint64_t	as_allocfail;
};

#endif
