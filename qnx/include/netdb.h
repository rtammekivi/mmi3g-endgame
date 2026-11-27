/*
 * Copyright (c) 1980, 1983, 1988, 1993 The Regents of the University of California. All rights
 * reserved. Redistribution and use in source and binary forms, with or without modification, are
 * permitted provided that the following conditions are met: 1. Redistributions of source code must
 * retain the above copyright notice, this list of conditions and the following disclaimer. 2.
 * Redistributions in binary form must reproduce the above copyright notice, this list of conditions
 * and the following disclaimer in the documentation and/or other materials provided with the
 * distribution. 3. Neither the name of the University nor the names of its contributors may be used to
 * endorse or promote products derived from this software without specific prior written permission.
 * THIS SOFTWARE IS PROVIDED BY THE REGENTS AND CONTRIBUTORS ``AS IS'' AND ANY EXPRESS OR IMPLIED
 * WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
 * A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE REGENTS OR CONTRIBUTORS BE LIABLE FOR ANY
 * DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
 * LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
 * OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN
 * IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE. - Portions Copyright (c) 1993 by Digital Equipment
 * Corporation. Permission to use, copy, modify, and distribute this software for any purpose with or
 * without fee is hereby granted, provided that the above copyright notice and this permission notice
 * appear in all copies, and that the name of Digital Equipment Corporation not be used in advertising
 * or publicity pertaining to distribution of the document or software without specific, written prior
 * permission. THE SOFTWARE IS PROVIDED "AS IS" AND DIGITAL EQUIPMENT CORP. DISCLAIMS ALL WARRANTIES
 * WITH REGARD TO THIS SOFTWARE, INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS. IN NO
 * EVENT SHALL DIGITAL EQUIPMENT CORPORATION BE LIABLE FOR ANY SPECIAL, DIRECT, INDIRECT, OR
 * CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER
 * IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH
 * THE USE OR PERFORMANCE OF THIS SOFTWARE. - Portions Copyright (C) 1995, 1996, 1997, and 1998 WIDE
 * Project. All rights reserved. Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met: 1. Redistributions of
 * source code must retain the above copyright notice, this list of conditions and the following
 * disclaimer. 2. Redistributions in binary form must reproduce the above copyright notice, this list
 * of conditions and the following disclaimer in the documentation and/or other materials provided with
 * the distribution. 3. All advertising materials mentioning features or use of this software must
 * display the following acknowledgement: This product includes software developed by WIDE Project and
 * its contributors. 4. Neither the name of the project nor the names of its contributors may be used
 * to endorse or promote products derived from this software without specific prior written permission.
 * THIS SOFTWARE IS PROVIDED BY THE PROJECT AND CONTRIBUTORS ``AS IS'' AND ANY EXPRESS OR IMPLIED
 * WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
 * A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE PROJECT OR CONTRIBUTORS BE LIABLE FOR ANY
 * DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
 * LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
 * OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN
 * IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE. - --Copyright--
 */













#ifndef _NETDB_H_INCLUDED
#define _NETDB_H_INCLUDED

#ifndef __PLATFORM_H_INCLUDED
#include <sys/platform.h>
#endif

#ifndef _INTTYPES_H_INCLUDED
#include <inttypes.h>
#endif

#ifdef __EXT_QNX
#ifndef _STDIO_H_INCLUDED
#include <stdio.h>
#endif
#endif

#if !defined(_XOPEN_SOURCE)
#define	_PATH_HEQUIV	"/etc/hosts.equiv"
#define	_PATH_HOSTS	"/etc/hosts"
#define	_PATH_NETWORKS	"/etc/networks"
#define	_PATH_PROTOCOLS	"/etc/protocols"
#define	_PATH_SERVICES	"/etc/services"
#endif

extern int h_errno;






struct	hostent {
	char	*h_name;
	char	**h_aliases;
	int	h_addrtype;
	int	h_length;
	char	**h_addr_list;
#define	h_addr	h_addr_list[0]
};





struct	netent {
	char		*n_name;
	char		**n_aliases;
	int		n_addrtype;
	uint32_t	n_net;
};

struct	servent {
	char	*s_name;
	char	**s_aliases;
	int	s_port;
	char	*s_proto;
};

struct	protoent {
	char	*p_name;
	char	**p_aliases;
	int	p_proto;
};

#if !defined(_XOPEN_SOURCE)
struct addrinfo {
	int	ai_flags;
	int	ai_family;
	int	ai_socktype;
	int	ai_protocol;
	size_t	ai_addrlen;
	char	*ai_canonname;
	struct sockaddr *ai_addr;
	struct addrinfo *ai_next;
};
#endif






#if !defined(_XOPEN_SOURCE)
#define	NETDB_INTERNAL	-1
#define	NETDB_SUCCESS	0
#endif
#define	HOST_NOT_FOUND	1
#define	TRY_AGAIN	2
#define	NO_RECOVERY	3
#define	NO_DATA		4
#if !defined(_XOPEN_SOURCE)
#define	NO_ADDRESS	NO_DATA
#endif




#if !defined(_XOPEN_SOURCE)
#define	EAI_ADDRFAMILY	 1
#define	EAI_AGAIN	 2
#define	EAI_BADFLAGS	 3
#define	EAI_FAIL	 4
#define	EAI_FAMILY	 5
#define	EAI_MEMORY	 6
#define	EAI_NODATA	 7
#define	EAI_NONAME	 8
#define	EAI_SERVICE	 9
#define	EAI_SOCKTYPE	10
#define	EAI_SYSTEM	11
#define EAI_BADHINTS	12
#define EAI_PROTOCOL	13
#define EAI_MAX		14
#endif




#if !defined(_XOPEN_SOURCE)
#define	AI_PASSIVE	0x00000001
#define	AI_CANONNAME	0x00000002
#define	AI_NUMERICHOST	0x00000004

#define	AI_MASK		(AI_PASSIVE | AI_CANONNAME | AI_NUMERICHOST)
#endif

#if !defined(_XOPEN_SOURCE) || (_XOPEN_SOURCE - 0) >= 500
#define	AI_ALL		0x00000100
#endif
#if !defined(_XOPEN_SOURCE)
#define	AI_V4MAPPED_CFG	0x00000200
#endif
#if !defined(_XOPEN_SOURCE) || (_XOPEN_SOURCE - 0) >= 500
#define	AI_ADDRCONFIG	0x00000400
#define	AI_V4MAPPED	0x00000800

#define	AI_DEFAULT	(AI_V4MAPPED_CFG | AI_ADDRCONFIG)
#endif

#if !defined(_XOPEN_SOURCE)



#define	NI_MAXHOST	1025
#define	NI_MAXSERV	32




#define	NI_NOFQDN	0x00000001
#define	NI_NUMERICHOST	0x00000002
#define	NI_NAMEREQD	0x00000004
#define	NI_NUMERICSERV	0x00000008
#define	NI_DGRAM	0x00000010
#define NI_WITHSCOPEID	0x00000020




#define SCOPE_DELIMITER '%'
#endif

#if defined(__SOCKLEN_T)
typedef __SOCKLEN_T socklen_t;
#undef __SOCKLEN_T
#endif

__BEGIN_DECLS
void		endhostent __P((void));
void		endnetent __P((void));
void		endprotoent __P((void));
void		endservent __P((void));
struct hostent	*gethostbyaddr __P((const void *, socklen_t, int));
#if defined(__EXT_QNX)
struct hostent	*gethostbyaddr_r __P((const void *, socklen_t, int, struct hostent *, char *, int, int *));
#endif
struct hostent	*gethostbyname __P((const char *));
#if defined(__EXT_QNX)
struct hostent	*gethostbyname_r __P((const char *, struct hostent *, char *, int, int *));
#endif
#if defined(__EXT_BSD)
struct hostent	*gethostbyname2 __P((const char *, int));
#endif
#if defined(__EXT_QNX)
struct hostent *gethostbyname2_r __P((const char *, int, struct hostent *, char *, int, int *));
#endif
struct hostent	*gethostent __P((void));
#if defined(__EXT_QNX)
struct hostent	*gethostent_r __P((FILE **, struct hostent *, char *, int, int *));
#endif
struct netent	*getnetbyaddr __P((uint32_t, int));
struct netent	*getnetbyname __P((const char *));
struct netent	*getnetent __P((void));
struct protoent	*getprotobyname __P((const char *));
struct protoent	*getprotobynumber __P((int));
struct protoent	*getprotoent __P((void));
struct servent	*getservbyname __P((const char *, const char *));
struct servent	*getservbyport __P((int, const char *));
struct servent	*getservent __P((void));
#if defined(__EXT_BSD)
void		herror __P((const char *));
const char	*hstrerror __P((int));
#endif
void		sethostent __P((int));
void		setnetent __P((int));
void		setprotoent __P((int));
int		getaddrinfo __P((const char *, const char *,
				 const struct addrinfo *, struct addrinfo **));
int		getnameinfo __P((const struct sockaddr *, socklen_t, char *,
				 socklen_t, char *, socklen_t, int));
void		freeaddrinfo __P((struct addrinfo *));
const char	*gai_strerror __P((int));
void		setservent __P((int));
__END_DECLS

#endif
