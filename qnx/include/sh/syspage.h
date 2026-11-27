


















#ifndef __SYSPAGE_H_INCLUDED
#error sh/syspage.h should not be included directly.
#endif

#ifdef __SH__

extern struct cpupage_entry *_cpupage_ptr;

#endif

#if defined(ENABLE_DEPRECATED_SYSPAGE_SECTIONS)



#define SH_HW_BUS_ISA		(1UL <<  0)
#define SH_HW_BUS_EISA		(1UL <<  1)
#define SH_HW_BUS_PCI		(1UL <<  2)
#define SH_HW_BUS_MCA		(1UL <<  3)
#define SH_HW_BUS_VME		(1UL <<  2)

struct sh_boxinfo_entry {
	unsigned long	hw_flags;
	unsigned long	spare [9];
};
#endif

struct sh_syspage_entry {
	syspage_entry_info	DEPRECATED_SECTION_NAME(boxinfo);
	_SPPTR(_Uint32t)	exceptptr;
	volatile unsigned long imask;
	unsigned long	flags;
};

#define SH_SYSPAGE_FLAGS_PERMANENT_MAP		0x1

struct sh_kernel_entry {
	unsigned long	code[2];
};



