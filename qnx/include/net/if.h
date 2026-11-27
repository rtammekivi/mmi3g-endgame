/*-
 * Copyright (c) 1999, 2000, 2001 The NetBSD Foundation, Inc.
 * All rights reserved.
 *
 * This code is derived from software contributed to The NetBSD Foundation
 * by William Studenmund and Jason R. Thorpe.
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
 *	This product includes software developed by the NetBSD
 *	Foundation, Inc. and its contributors.
 * 4. Neither the name of The NetBSD Foundation nor the names of its
 *    contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE NETBSD FOUNDATION, INC. AND CONTRIBUTORS
 * ``AS IS'' AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED
 * TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED.  IN NO EVENT SHALL THE FOUNDATION OR CONTRIBUTORS
 * BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 * ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 */
/*
 * Copyright (c) 1982, 1986, 1989, 1993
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
 *	@(#)if.h	8.3 (Berkeley) 2/9/95
 */










#ifndef _NET_IF_H_INCLUDED
#define _NET_IF_H_INCLUDED

#ifndef __PLATFORM_H_INCLUDED
#include <sys/platform.h>
#endif






#define	IF_NAMESIZE	16

#if defined(__EXT_BSD)

#ifndef _STDINT_H_INCLUDED
#include <stdint.h>
#endif

#ifndef __TYPES_H_INCLUDED
#include <sys/types.h>
#endif

#ifndef __QUEUE_H_INCLUDED
#include <sys/queue.h>
#endif

#ifndef _NET_DLT_H_INCLUDED
#include <net/dlt.h>
#endif

#ifndef _NET_PFIL_H_INCLUDED
#include <net/pfil.h>
#endif

#ifndef __SOCKET_H_INCLUDED
#include <sys/socket.h>
#endif







#ifndef _ALTQ_IF_ALTQ_H_INCLUDED
#include <altq/if_altq.h>
#endif


























#ifndef __TIME_H_INCLUDED
#include <sys/time.h>
#endif

#if defined(_KERNEL_OPT)
#include "opt_compat_netbsd.h"
#endif

struct mbuf;
struct proc;
struct rtentry;
struct socket;
struct ether_header;
struct ifnet;
struct rt_addrinfo;

#define	IFNAMSIZ	IF_NAMESIZE




struct if_clone {
	LIST_ENTRY(if_clone) ifc_list;
	const char *ifc_name;
	size_t ifc_namelen;

	int	(*ifc_create)(struct if_clone *, int);
	void	(*ifc_destroy)(struct ifnet *);
};

#define	IF_CLONE_INITIALIZER(name, create, destroy)			\
	{ { 0 }, name, sizeof(name) - 1, create, destroy }




struct if_clonereq {
	int	ifcr_total;
	int	ifcr_count;
	char	*ifcr_buffer;
};





struct if_data {

	unsigned char	ifi_type;
	unsigned char	ifi_addrlen;
	unsigned char	ifi_hdrlen;
	int	ifi_link_state;
	uint64_t ifi_mtu;
	uint64_t ifi_metric;
	uint64_t ifi_baudrate;

	uint64_t ifi_ipackets;
	uint64_t ifi_ierrors;
	uint64_t ifi_opackets;
	uint64_t ifi_oerrors;
	uint64_t ifi_collisions;
	uint64_t ifi_ibytes;
	uint64_t ifi_obytes;
	uint64_t ifi_imcasts;
	uint64_t ifi_omcasts;
	uint64_t ifi_iqdrops;
	uint64_t ifi_noproto;
	struct	timeval ifi_lastchange;
};




#define	LINK_STATE_UNKNOWN	0
#define	LINK_STATE_DOWN		1
#define	LINK_STATE_UP		2

#if defined(_KERNEL) && defined(COMPAT_14)

struct if_data14 {

	unsigned char	ifi_type;
	unsigned char	ifi_addrlen;
	unsigned char	ifi_hdrlen;
	unsigned long	ifi_mtu;
	unsigned long	ifi_metric;
	unsigned long	ifi_baudrate;

	unsigned long	ifi_ipackets;
	unsigned long	ifi_ierrors;
	unsigned long	ifi_opackets;
	unsigned long	ifi_oerrors;
	unsigned long	ifi_collisions;
	unsigned long	ifi_ibytes;
	unsigned long	ifi_obytes;
	unsigned long	ifi_imcasts;
	unsigned long	ifi_omcasts;
	unsigned long	ifi_iqdrops;
	unsigned long	ifi_noproto;
	struct	timeval ifi_lastchange;
};
#endif




struct ifqueue {
	struct	mbuf *ifq_head;
	struct	mbuf *ifq_tail;
	int	ifq_len;
	int	ifq_maxlen;
	int	ifq_drops;
};






TAILQ_HEAD(ifnet_head, ifnet);

struct ifnet {
	void	*if_softc;
	TAILQ_ENTRY(ifnet) if_list;
	TAILQ_HEAD(, ifaddr) if_addrlist;
	char	if_xname[IFNAMSIZ];
	int	if_pcount;
	caddr_t	if_bpf;
	unsigned short	if_index;
	short	if_timer;
	int	if_flags;
	struct	if_data if_data;




	int	(*if_output)
		__P((struct ifnet *, struct mbuf *, struct sockaddr *,
		     struct rtentry *));
	void	(*if_input)
		__P((struct ifnet *, struct mbuf *));
	void	(*if_start)
		__P((struct ifnet *));
	int	(*if_ioctl)
		__P((struct ifnet *, unsigned long, caddr_t));
	int	(*if_init)
		__P((struct ifnet *));
	void	(*if_stop)
		__P((struct ifnet *, int));
	void	(*if_watchdog)
		__P((struct ifnet *));
	void	(*if_drain)
		__P((struct ifnet *));
	struct ifaltq if_snd;
	struct	sockaddr_dl *if_sadl;
	uint8_t *if_broadcastaddr;
	struct ifprefix *if_prefixlist;
	void	*if_bridge;
	int	if_dlt;
#ifdef __QNXNTO__
	void	*if_softc_nto;
#endif
	struct pfil_head if_pfil;
	uint64_t if_capabilities_rx;
	uint64_t if_capabilities_tx;
	uint64_t if_capenable_rx;
	uint64_t if_capenable_tx;





	int	if_csum_flags_tx;
	int	if_csum_flags_rx;
};
#define	if_mtu		if_data.ifi_mtu
#define	if_type		if_data.ifi_type
#define	if_addrlen	if_data.ifi_addrlen
#define	if_hdrlen	if_data.ifi_hdrlen
#define	if_metric	if_data.ifi_metric
#define	if_link_state	if_data.ifi_link_state
#define	if_baudrate	if_data.ifi_baudrate
#define	if_ipackets	if_data.ifi_ipackets
#define	if_ierrors	if_data.ifi_ierrors
#define	if_opackets	if_data.ifi_opackets
#define	if_oerrors	if_data.ifi_oerrors
#define	if_collisions	if_data.ifi_collisions
#define	if_ibytes	if_data.ifi_ibytes
#define	if_obytes	if_data.ifi_obytes
#define	if_imcasts	if_data.ifi_imcasts
#define	if_omcasts	if_data.ifi_omcasts
#define	if_iqdrops	if_data.ifi_iqdrops
#define	if_noproto	if_data.ifi_noproto
#define	if_lastchange	if_data.ifi_lastchange

#define	IFF_UP		0x00000001
#define	IFF_BROADCAST	0x00000002
#define	IFF_DEBUG	0x00000004
#define	IFF_LOOPBACK	0x00000008
#define	IFF_POINTOPOINT	0x00000010
#define	IFF_NOTRAILERS	0x00000020
#define	IFF_RUNNING	0x00000040
#define	IFF_NOARP	0x00000080
#define	IFF_PROMISC	0x00000100
#define	IFF_ALLMULTI	0x00000200
#define	IFF_OACTIVE	0x00000400
#define	IFF_SIMPLEX	0x00000800
#define	IFF_LINK0	0x00001000
#define	IFF_LINK1	0x00002000
#define	IFF_LINK2	0x00004000
#define	IFF_MULTICAST	0x00008000
#define IFF_EXTERNAL	0x00010000


#define	IFF_CANTCHANGE \
	(IFF_BROADCAST|IFF_POINTOPOINT|IFF_RUNNING|IFF_OACTIVE|\
	    IFF_SIMPLEX|IFF_MULTICAST|IFF_ALLMULTI|IFF_PROMISC|IFF_EXTERNAL)





#define	IF_Kbps(x)	((x) * 1000)
#define	IF_Mbps(x)	(IF_Kbps((x) * 1000))
#define	IF_Gbps(x)	(IF_Mbps((x) * 1000))


#define	IFCAP_CSUM_IPv4		0x0001
#define	IFCAP_CSUM_TCPv4	0x0002
#define	IFCAP_CSUM_UDPv4	0x0004
#define	IFCAP_CSUM_TCPv6	0x0008
#define	IFCAP_CSUM_UDPv6	0x0010







#define	IF_QFULL(ifq)		((ifq)->ifq_len >= (ifq)->ifq_maxlen)
#define	IF_DROP(ifq)		((ifq)->ifq_drops++)
#define	IF_ENQUEUE(ifq, m) { \
	(m)->m_nextpkt = 0; \
	if ((ifq)->ifq_tail == 0) \
		(ifq)->ifq_head = m; \
	else \
		(ifq)->ifq_tail->m_nextpkt = m; \
	(ifq)->ifq_tail = m; \
	(ifq)->ifq_len++; \
}
#define	IF_PREPEND(ifq, m) { \
	(m)->m_nextpkt = (ifq)->ifq_head; \
	if ((ifq)->ifq_tail == 0) \
		(ifq)->ifq_tail = (m); \
	(ifq)->ifq_head = (m); \
	(ifq)->ifq_len++; \
}
#define	IF_DEQUEUE(ifq, m) { \
	(m) = (ifq)->ifq_head; \
	if (m) { \
		if (((ifq)->ifq_head = (m)->m_nextpkt) == 0) \
			(ifq)->ifq_tail = 0; \
		(m)->m_nextpkt = 0; \
		(ifq)->ifq_len--; \
	} \
}
#define	IF_POLL(ifq, m)		((m) = (ifq)->ifq_head)
#define	IF_PURGE(ifq)							\
do {									\
	struct mbuf *__m0;						\
									\
	for (;;) {							\
		IF_DEQUEUE((ifq), __m0);				\
		if (__m0 == NULL)					\
			break;						\
		else							\
			m_freem(__m0);					\
	}								\
} while (0)
#define	IF_IS_EMPTY(ifq)	((ifq)->ifq_len == 0)

#define	IFQ_MAXLEN	50
#define	IFNET_SLOWHZ	1





struct ifaddr_data {
	int64_t	ifad_inbytes;
	int64_t	ifad_outbytes;
};







struct ifaddr {
	struct	sockaddr *ifa_addr;
	struct	sockaddr *ifa_dstaddr;
#define	ifa_broadaddr	ifa_dstaddr
	struct	sockaddr *ifa_netmask;
	struct	ifnet *ifa_ifp;
	TAILQ_ENTRY(ifaddr) ifa_list;
	struct	ifaddr_data	ifa_data;
	void	(*ifa_rtrequest)
		    __P((int, struct rtentry *, struct rt_addrinfo *));
	unsigned int	ifa_flags;
	int	ifa_refcnt;
	int	ifa_metric;
};
#define	IFA_ROUTE	RTF_UP







struct ifprefix {
	struct	sockaddr *ifpr_prefix;
	struct	ifnet *ifpr_ifp;
	struct ifprefix *ifpr_next;
	unsigned char	ifpr_plen;
	unsigned char	ifpr_type;
};





struct if_msghdr {
	unsigned short	ifm_msglen;
	unsigned char	ifm_version;
	unsigned char	ifm_type;
	int	ifm_addrs;
	int	ifm_flags;
	unsigned short	ifm_index;
	struct	if_data ifm_data;
};

#if defined(_KERNEL) && defined(COMPAT_14)

struct if_msghdr14 {
	unsigned short	ifm_msglen;
	unsigned char	ifm_version;
	unsigned char	ifm_type;
	int	ifm_addrs;
	int	ifm_flags;
	unsigned short	ifm_index;
	struct	if_data14 ifm_data;
};
#endif





struct ifa_msghdr {
	unsigned short	ifam_msglen;
	unsigned char	ifam_version;
	unsigned char	ifam_type;
	int	ifam_addrs;
	int	ifam_flags;
	unsigned short	ifam_index;
	int	ifam_metric;
};




struct if_announcemsghdr {
	unsigned short	ifan_msglen;
	unsigned char	ifan_version;
	unsigned char	ifan_type;
	unsigned short	ifan_index;
	char	ifan_name[IFNAMSIZ];
	unsigned short	ifan_what;
};

#define	IFAN_ARRIVAL	0
#define	IFAN_DEPARTURE	1







struct	ifreq {
	char	ifr_name[IFNAMSIZ];
	union {
		struct	sockaddr ifru_addr;
		struct	sockaddr ifru_dstaddr;
		struct	sockaddr ifru_broadaddr;
#ifndef __QNXNTO__
		short	ifru_flags;
#else
		int	ifru_flags;
#endif
		int	ifru_metric;
		int	ifru_mtu;
		int	ifru_dlt;
		unsigned int	ifru_value;
		caddr_t	ifru_data;
	} ifr_ifru;
#define	ifr_addr	ifr_ifru.ifru_addr
#define	ifr_dstaddr	ifr_ifru.ifru_dstaddr
#define	ifr_broadaddr	ifr_ifru.ifru_broadaddr
#define	ifr_flags	ifr_ifru.ifru_flags
#define	ifr_metric	ifr_ifru.ifru_metric
#define	ifr_mtu		ifr_ifru.ifru_mtu
#define	ifr_dlt		ifr_ifru.ifru_dlt
#define	ifr_value	ifr_ifru.ifru_value
#define	ifr_media	ifr_ifru.ifru_metric
#define	ifr_data	ifr_ifru.ifru_data
};

struct ifcapreq {
	char		ifcr_name[IFNAMSIZ];
	uint64_t	ifcr_capabilities_rx;
	uint64_t	ifcr_capabilities_tx;
	uint64_t	ifcr_capenable_rx;
	uint64_t	ifcr_capenable_tx;
};

struct ifaliasreq {
	char	ifra_name[IFNAMSIZ];
	struct	sockaddr ifra_addr;
	struct	sockaddr ifra_dstaddr;
#define	ifra_broadaddr	ifra_dstaddr
	struct	sockaddr ifra_mask;
};

struct ifmediareq {
	char	ifm_name[IFNAMSIZ];
	int	ifm_current;
	int	ifm_mask;
	int	ifm_status;
	int	ifm_active;
	int	ifm_count;

	int	*ifm_ulist;
};


struct  ifdrv {
	char		ifd_name[IFNAMSIZ];
	unsigned long	ifd_cmd;
	size_t		ifd_len;
	void		*ifd_data;
};







struct	ifconf {
#ifndef __QNXNTO__
	int	ifc_len;
#else
	short	ifc_len;
#endif
	union {
		caddr_t	ifcu_buf;
		struct	ifreq *ifcu_req;
	} ifc_ifcu;
#define	ifc_buf	ifc_ifcu.ifcu_buf
#define	ifc_req	ifc_ifcu.ifcu_req
};




struct if_laddrreq {
	char iflr_name[IFNAMSIZ];
	unsigned int flags;
#define IFLR_PREFIX	0x8000
	unsigned int prefixlen;
	struct sockaddr_storage addr;
	struct sockaddr_storage dstaddr;
};

#ifndef _NET_IF_ARP_INCLUDED
#include <net/if_arp.h>
#endif

#endif

#ifdef _KERNEL
#ifdef IFAREF_DEBUG
#define	IFAREF(ifa)							\
do {									\
	printf("IFAREF: %s:%d %p -> %d\n", __FILE__, __LINE__,		\
	    (ifa), ++(ifa)->ifa_refcnt);				\
} while (0)

#define	IFAFREE(ifa)							\
do {									\
	if ((ifa)->ifa_refcnt <= 0)					\
		panic("%s:%d: %p ifa_refcnt <= 0", __FILE__,		\
		    __LINE__, (ifa));					\
	printf("IFAFREE: %s:%d %p -> %d\n", __FILE__, __LINE__,		\
	    (ifa), --(ifa)->ifa_refcnt);				\
	if ((ifa)->ifa_refcnt == 0)					\
		ifafree(ifa);						\
} while (0)
#else
#define	IFAREF(ifa)	(ifa)->ifa_refcnt++

#ifdef DIAGNOSTIC
#define	IFAFREE(ifa)							\
do {									\
	if ((ifa)->ifa_refcnt <= 0)					\
		panic("%s:%d: %p ifa_refcnt <= 0", __FILE__,		\
		    __LINE__, (ifa));					\
	if (--(ifa)->ifa_refcnt == 0)					\
		ifafree(ifa);						\
} while (0)
#else
#define	IFAFREE(ifa)							\
do {									\
	if (--(ifa)->ifa_refcnt == 0)					\
		ifafree(ifa);						\
} while (0)
#endif
#endif

#ifdef ALTQ
#define	ALTQ_DECL(x)		x

#define IFQ_ENQUEUE(ifq, m, pattr, err)					\
do {									\
	if (ALTQ_IS_ENABLED((ifq)))					\
		ALTQ_ENQUEUE((ifq), (m), (pattr), (err));		\
	else {								\
		if (IF_QFULL((ifq))) {					\
			m_freem((m));					\
			(err) = ENOBUFS;				\
		} else {						\
			IF_ENQUEUE((ifq), (m));				\
			(err) = 0;					\
		}							\
	}								\
	if ((err))							\
		(ifq)->ifq_drops++;					\
} while (0)

#define IFQ_DEQUEUE(ifq, m)						\
do {									\
	if (TBR_IS_ENABLED((ifq)))					\
		(m) = tbr_dequeue((ifq), ALTDQ_REMOVE);			\
	else if (ALTQ_IS_ENABLED((ifq)))				\
		ALTQ_DEQUEUE((ifq), (m));				\
	else								\
		IF_DEQUEUE((ifq), (m));					\
} while (0)

#define	IFQ_POLL(ifq, m)						\
do {									\
	if (TBR_IS_ENABLED((ifq)))					\
		(m) = tbr_dequeue((ifq), ALTDQ_POLL);			\
	else if (ALTQ_IS_ENABLED((ifq)))				\
		ALTQ_POLL((ifq), (m));					\
	else								\
		IF_POLL((ifq), (m));					\
} while (0)

#define	IFQ_PURGE(ifq)							\
do {									\
	if (ALTQ_IS_ENABLED((ifq)))					\
		ALTQ_PURGE((ifq));					\
	else								\
		IF_PURGE((ifq));					\
} while (0)

#define	IFQ_SET_READY(ifq)						\
do {									\
	(ifq)->altq_flags |= ALTQF_READY;				\
} while (0)

#define	IFQ_CLASSIFY(ifq, m, af, pa)					\
do {									\
	if (ALTQ_IS_ENABLED((ifq))) {					\
		if (ALTQ_NEEDS_CLASSIFY((ifq)))				\
			(pa)->pattr_class = (*(ifq)->altq_classify)	\
				((ifq)->altq_clfier, (m), (af));	\
		(pa)->pattr_af = (af);					\
		(pa)->pattr_hdr = mtod((m), caddr_t);			\
	}								\
} while (0)
#else
#define	ALTQ_DECL(x)

#define	IFQ_ENQUEUE(ifq, m, pattr, err)					\
do {									\
	if (IF_QFULL((ifq))) {						\
		m_freem((m));						\
		(err) = ENOBUFS;					\
	} else {							\
		IF_ENQUEUE((ifq), (m));					\
		(err) = 0;						\
	}								\
	if ((err))							\
		(ifq)->ifq_drops++;					\
} while (0)

#define	IFQ_DEQUEUE(ifq, m)	IF_DEQUEUE((ifq), (m))

#define	IFQ_POLL(ifq, m)	IF_POLL((ifq), (m))

#define	IFQ_PURGE(ifq)		IF_PURGE((ifq))

#define	IFQ_SET_READY(ifq)

#define	IFQ_CLASSIFY(ifq, m, af, pa)

#endif

#define	IFQ_IS_EMPTY(ifq)		IF_IS_EMPTY((ifq))
#define	IFQ_INC_LEN(ifq)		((ifq)->ifq_len++)
#define	IFQ_DEC_LEN(ifq)		(--(ifq)->ifq_len)
#define	IFQ_INC_DROPS(ifq)		((ifq)->ifq_drops++)
#define	IFQ_SET_MAXLEN(ifq, len)	((ifq)->ifq_maxlen = (len))

extern struct ifnet_head ifnet;
extern struct ifnet **ifindex2ifnet;
#if 0
struct ifnet loif[];
#endif
extern int if_index;

char	*ether_sprintf __P((const unsigned char *));

void	if_alloc_sadl __P((struct ifnet *));
void	if_free_sadl __P((struct ifnet *));
void	if_attach __P((struct ifnet *));
void	if_deactivate __P((struct ifnet *));
void	if_detach __P((struct ifnet *));
void	if_down __P((struct ifnet *));
void	if_slowtimo __P((void *));
void	if_up __P((struct ifnet *));
int	ifconf __P((unsigned long, caddr_t));
void	ifinit __P((void));
int	ifioctl __P((struct socket *, unsigned long, caddr_t, struct proc *));
int	ifpromisc __P((struct ifnet *, int));
struct	ifnet *ifunit __P((const char *));

struct	ifaddr *ifa_ifwithaddr __P((struct sockaddr *, struct ifnet *));
#define ifa_ifwithaddr(s) (ifa_ifwithaddr)((s), NULL)
struct	ifaddr *ifa_ifwithaf __P((int));
struct	ifaddr *ifa_ifwithdstaddr __P((struct sockaddr *, struct ifnet *));
#define ifa_ifwithdstaddr(s) (ifa_ifwithdstaddr)((s), NULL)
struct	ifaddr *ifa_ifwithnet __P((struct sockaddr *i, struct ifnet *));
#define ifa_ifwithnet(s) (ifa_ifwithnet)((s), NULL)
struct	ifaddr *ifa_ifwithladdr __P((struct sockaddr *, struct ifnet *));
#define ifa_ifwithladdr(s) (ifa_ifwithladdr)((s), NULL)
struct	ifaddr *ifa_ifwithroute __P((int, struct sockaddr *,
					struct sockaddr *));
struct	ifaddr *ifaof_ifpforaddr __P((struct sockaddr *, struct ifnet *));
void	ifafree __P((struct ifaddr *));
void	link_rtrequest __P((int, struct rtentry *, struct rt_addrinfo *));

void	if_clone_attach __P((struct if_clone *));
void	if_clone_detach __P((struct if_clone *));

int	if_clone_create __P((const char *));
int	if_clone_destroy __P((const char *));

int	loioctl __P((struct ifnet *, unsigned long, caddr_t));
void	loopattach __P((int));
int	looutput __P((struct ifnet *,
	   struct mbuf *, struct sockaddr *, struct rtentry *));
void	lortrequest __P((int, struct rtentry *, struct rt_addrinfo *));





int	if_nulloutput __P((struct ifnet *, struct mbuf *,
	    struct sockaddr *, struct rtentry *));
void	if_nullinput __P((struct ifnet *, struct mbuf *));
void	if_nullstart __P((struct ifnet *));
int	if_nullioctl __P((struct ifnet *, unsigned long, caddr_t));
int	if_nullinit __P((struct ifnet *));
void	if_nullstop __P((struct ifnet *, int));
void	if_nullwatchdog __P((struct ifnet *));
void	if_nulldrain __P((struct ifnet *));
#else
struct if_nameindex {
	unsigned int	if_index;
	char		*if_name;
};

__BEGIN_DECLS
unsigned int if_nametoindex __P((const char *));
char *	if_indextoname __P((unsigned int, char *));
struct	if_nameindex * if_nameindex __P((void));
void	if_freenameindex __P((struct if_nameindex *));
__END_DECLS
#endif
#endif
