

















#ifndef __RSRCDBMGR_H_INCLUDED
#define __RSRCDBMGR_H_INCLUDED

#ifndef __PLATFORM_H_INCLUDED
#include <sys/platform.h>
#endif

#ifndef __SYSMSG_H_INCLUDED
#include _NTO_HDR_(sys/sysmsg.h)
#endif

#include _NTO_HDR_(_pack64.h)

__BEGIN_DECLS




#define RSRCDBMGR_TYPE_MASK		0xff
enum _rsrc_types {
	RSRCDBMGR_MEMORY			= 0,
	RSRCDBMGR_IRQ,
	RSRCDBMGR_IO_PORT,
	RSRCDBMGR_DMA_CHANNEL,
	RSRCDBMGR_PCI_MEMORY,
	RSRCDBMGR_RESERVED_5,
	RSRCDBMGR_RESERVED_6,
	RSRCDBMGR_RESERVED_7,
	RSRCDBMGR_TYPE_COUNT		= 8
};




#define RSRCDBMGR_FLAG_MASK		0xffffff00
#define RSRCDBMGR_FLAG_USED		0x00000100

#define RSRCDBMGR_FLAG_ALIGN	0x00000200
#define RSRCDBMGR_FLAG_RANGE	0x00000400
#define RSRCDBMGR_FLAG_SHARE	0x00000800
#define RSRCDBMGR_FLAG_TOPDOWN	0x00001000
#define RSRCDBMGR_FLAG_NAME		0x00002000
#define RSRCDBMGR_FLAG_LIST		0x00004000




#define RSRCDBMGR_FLAG_RSVP		0x00004000
#define RSRCDBMGR_FLAG_NOREMOVE	0x00008000




typedef struct _rsrc_alloc {
	_Uint64t	start;
	_Uint64t	end;
	_Uint32t	flags;
	const char	*name;
} rsrc_alloc_t;

typedef struct _rsrc_request {
	_Uint64t	length;
	_Uint64t	align;
	_Uint64t	start;
	_Uint64t	end;
	_Uint32t	flags;
	_Uint32t	zero[2];
	const char *name;
} rsrc_request_t;

typedef struct {
	_Int32t		major;
	_Int32t		minor;
	_Int32t		flags;
	const char *name;
} rsrc_minor_request_t;











int rsrcdbmgr_create(rsrc_alloc_t *__item, int __count);
int rsrcdbmgr_destroy(rsrc_alloc_t *__item, int __count);
























int rsrcdbmgr_attach(rsrc_request_t *__list, int __count);
int rsrcdbmgr_detach(rsrc_request_t *__list, int __count);






int rsrcdbmgr_query(rsrc_alloc_t *list, int listcnt, int start, _Uint32t type);
















int rsrcdbmgr_query_name(rsrc_alloc_t *__list, int __listcnt, int __start,
                         pid_t __pid, char *__name, unsigned __flags);







int rsrcdbmgr_minor_attach(int __major, int __minor_request);
int rsrcdbmgr_minor_detach(int __major, int __minor);

dev_t rsrcdbmgr_devno_attach(const char *__name, int __minor_request, int __flags);
int rsrcdbmgr_devno_detach(dev_t __devno, int __flags);

__END_DECLS

#include _NTO_HDR_(_packpop.h)

#endif


