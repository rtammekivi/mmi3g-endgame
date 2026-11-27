

















#ifndef _LIMITS_H_INCLUDED
#define _LIMITS_H_INCLUDED

#ifndef __PLATFORM_H_INCLUDED
#include <sys/platform.h>
#endif




#define CHAR_BIT    8
#define SCHAR_MIN   (-127-1)
#define SCHAR_MAX   127
#define UCHAR_MAX   255
#if defined(__CHAR_SIGNED__)
 #define CHAR_MIN   SCHAR_MIN
 #define CHAR_MAX   SCHAR_MAX
#elif defined(__CHAR_UNSIGNED__)
 #define CHAR_MIN   0
 #define CHAR_MAX   UCHAR_MAX
#else
#error CHAR sign not defined
#endif
#define MB_LEN_MAX  8

#define SHRT_MIN    (-32767-1)
#define SHRT_MAX    32767
#if __INT_BITS__-0 <= 16
#define USHRT_MAX   65535
#else
#define USHRT_MAX   65535U
#endif

#if __LONG_BITS__-0 == 32
#define LONG_MAX    2147483647L
#define LONG_MIN    (-2147483647L-1)
#define ULONG_MAX   4294967295UL
#elif __LONG_BITS__-0 == 64
#define LONG_MIN   (-9223372036854775807L-1)
#define LONG_MAX   9223372036854775807L
#define ULONG_MAX  18446744073709551615UL
#else
#error __LONG_BITS__ Not valid
#endif

#if __INT_BITS__-0 == 64
#define LLONG_MIN   (-9223372036854775807-1)
#define LLONG_MAX   9223372036854775807
#define ULLONG_MAX  18446744073709551615U
#else
#if defined(__WATCOM_INT64__)
#define LLONG_MIN   (-9223372036854775807I64-1)
#define LLONG_MAX   9223372036854775807I64
#define ULLONG_MAX  18446744073709551615UI64
#else
#define LLONG_MIN   (-9223372036854775807LL-1)
#define LLONG_MAX   9223372036854775807LL
#define ULLONG_MAX  18446744073709551615ULL
#endif
#endif

#if __INT_BITS__-0 == 16
#define INT_MAX    32767
#define INT_MIN    (-32767-1)
#define UINT_MAX   65535U
#elif __INT_BITS__-0 == 32
#define INT_MAX    2147483647
#define INT_MIN    (-2147483647-1)
#define UINT_MAX   4294967295U
#elif __INT_BITS__-0 == 64
#define INT_MIN   (-9223372036854775807-1)
#define INT_MAX   9223372036854775807
#define UINT_MAX  18446744073709551615U
#else
#error __INT_BITS__ Not valid
#endif








#if defined(__EXT_POSIX1_199009)
#define _POSIX_ARG_MAX      4096

#define _POSIX_CHILD_MAX    6

#define _POSIX_LINK_MAX     8
#define _POSIX_MAX_CANON    255

#define _POSIX_MAX_INPUT    255
#define _POSIX_NAME_MAX     14
#define _POSIX_NGROUPS_MAX  0

#define _POSIX_OPEN_MAX     16
#define _POSIX_PATH_MAX     256
#define _POSIX_PIPE_BUF     512

#define _POSIX_SSIZE_MAX    32767

#define _POSIX_STREAM_MAX   8

#define _POSIX_TZNAME_MAX   3


#endif

#if defined(__EXT_POSIX1_199309)
#define _POSIX_AIO_LISTIO_MAX   2
#define _POSIX_AIO_MAX          1
#define _POSIX_DELAYTIMER_MAX   32
#define _POSIX_MQ_OPEN_MAX      8
#define _POSIX_MQ_PRIO_MAX      32
#define _POSIX_RTSIG_MAX        8
#define _POSIX_SEM_NSEMS_MAX    256
#define _POSIX_SEM_VALUE_MAX    32767
#define _POSIX_SIGQUEUE_MAX     32
#define _POSIX_TIMER_MAX        32
#endif

#if defined(__EXT_POSIX1_199506)
#define _POSIX_LOGIN_NAME_MAX                  9
#define _POSIX_THREAD_DESTRUCTOR_ITERATIONS    4
#define _POSIX_THREAD_KEYS_MAX                 128
#define _POSIX_THREAD_THREADS_MAX              64
#define _POSIX_TTY_NAME_MAX                    9
#endif

#if defined(__EXT_POSIX1_200112)
#define _POSIX_SS_REPL_MAX						4
#define SS_REPL_MAX							    USHRT_MAX
#endif

#if defined(__EXT_QNX)
#define _POSIX_INTERRUPT_OVERRUN_MAX    32
#endif

#if defined(__EXT_POSIX1_200112)
#define _POSIX_SYMLOOP_MAX  8


#define _POSIX_SYMLINK_MAX	255
#endif
#if defined(__EXT_QNX)
#define _POSIX_UID_MAX		2
#endif






#define	__NGROUPS_MAX	8
#if defined(__EXT_POSIX1_199009)
#define NGROUPS_MAX __NGROUPS_MAX

#endif








#if defined(__EXT_POSIX1_199009)
#define ARG_MAX         61440
#undef  CHILD_MAX
#undef  OPEN_MAX
#undef  STREAM_MAX
#define TZNAME_MAX      30
#endif

#if defined(__EXT_POSIX1_199309)
#undef AIO_LISTIO_MAX
#undef AIO_MAX
#undef AIO_PRIO_DELTA_MAX
#define DELAYTIMER_MAX  (1<<20)
#undef MQ_OPEN_MAX
#define MQ_PRIO_MAX     _POSIX_MQ_PRIO_MAX
#undef PAGESIZE
#undef RTSIG_MAX
#undef SEM_NSEMS_MAX
#define SEM_VALUE_MAX   (INT_MAX/2)
#undef SIGQUEUE_MAX
#undef TIMER_MAX
#endif

#if defined(__EXT_POSIX1_199506)
#define PTHREAD_DESTRUCTOR_ITERATIONS   _POSIX_THREAD_DESTRUCTOR_ITERATIONS
#define PTHREAD_KEYS_MAX                _POSIX_THREAD_KEYS_MAX
#define PTHREAD_STACK_MIN               256
#undef PTHREAD_THREADS_MAX
#if !defined(_POSIX_C_SOURCE)
#define TTY_NAME_MAX                    32
#define LOGIN_NAME_MAX					256
#else
#undef TTY_NAME_MAX
#undef LOGIN_NAME_MAX
#endif
#endif







#if defined(__EXT_POSIX1_199009)
#define LINK_MAX    65535u
#define PIPE_BUF    5120
#undef MAX_CANNON
#undef MAX_INPUT
#undef NAME_MAX
#undef PATH_MAX



#define BC_BASE_MAX 99
#define BC_DIM_MAX  2048
#define BC_SCALE_MAX    99
#define COLL_ELEM_MAX   4
#define EXPR_NEST_MAX   32
#define LINE_MAX    2048
#define PASTE_FILES_MAX 12
#define RE_DUP_MAX  255
#define SED_PATTERN_MAX 20480
#define SENDTO_MAX  90000L
#define SORT_LINE_MAX   20480
#endif
#if defined(__EXT_UNIX_MISC)
#define NAME_MAX	255
#define PATH_MAX	1024
#endif

#if defined(__EXT_POSIX1_199309)
#undef MIN_ALLOC_SIZE
#undef REC_MIN_XFER_SIZE
#undef REC_MAX_XFER_SIZE
#undef REC_INCR_XFER_SIZE
#undef REC_XFER_ALIGN
#undef MAX_ATOMIC_SIZE
#undef POSIX_REC_INCR_XFER_SIZE
#undef POSIX_ALLOC_SIZE_MIN
#undef POSIX_REC_MAX_XFER_SIZE
#undef POSIX_REC_MIN_XFER_SIZE
#undef POSIX_REC_XFER_ALIGN
#endif





#if defined(__EXT_POSIX1_199009)
#define SSIZE_MAX   INT_MAX
#endif









#if defined(__EXT_POSIX1_199506)
#define _POSIX_CLOCKRES_MIN      20000000
#endif

#if defined(__EXT_POSIX2)
#define _POSIX2_BC_BASE_MAX	99
#define _POSIX2_BC_DIM_MAX	2048
#define _POSIX2_BC_SCALE_MAX	99
#define _POSIX2_BC_STRING_MAX	1000
#define _POSIX2_COLL_WEIGHTS_MAX	2
#define _POSIX2_EXPR_NEST_MAX	32
#define _POSIX2_LINE_MAX	2048
#define _POSIX2_RE_DUP_MAX	255
#endif




#if defined(__EXT_XOPEN_EX)
#define ATEXIT_MAX         32
#define _XOPEN_IOV_MAX	16
#undef IOV_MAX
#undef PASS_MAX
#endif
#if defined(__EXT_XOPEN_EX) || defined(__EXT_POSIX1_200112)
#define BC_STRING_MAX	1000
#define COLL_WEIGHTS_MAX	2
#endif
#if defined(__EXT_XOPEN_EX)
#define WORD_BIT	__INT_BITS__
#define CHARCLASS_NAME_MAX	14
#define NL_ARGMAX	9
#define NL_LANGMAX	14
#define NL_MSGMAX	32767
#undef  NL_NMAX
#define NL_SETMAX	255
#define NL_TEXTMAX	_POSIX2_LINE_MAX
#define NZERO		20
#ifndef TMP_MAX
#define TMP_MAX     (26*26*26)
#endif
#endif

#ifdef __EXT_UNIX_HIST
#ifndef FLT_DIG
#define FLT_DIG         6
#endif
#ifndef FLT_MAX
#define FLT_MAX         3.402823466e+38f
#endif
#ifndef DBL_DIG
#define DBL_DIG         15
#endif
#ifndef DBL_MAX
#define DBL_MAX         1.79769313486231500e+308
#endif
#endif

#if defined(__EXT_QNX)
#define LONGLONG_MIN  LLONG_MIN
#define LONGLONG_MAX  LLONG_MAX
#define ULONGLONG_MAX ULLONG_MAX
#endif




#if defined(__EXT_QNX)
#define SYMLOOP_MAX 16
#undef SYMLINK_MAX
#define _MALLOC_ALIGN         8
#define _QNX_MSG_ALIGN        8
#endif

#endif


