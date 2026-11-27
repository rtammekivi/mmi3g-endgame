


















#ifndef _TIME_H_INCLUDED

#if defined(__WATCOMC__) && !defined(_ENABLE_AUTODEPEND)
 #pragma read_only_file;
#endif

#ifndef __PLATFORM_H_INCLUDED
#include <sys/platform.h>
#endif

#if !defined(__cplusplus) || defined(_STD_USING) || defined(_GLOBAL_USING)
#define _TIME_H_INCLUDED
#endif

#ifndef _TIME_H_DECLARED
#define _TIME_H_DECLARED

_C_STD_BEGIN

#if defined(__TIME_T)
typedef __TIME_T	time_t;
#undef __TIME_T
#endif

#if defined(__CLOCK_T)
typedef __CLOCK_T	clock_t;
#undef __CLOCK_T
#endif

#if defined(__SIZE_T)
typedef __SIZE_T	size_t;
#undef __SIZE_T
#endif

_C_STD_END

#if defined(__TIMER_T)
typedef __TIMER_T	timer_t;
#undef __TIMER_T
#endif

#if defined(__CLOCKID_T)
typedef __CLOCKID_T	clockid_t;
#undef __CLOCKID_T
#endif

#if defined(__TIMESPEC)
__TIMESPEC;
#undef __TIMESPEC
#endif

#include <_pack64.h>

#ifndef NULL
  #define NULL   0
#endif

#ifndef __SYSCONF_DEFINED
#define __SYSCONF_DEFINED
__BEGIN_DECLS
extern long     _sysconf(int __name);
__END_DECLS
#endif







#define CLOCKS_PER_SEC  1000000

#define CLK_TCK     _sysconf(3)

struct itimerspec {
    struct timespec it_value,
                    it_interval;
    } ;


#define CLOCK_REALTIME				0
#if defined(__EXT_QNX)
#define CLOCK_SOFTTIME				1
#endif
#if defined(__EXT_POSIX1_200112)
#define CLOCK_MONOTONIC				2
#endif
#if defined(__EXT_POSIX1_200112)
#define CLOCK_PROCESS_CPUTIME_ID	3
#define CLOCK_THREAD_CPUTIME_ID		4
#endif



#define TIMER_ABSTIME       0x80000000

__BEGIN_DECLS

#if defined(__EXT_POSIX1_199309)

struct sigevent;

extern int clock_getres(clockid_t __clock_id, struct timespec *__res );
extern int clock_gettime(clockid_t __clock_id, struct timespec *__tp );
#if defined(__NYI)
extern int clock_setres(clockid_t __clock_id, struct timespec *__res );
#endif
extern int clock_settime(clockid_t __clock_id, const struct timespec *__tp );
#if defined(__EXT_POSIX1_200112)
#if defined(__PID_T)
typedef __PID_T	pid_t;
#undef __PID_T
#endif
extern int clock_getcpuclockid(pid_t __pid, clockid_t *__clock_id);
#endif
extern int nanosleep( const struct timespec *__rqtp, struct timespec *__rmtp );
extern int timer_create ( clockid_t __clock_id, struct sigevent *__evp, timer_t *__timerid );
extern int timer_delete ( timer_t __timerid );
extern int timer_getoverrun( timer_t __timerid);
extern int timer_gettime ( timer_t __timerid, struct itimerspec *__value );
extern int timer_settime ( timer_t __timerid, int __flags, struct itimerspec *__value, struct itimerspec *__ovalue );
#endif

#if defined(__EXT_QNX)
extern int nanosleep_abs(clockid_t __clock_id, const struct timespec *__rqtp);
extern int nanosleep_rel(clockid_t __clock_id, const struct timespec *__rqtp, struct timespec *__rmtp );
#endif
#if defined(__EXT_POSIX1_200112)
extern int clock_nanosleep(clockid_t __clock_id, int __flags, const struct timespec *__rqtp, struct timespec *__rmtp );
#endif
#if defined(__EXT_QNX)
extern int timer_getexpstatus(timer_t __timerid);
#endif

#if defined(__EXT_QNX)
extern int nanospin_calibrate(int __disable);
extern int nanospin(const struct timespec *__rqtp);
extern void nanospin_count(unsigned long __count);
extern int nanospin_ns(unsigned long __nsec);
extern unsigned long nanospin_ns_to_count(unsigned long __nsec);
extern int timer_timeout(clockid_t __id, int __flags, const struct sigevent *__notify,
		const struct timespec *__ntime, struct timespec *__otime);
extern int timer_timeout_r(clockid_t __id, int __flags, const struct sigevent *__notify,
		const struct timespec *__ntime, struct timespec *__otime);
extern void nsec2timespec(struct timespec *__timespec, _Uint64t __nsec);
extern _Uint64t timespec2nsec(const struct timespec *__ts);
#define timespec2nsec(__ts) ((__ts)->tv_sec*(_Uint64t)1000000000+(__ts)->tv_nsec)
#endif

_C_STD_BEGIN
struct  tm {
        int  tm_sec;
        int  tm_min;
        int  tm_hour;
        int  tm_mday;
        int  tm_mon;
        int  tm_year;
        int  tm_wday;
        int  tm_yday;
        int  tm_isdst;
		long int tm_gmtoff;
		const char *tm_zone;
};

extern char *asctime( const struct tm *__timeptr );
extern char *ctime( const time_t *__timer );
extern clock_t clock( void );
extern double difftime( time_t __t1, time_t __t0 );
extern struct tm *gmtime( const time_t *__timer );
extern struct tm *localtime( const time_t *__timer );
extern time_t mktime( struct tm *__timeptr );
extern size_t strftime( char *__s, size_t __maxsiz, const char *__fmt, const struct tm *__tp );
extern time_t time( time_t *__timer );
_C_STD_END

#define	__leap_year(year) ((year% 4) == 0 && ((year% 100) != 0 || (year%400) == 100))

#if defined(_POSIX_SOURCE) || defined(_QNX_SOURCE) || !defined(NO_EXT_KEYS)

extern char *asctime_r( const struct _CSTD tm *__timeptr, char *__buff );
extern char *ctime_r( const _CSTD time_t *__timer, char *__buff );
extern struct _CSTD tm *gmtime_r( const _CSTD time_t *__timer, struct _CSTD tm *__tm );
extern struct _CSTD tm *localtime_r( const _CSTD time_t *__timer, struct _CSTD tm *__tm );
extern void tzset( void );

#if defined(__SLIB_DATA_INDIRECT) && !defined(tzname) && !defined(__SLIB)
  char **__get_tzname_ptr(void);
  #define tzname (__get_tzname_ptr())
#else
  extern char    *tzname[];
#endif
#if defined(__SLIB_DATA_INDIRECT) && !defined(daylight) && !defined(__SLIB)
  int *__get_daylight_ptr(void);
  #define daylight *(__get_daylight_ptr())
#else
  extern int     daylight;
#endif
#if defined(__SLIB_DATA_INDIRECT) && !defined(timezone) && !defined(__SLIB)
  long int *__get_timezone_ptr(void);
  #define timezone *(__get_timezone_ptr())
#else
  extern long  int  timezone;
#endif

#endif

#if defined(__EXT_XOPEN_EX)
extern struct _CSTD tm *getdate(const char *__string);
extern char *strptime(const char *__buf, const char *__format, struct _CSTD tm *__tm);
#endif

#include <_packpop.h>

__END_DECLS

#endif

#ifdef _STD_USING
using std::clock_t; using std::size_t;
using std::time_t; using std::tm;
using std::asctime; using std::clock; using std::ctime;
using std::difftime; using std::gmtime; using std::localtime;
using std::mktime; using std::strftime; using std::time;
#endif

#endif


