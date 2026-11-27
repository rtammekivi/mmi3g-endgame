





#ifndef	_PM_H_INCLUDED
#define	_PM_H_INCLUDED

#ifndef __PLATFORM_H_INCLUDED
#include <sys/platform.h>
#endif

#ifndef _STDINT_H_INCLUDED
#include <stdint.h>
#endif

#ifndef __TYPES_H_INCLUDED
 #include <sys/types.h>
#endif

#ifndef	__NEUTRINO_H_INCLUDED
#include <sys/neutrino.h>
#endif

#include <_pack64.h>

#define	PMM_PATH	"/dev/pmm"
#define	PMM_PREFIX	"/dev/pmm/"

#define	PM_NODE_NEXUS	S_IFDIR





















typedef _Int32t			pm_power_mode_t;

#define	PM_MODE_OFF		0
#define	PM_MODE_STANDBY	(2 << 28)
#define	PM_MODE_IDLE	(4 << 28)
#define	PM_MODE_ACTIVE	(6 << 28)
#define	PM_MODE_UNKNOWN	-1

#define	_PM_MODE_DEVICE		(1 << 28)
#define	_PM_DEVICE_BITS		0x00ffffff
#define	_PM_DEVICE_MASK		(_PM_MODE_DEVICE|_PM_DEVICE_BITS)









#define	PM_DEVICE_BITS(__m)		((__m) & _PM_DEVICE_BITS)
#define	PM_DEVICE_MODE(__m, __d) \
	((__m) | PM_DEVICE_BITS(__d) | _PM_MODE_DEVICE)
#define	PM_IS_DEVICE_MODE(__m)	(((__m) & _PM_MODE_DEVICE) != 0)




#define	PM_VALID_MODE(__m) \
	((__m) >= PM_MODE_OFF && (__m) <= (PM_MODE_ACTIVE|_PM_DEVICE_MASK))




#define	PM_POWER_MODE(__m) \
	(PM_VALID_MODE(__m) ? ((__m) & ~_PM_DEVICE_MASK) : PM_MODE_UNKNOWN)




typedef struct _pm_power_attr {
	pm_power_mode_t		cur_mode;
	pm_power_mode_t		new_mode;
	pm_power_mode_t		nxt_mode;
	pm_power_mode_t		num_modes;
} pm_power_attr_t;





typedef _Uint32t		pm_property_t;

#define	PM_PROPERTY_USER		0x80000000
#define	PM_PROPERTY_MODE_ATTR	0x00000001

typedef struct {
	pm_property_t	id;
	_Uint32t		size;
} pm_property_attr_t;




typedef union {
	int		coid;
	void	*reserved;
} pm_hdl_t;




#define	PM_MODE_FORCE		0x00000001
#define	PM_MODE_URGENT		0x00000002
#define	PM_MODE_NORAM		0x00000010
#define	PM_MODE_HWVOL		0x00000020
#define	PM_MODE_WAKEUP		0x00000040




#define	PM_MODE_DRIVER		0x00010000
#define	PM_MODE_HWEVENT		0x00020000




#define	PM_CHANGE_START		0x00000001
#define	PM_CHANGE_DONE		0x00000002
#define	PM_DRIVER_ATTACH	0x00000004
#define	PM_DRIVER_DETACH	0x00000008







typedef struct pmd_attr			pmd_attr_t;
typedef struct pmd_mode_attr	pmd_mode_attr_t;

struct pmd_mode_attr {
	pm_power_mode_t		mode;
	unsigned			flags;
	union
	{
		_Uint32t flags;
		void   *ptr;
	}
	drvprivate;
	_Uint32t			rsv1;
};

#define	PMD_MODE_ATTR_NORAM		PM_MODE_NORAM
#define	PMD_MODE_ATTR_HWVOL		PM_MODE_HWVOL
#define	PMD_MODE_ATTR_WAKEUP	PM_MODE_WAKEUP




typedef int	(*pmd_setpower_t)(pmd_attr_t *__pmd, unsigned __flags);

struct pmd_attr {
	pm_hdl_t			hdl;
	unsigned			pmm_flags;

	const pmd_mode_attr_t	*cur_attr;
	unsigned				cur_flags;
	const pmd_mode_attr_t	*new_attr;
	unsigned				new_flags;
	pm_power_mode_t			last_active;

	const pmd_mode_attr_t	*modes;
	int						nmodes;

	void				*data;
	pmd_setpower_t		setpower;
	short				setpower_flags;

	short				lock_flag;
	short				want_ex;
	short				lock_sh;

	struct sigevent		event;

	_Uint32t			seqno;
	_Uint32t			reserved[7];
};

#define	_PMD_LOCK_EX	0x00000001
#define	_PMD_WANT_SH	0x00000002




#define	PMD_NO_PSTORE		0x00000001
#define	PMD_NO_PSTORE_INIT	0x00000002

struct sigevent;
struct _iofunc_attr;

__BEGIN_DECLS










extern int	iopower_getattr(int __fd, pm_power_attr_t *__attr);
extern int	iopower_setmode(int __fd, pm_power_mode_t __mode, unsigned __flags);
extern int	iopower_getmodes(int __fd, pm_power_mode_t *__modes, int __nmodes);
extern int	iopower_modeattr(int __fd, pmd_mode_attr_t *__modes, int __nmodes);




extern int	pm_get_power(int __fd, pm_power_attr_t *__attr);
extern int	pm_set_power(int __fd, pm_power_mode_t __mode, unsigned __flags);
extern int	pm_get_modes(int __fd, pm_power_mode_t *__modes, int __nmodes);









extern pm_hdl_t	pm_attach(const char *__name, int __flags);
extern int		pm_detach(pm_hdl_t __hdl);
extern int		pm_create(const char *__name, mode_t __mode);
extern int		pm_unlink(const char *__name);
extern int		pm_valid_hdl(pm_hdl_t __hdl);









extern int	pm_getattr(pm_hdl_t __hdl, pm_power_attr_t *__attr);
extern int	pm_setmode(pm_hdl_t __hdl, pm_power_mode_t __mode, unsigned __flags);
extern int	pm_getmodes(pm_hdl_t __hdl, pm_power_mode_t *__modes, int __nmodes);
extern int	pm_modeattr(pm_hdl_t __hdl, pmd_mode_attr_t *__modes, int __nmodes);
extern int	pm_notify(pm_hdl_t __hdl, unsigned __flags, const struct sigevent *__event);









extern int	pm_get_property(pm_hdl_t __hdl, pm_property_t __id, void *__data, int __size);
extern int	pm_set_property(pm_hdl_t __hdl, pm_property_t __id, void *__data, int __size);
extern int	pm_add_property(pm_hdl_t __hdl, pm_property_t __id, void *__data, int __size);
extern int	pm_properties(pm_hdl_t __hdl, pm_property_attr_t *__list, int __count);
























extern void	pmd_attr_init(pmd_attr_t *__pmd);
extern void	pmd_attr_setpower(pmd_attr_t *__pmd, pmd_setpower_t __func, void *__data);
extern void	pmd_attr_setmodes(pmd_attr_t *__pmd, pm_power_mode_t __mode, const pmd_mode_attr_t *__modes, int __nmodes);
extern int	pmd_attach(const char *__name, pmd_attr_t *__pmd, const struct sigevent *__event, mode_t __mode);
extern int	pmd_detach(pmd_attr_t *__pmd);



















extern int	pmd_setmode(pmd_attr_t *__pmd, pm_power_mode_t __mode, unsigned __flags);
extern int	pmd_activate(pmd_attr_t *__pmd, unsigned __flags);
extern void	pmd_confirm(pmd_attr_t *__pmd, int __error);








extern void	pmd_handler(pmd_attr_t *__pmd);
extern int	pmd_power(void *__ctp, void *__msg, pmd_attr_t *__pmd);























extern int	pmd_lock_shared(pmd_attr_t *__pmd);
extern int	pmd_unlock_shared(pmd_attr_t *__pmd);
extern int	pmd_lock_exclusive(pmd_attr_t *__pmd);
extern int	pmd_unlock_exclusive(pmd_attr_t *__pmd);
extern int	pmd_lock_upgrade(pmd_attr_t *__pmd);
extern int	pmd_lock_downgrade(pmd_attr_t *__pmd);




extern int		_pm_connect(const char *__name, int __flags, mode_t __mode, void *__extra, int __extra_len, void *__response, int __response_len);
extern char *	_pm_pathname(const char *__name);
extern const pmd_mode_attr_t *pmd_validate_mode ( pmd_attr_t *pmd , pm_power_mode_t mode , unsigned *flags );
extern int		_pmd_setmode(pmd_attr_t *__pmd, pm_power_mode_t __mode, unsigned __flags);

__END_DECLS

#include <_packpop.h>

#endif
