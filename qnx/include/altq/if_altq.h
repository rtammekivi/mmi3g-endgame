/*
 * Copyright (C) 1997-2003
 *	Sony Computer Science Laboratories Inc.  All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY SONY CSL AND CONTRIBUTORS ``AS IS'' AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED.  IN NO EVENT SHALL SONY CSL OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
 * OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
 * OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
 * SUCH DAMAGE.
 */



#ifndef _ALTQ_IF_ALTQ_H_INCLUDED
#define	_ALTQ_IF_ALTQ_H_INCLUDED

#ifndef __PLATFORM_H_INCLUDED
#include <sys/platform.h>
#endif

#ifdef _KERNEL
#include <altq/altqconf.h>
#endif

struct altq_pktattr; struct tb_regulator; struct top_cdnr;




struct	ifaltq {

	struct	mbuf *ifq_head;
	struct	mbuf *ifq_tail;
	int	ifq_len;
	int	ifq_maxlen;
	int	ifq_drops;


	int	altq_type;
	int	altq_flags;
	void	*altq_disc;
	struct	ifnet *altq_ifp;

	int	(*altq_enqueue) __P((struct ifaltq *, struct mbuf *,
				     struct altq_pktattr *));
	struct	mbuf *(*altq_dequeue) __P((struct ifaltq *, int));
	int	(*altq_request) __P((struct ifaltq *, int, void *));


	void	*altq_clfier;
	void	*(*altq_classify) __P((void *, struct mbuf *, int));


	struct	tb_regulator *altq_tbr;


	struct top_cdnr *altq_cdnr;
};


#ifdef _KERNEL












struct altq_pktattr {
	void	*pattr_class;
	int	pattr_af;
	caddr_t	pattr_hdr;
};










struct tb_regulator {
	int64_t		tbr_rate;
	int64_t		tbr_depth;

	int64_t		tbr_token;
	int64_t		tbr_filluptime;
	uint64_t	tbr_last;

	int		tbr_lastop;

};


#define	ALTQF_READY	 0x01
#define	ALTQF_ENABLED	 0x02
#define	ALTQF_CLASSIFY	 0x04
#define	ALTQF_CNDTNING	 0x08
#define	ALTQF_DRIVER1	 0x40


#define	ALTQF_CANTCHANGE 	(ALTQF_READY)


#define	ALTDQ_REMOVE		1
#define	ALTDQ_POLL		2


#define	ALTRQ_PURGE		1

#define	ALTQ_IS_READY(ifq)		((ifq)->altq_flags & ALTQF_READY)
#define	ALTQ_IS_ENABLED(ifq)		((ifq)->altq_flags & ALTQF_ENABLED)
#define	ALTQ_NEEDS_CLASSIFY(ifq)	((ifq)->altq_flags & ALTQF_CLASSIFY)
#define	ALTQ_IS_CNDTNING(ifq)		((ifq)->altq_flags & ALTQF_CNDTNING)

#define	ALTQ_SET_CNDTNING(ifq)		((ifq)->altq_flags |= ALTQF_CNDTNING)
#define	ALTQ_CLEAR_CNDTNING(ifq)	((ifq)->altq_flags &= ~ALTQF_CNDTNING)
#define	ALTQ_IS_ATTACHED(ifq)		((ifq)->altq_disc != NULL)

#define	ALTQ_ENQUEUE(ifq, m, pa, err)					\
	(err) = (*(ifq)->altq_enqueue)((ifq),(m),(pa))
#define	ALTQ_DEQUEUE(ifq, m)						\
	(m) = (*(ifq)->altq_dequeue)((ifq), ALTDQ_REMOVE)
#define	ALTQ_POLL(ifq, m)						\
	(m) = (*(ifq)->altq_dequeue)((ifq), ALTDQ_POLL)
#define	ALTQ_PURGE(ifq)							\
	(void)(*(ifq)->altq_request)((ifq), ALTRQ_PURGE, (void *)0)
#define	ALTQ_IS_EMPTY(ifq)		((ifq)->ifq_len == 0)
#define	TBR_IS_ENABLED(ifq)		((ifq)->altq_tbr != NULL)

extern int altq_attach __P((struct ifaltq *, int, void *,
			    int (*)(struct ifaltq *, struct mbuf *,
				    struct altq_pktattr *),
			    struct mbuf *(*)(struct ifaltq *, int),
			    int (*)(struct ifaltq *, int, void *),
			    void *,
			    void *(*)(void *, struct mbuf *, int)));
extern int altq_detach __P((struct ifaltq *));
extern int altq_enable __P((struct ifaltq *));
extern int altq_disable __P((struct ifaltq *));
extern struct mbuf *tbr_dequeue __P((struct ifaltq *, int));
extern int (*altq_input) __P((struct mbuf *, int));
void altq_etherclassify __P((struct ifaltq *, struct mbuf *,
			     struct altq_pktattr *));
#endif

#endif
