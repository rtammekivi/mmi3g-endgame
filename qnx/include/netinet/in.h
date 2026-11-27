/*
 * Copyright (c) 1982, 1986, 1990, 1993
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
 *	@(#)in.h	8.3 (Berkeley) 1/3/94
 */












#ifndef _NETINET_IN_H_INCLUDED
#define	_NETINET_IN_H_INCLUDED

#ifndef __PLATFORM_H_INCLUDED
#include <sys/platform.h>
#endif

#ifndef _INTTYPES_H_INCLUDED
#include <inttypes.h>
#endif

#if defined(__SA_FAMILY_T)
typedef __SA_FAMILY_T sa_family_t;
#undef __SA_FAMILY_T
#endif

typedef uint32_t    in_addr_t;
typedef uint16_t    in_port_t;




#define	IPPROTO_IP		0
#define	IPPROTO_HOPOPTS		0
#define	IPPROTO_ICMP		1
#define	IPPROTO_IGMP		2
#define	IPPROTO_GGP		3
#define	IPPROTO_IPV4		4
#define	IPPROTO_IPIP		4
#define	IPPROTO_TCP		6
#define	IPPROTO_EGP		8
#define	IPPROTO_PUP		12
#define	IPPROTO_UDP		17
#define	IPPROTO_IDP		22
#define	IPPROTO_TP		29
#define	IPPROTO_IPV6		41
#define	IPPROTO_ROUTING		43
#define	IPPROTO_FRAGMENT	44
#define	IPPROTO_RSVP		46
#define	IPPROTO_GRE		47
#define	IPPROTO_ESP		50
#define	IPPROTO_AH		51
#define	IPPROTO_MOBILE		55
#define	IPPROTO_IPV6_ICMP	58
#define	IPPROTO_ICMPV6		58
#define	IPPROTO_NONE		59
#define	IPPROTO_DSTOPTS		60
#define	IPPROTO_EON		80
#define	IPPROTO_ENCAP		98
#define	IPPROTO_PIM		103
#define	IPPROTO_QNET		106
#define	IPPROTO_IPCOMP		108
#define	IPPROTO_VRRP		112
#define	IPPROTO_SCTP		132

#define	IPPROTO_RAW		255
#define	IPPROTO_MAX		256


#define	IPPROTO_DONE		257






























#define	IPPORT_RESERVED		1024
#define	IPPORT_ANONMIN		49152
#define	IPPORT_ANONMAX		65535
#define	IPPORT_RESERVEDMIN	600
#define	IPPORT_RESERVEDMAX	(IPPORT_RESERVED-1)




struct in_addr {
	in_addr_t s_addr;
} __attribute__((__packed__));










#ifdef _KERNEL
#define	__IPADDR(x)	((uint32_t) htonl((uint32_t)(x)))
#else
#define	__IPADDR(x)	((uint32_t)(x))
#endif

#define	IN_CLASSA(i)		(((uint32_t)(i) & __IPADDR(0x80000000)) == \
				 __IPADDR(0x00000000))
#define	IN_CLASSA_NET		__IPADDR(0xff000000)
#define	IN_CLASSA_NSHIFT	24
#define	IN_CLASSA_HOST		__IPADDR(0x00ffffff)
#define	IN_CLASSA_MAX		128

#define	IN_CLASSB(i)		(((uint32_t)(i) & __IPADDR(0xc0000000)) == \
				 __IPADDR(0x80000000))
#define	IN_CLASSB_NET		__IPADDR(0xffff0000)
#define	IN_CLASSB_NSHIFT	16
#define	IN_CLASSB_HOST		__IPADDR(0x0000ffff)
#define	IN_CLASSB_MAX		65536

#define	IN_CLASSC(i)		(((uint32_t)(i) & __IPADDR(0xe0000000)) == \
				 __IPADDR(0xc0000000))
#define	IN_CLASSC_NET		__IPADDR(0xffffff00)
#define	IN_CLASSC_NSHIFT	8
#define	IN_CLASSC_HOST		__IPADDR(0x000000ff)

#define	IN_CLASSD(i)		(((uint32_t)(i) & __IPADDR(0xf0000000)) == \
				 __IPADDR(0xe0000000))

#define	IN_CLASSD_NET		__IPADDR(0xf0000000)
#define	IN_CLASSD_NSHIFT	28
#define	IN_CLASSD_HOST		__IPADDR(0x0fffffff)
#define	IN_MULTICAST(i)		IN_CLASSD(i)

#define	IN_EXPERIMENTAL(i)	(((uint32_t)(i) & __IPADDR(0xf0000000)) == \
				 __IPADDR(0xf0000000))
#define	IN_BADCLASS(i)		(((uint32_t)(i) & __IPADDR(0xf0000000)) == \
				 __IPADDR(0xf0000000))

#define	IN_LOCAL_GROUP(i)	(((uint32_t)(i) & __IPADDR(0xffffff00)) == \
				 __IPADDR(0xe0000000))

#define	INADDR_ANY		__IPADDR(0x00000000)
#define	INADDR_LOOPBACK		__IPADDR(0x7f000001)
#define	INADDR_BROADCAST	__IPADDR(0xffffffff)
#ifndef _KERNEL
#define	INADDR_NONE		__IPADDR(0xffffffff)
#endif

#define	INADDR_UNSPEC_GROUP	__IPADDR(0xe0000000)
#define	INADDR_ALLHOSTS_GROUP	__IPADDR(0xe0000001)
#define	INADDR_ALLRTRS_GROUP	__IPADDR(0xe0000002)
#define	INADDR_MAX_LOCAL_GROUP	__IPADDR(0xe00000ff)

#define	IN_LOOPBACKNET		127




struct sockaddr_in {
	uint8_t		sin_len;
	sa_family_t	sin_family;
	in_port_t	sin_port;
	struct in_addr	sin_addr;
	int8_t		sin_zero[8];
};

#define	INET_ADDRSTRLEN                 16








struct ip_opts {
	struct in_addr	ip_dst;
#ifndef __cplusplus
	int8_t		ip_opts[40];
#else
	int8_t		Ip_opts[40];
#endif
};





#define	IP_OPTIONS		1
#define	IP_HDRINCL		2
#define	IP_TOS			3
#define	IP_TTL			4
#define	IP_RECVOPTS		5
#define	IP_RECVRETOPTS		6
#define	IP_RECVDSTADDR		7
#define	IP_RETOPTS		8
#define	IP_MULTICAST_IF		9
#define	IP_MULTICAST_TTL	10
#define	IP_MULTICAST_LOOP	11
#define	IP_ADD_MEMBERSHIP	12
#define	IP_DROP_MEMBERSHIP	13
#define	IP_PORTRANGE		19
#define	IP_RECVIF		20
#define	IP_ERRORMTU		21
#if 1
#define	IP_IPSEC_POLICY		22
#endif




#define	IP_DEFAULT_MULTICAST_TTL  1
#define	IP_DEFAULT_MULTICAST_LOOP 1
#define	IP_MAX_MEMBERSHIPS	20




struct ip_mreq {
	struct	in_addr imr_multiaddr;
	struct	in_addr imr_interface;
};





#define	IP_PORTRANGE_DEFAULT	0
#define	IP_PORTRANGE_HIGH	1
#define	IP_PORTRANGE_LOW	2

#ifdef __EXT_BSD






#define	IPPROTO_MAXID	(IPPROTO_AH + 1)

#define	CTL_IPPROTO_NAMES { \
	{ "ip", CTLTYPE_NODE }, \
	{ "icmp", CTLTYPE_NODE }, \
	{ "igmp", CTLTYPE_NODE }, \
	{ "ggp", CTLTYPE_NODE }, \
	{ 0, 0 }, \
	{ 0, 0 }, \
	{ "tcp", CTLTYPE_NODE }, \
	{ 0, 0 }, \
	{ "egp", CTLTYPE_NODE }, \
	{ 0, 0 }, \
	{ 0, 0 }, \
	{ 0, 0 }, \
	{ "pup", CTLTYPE_NODE }, \
	{ 0, 0 }, \
	{ 0, 0 }, \
	{ 0, 0 }, \
	{ 0, 0 }, \
	{ "udp", CTLTYPE_NODE }, \
	{ 0, 0 }, \
	{ 0, 0 }, \
	{ 0, 0 }, \
	{ 0, 0 }, \
	{ "idp", CTLTYPE_NODE }, \
	{ 0, 0 }, \
	{ 0, 0 }, \
	{ 0, 0 }, \
	{ 0, 0 }, \
	{ 0, 0 }, \
	{ 0, 0 }, \
	{ 0, 0 }, \
	{ 0, 0 }, \
	{ 0, 0 }, \
	{ 0, 0 }, \
	{ 0, 0 }, \
	{ 0, 0 }, \
	{ 0, 0 }, \
	{ 0, 0 }, \
	{ 0, 0 }, \
	{ 0, 0 }, \
	{ 0, 0 }, \
	{ 0, 0 }, \
	{ 0, 0 }, \
	{ 0, 0 }, \
	{ 0, 0 }, \
	{ 0, 0 }, \
	{ 0, 0 }, \
	{ 0, 0 }, \
	{ 0, 0 }, \
	{ 0, 0 }, \
	{ 0, 0 }, \
	{ 0, 0 }, \
	{ "ipsec", CTLTYPE_NODE }, \
}




#define	IPCTL_FORWARDING	1
#define	IPCTL_SENDREDIRECTS	2
#define	IPCTL_DEFTTL		3
#ifdef notyet
#define	IPCTL_DEFMTU		4
#endif
#define	IPCTL_FORWSRCRT		5
#define	IPCTL_DIRECTEDBCAST	6
#define	IPCTL_ALLOWSRCRT	7
#define	IPCTL_SUBNETSARELOCAL	8
#define	IPCTL_MTUDISC		9
#define	IPCTL_ANONPORTMIN      10
#define	IPCTL_ANONPORTMAX      11
#define	IPCTL_MTUDISCTIMEOUT   12
#define	IPCTL_MAXFLOWS         13
#define	IPCTL_HOSTZEROBROADCAST 14
#define	IPCTL_GIF_TTL 	       15
#define	IPCTL_LOWPORTMIN       16
#define	IPCTL_LOWPORTMAX       17
#define	IPCTL_MAXFRAGPACKETS   18
#define	IPCTL_EXTERNAL_ARP     19
#define	IPCTL_GRE_TTL          20
#define	IPCTL_RANDOMID         21
#define	IPCTL_MAXID	       22

#define	IPCTL_NAMES { \
	{ 0, 0 }, \
	{ "forwarding", CTLTYPE_INT }, \
	{ "redirect", CTLTYPE_INT }, \
	{ "ttl", CTLTYPE_INT }, \
	{ "mtu", CTLTYPE_INT }, \
	{ "forwsrcrt", CTLTYPE_INT }, \
	{ "directed-broadcast", CTLTYPE_INT }, \
	{ "allowsrcrt", CTLTYPE_INT }, \
	{ "subnetsarelocal", CTLTYPE_INT }, \
	{ "mtudisc", CTLTYPE_INT }, \
	{ "anonportmin", CTLTYPE_INT }, \
	{ "anonportmax", CTLTYPE_INT }, \
	{ "mtudisctimeout", CTLTYPE_INT }, \
	{ "maxflows", CTLTYPE_INT }, \
	{ "hostzerobroadcast", CTLTYPE_INT }, \
	{ "gifttl", CTLTYPE_INT }, \
	{ "lowportmin", CTLTYPE_INT }, \
	{ "lowportmax", CTLTYPE_INT }, \
	{ "maxfragpackets", CTLTYPE_INT }, \
	{ "external_arp", CTLTYPE_INT }, \
	{ "grettl", CTLTYPE_INT }, \
	{ "random_id", CTLTYPE_INT }, \
}
#endif


#ifndef _NETINET6_IN6_H_INCLUDED
#include <netinet6/in6.h>
#endif

#ifdef _KERNEL



















#if defined(__GNUC__) || defined(__INTEL_COMPILER)
static __inline uint16_t __attribute__((__unused__))
in_cksum_phdr(uint32_t src, uint32_t dst, uint32_t lenproto)
{
	uint32_t sum;

	sum = lenproto +
	      (uint16_t)(src >> 16) +
	      (uint16_t)(src  ) +
	      (uint16_t)(dst >> 16) +
	      (uint16_t)(dst  );

	sum = (uint16_t)(sum >> 16) + (uint16_t)(sum  );

	if (sum > 0xffff)
		sum -= 0xffff;

	return (sum);
}

static __inline uint16_t __attribute__((__unused__))
in_cksum_addword(uint16_t a, uint16_t b)
{
	uint32_t sum = a + b;

	if (sum > 0xffff)
		sum -= 0xffff;

	return (sum);
}
#else
#error Compiler not defined
#endif

extern	struct in_addr zeroin_addr;
extern	u_char	ip_protox[];

int	in_broadcast __P((struct in_addr, struct ifnet *));
int	in_canforward __P((struct in_addr));
int	in_cksum __P((struct mbuf *, int));
int	in4_cksum __P((struct mbuf *, uint8_t, int, int));
void	in_delayed_cksum __P((struct mbuf *));
int	in_localaddr __P((struct in_addr));
void	in_socktrim __P((struct sockaddr_in *));

#define	in_hosteq(s,t)	((s).s_addr == (t).s_addr)
#define	in_nullhost(x)	((x).s_addr == INADDR_ANY)

#define	satosin(sa)	((struct sockaddr_in *)(sa))
#define	sintosa(sin)	((struct sockaddr *)(sin))
#define	ifatoia(ifa)	((struct in_ifaddr *)(ifa))
#endif

#endif
