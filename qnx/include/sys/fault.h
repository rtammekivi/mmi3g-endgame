

















#ifndef __FAULT_H_INCLUDED
#define __FAULT_H_INCLUDED

#ifndef __PLATFORM_H_INCLUDED
#include <sys/platform.h>
#endif

#include _NTO_HDR_(_pack64.h)

typedef struct {
	long bits[2];
} fltset_t;

#include _NTO_HDR_(_packpop.h)

#define	FLTILL		1
#define	FLTPRIV		2
#define	FLTBPT		3
#define	FLTTRACE	4
#define	FLTACCESS	5
#define	FLTBOUNDS	6
#define	FLTIOVF		7
#define	FLTIZDIV	8
#define	FLTFPE		9
#define	FLTSTACK	10
#define	FLTPAGE		11


#define _FIRST_CPU_FAULT	32

#include _NTO_CPU_HDR_(fault.h)

#endif


