


















#ifndef __STORAGE_H_INCLUDED
#define __STORAGE_H_INCLUDED

#ifndef __PLATFORM_H_INCLUDED
#include <sys/platform.h>
#endif

#include _NTO_HDR_(_pack64.h)

__BEGIN_DECLS




struct _thread_local_storage {
	void						(*exitfunc)(void *);
	void						*arg;
	int							*errptr;
	int							errval;
	unsigned					flags;
	int							pid;
	int							tid;
	unsigned					owner;
	void						*stackaddr;
	unsigned					reserved1;
	unsigned					numkeys;
	void						**keydata;
	void						*cleanup;
	void						*fpuemu_data;
	void						*reserved2[2];
};




extern struct _thread_local_storage		*__tls(void) __attribute__((__const__));





struct _process_local_storage {
	void						*(*getgot)(void *__pltaddr);
	void						(*mathemulator)(unsigned sigcode, void **pdata, void *regs);
	void						*dll_list;
	void						*reserved[6];
	void						(*threadwatch)(int __tid);
};

__END_DECLS

#include _NTO_HDR_(_packpop.h)

#endif


