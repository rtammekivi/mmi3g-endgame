















#ifndef _YVALS
#define _YVALS
#include <sys/platform.h>

#define _CPPLIB_VER	402

#ifdef __EXT_ANSIC_199901
#define _C99	1
#endif

#if defined(__GNUC__) && (2 <= __GNUC__) && (!__STRICT_ANSI__)
#define _C99 1
#endif



 #if defined(i386) || defined(__i386) \
	|| defined(__i386__) || defined(_M_IX86)
  #define _FPP_TYPE	_FPP_X86
 #elif defined(_MIPS) || defined(_MIPS_) || defined(_M_MRX000) \
    || defined(__MIPS__)
  #define _FPP_TYPE	_FPP_MIPS
 #elif defined(__ppc__) || defined(_POWER) || defined(_M_PPC) \
    || defined(__PPC__)
  #define _FPP_TYPE	_FPP_PPC
 #elif defined(_ARM_) || defined(__ARM__)
  #define _FPP_TYPE	_FPP_ARM
 #elif defined(_SH4_) || defined(__SH__)
  #define _FPP_TYPE	_FPP_SH4
 #else
#error unknown compilation environment
 #endif

  #define _POSIX_C_LIB	1

#ifdef __QNX__

#define _UNINITALIZED_IS_ZERO		1


#define _TERMINATION_CLEANUP		0


#define _ADD_POSIX					1


#define _DEFAULT_LOCFILE	"/usr/share/locale/locale.file"

#endif

 #if !defined(_HAS_C9X) && defined(_C99)
  #define _HAS_C9X	1
 #endif

 #define _HAS_C9X_IMAGINARY_TYPE	(_HAS_C9X && __EDG__ \
	&& !defined(__cplusplus))

 #if !defined(_ECPP) && defined(_ABRCPP)
  #define _ECPP
 #endif

 #if !defined(_IS_EMBEDDED) && defined(_ECPP)
  #define _IS_EMBEDDED	1
 #endif


#undef _HAS_EXCEPTIONS
 #ifndef _HAS_EXCEPTIONS
  #ifndef _NO_EX
   #define _HAS_EXCEPTIONS	1

  #else
   #define _HAS_EXCEPTIONS	0
  #endif

 #endif





 #ifndef _HAS_NAMESPACE
  #ifndef _NO_NS
   #define _HAS_NAMESPACE	1

  #else
   #define _HAS_NAMESPACE	0
  #endif

 #endif

 #if !defined(_STD_USING) && defined(__cplusplus) \
	&& (defined(_C_IN_NS) || 1 < _ALT_NS)
  #define _STD_USING

 #elif defined(_STD_USING) && !defined(__cplusplus)
  #undef _STD_USING
 #endif

 #if !defined(_HAS_STRICT_LINKAGE) \
	&& __EDG__ && !defined(_WIN32_C_LIB)
  #define _HAS_STRICT_LINKAGE	1
 #endif


 #define _MULTI_THREAD	1

#define _GLOBAL_LOCALE	1
#define _FILE_OP_LOCKS	1
#define _IOSTREAM_OP_LOCKS	1


#define _COMPILER_TLS	0
#define _TLS_QUAL

  #define _HAS_IMMUTABLE_SETS	1
 #define _HAS_TRADITIONAL_IOSTREAMS	1
 #define _HAS_TRADITIONAL_ITERATORS	0
 #define _HAS_TRADITIONAL_POS_TYPE	0
 #define _HAS_TRADITIONAL_STL	1

 #define _ADDED_C_LIB	1
 #define _USE_EXISTING_SYSTEM_NAMES	1

 #if !defined(_HAS_STRICT_CONFORMANCE)
  #define _HAS_STRICT_CONFORMANCE	0
 #endif

 #if !defined(_HAS_ITERATOR_DEBUGGING) \
	&& (defined(_STL_DB) || defined(_STLP_DEBUG))
  #define _HAS_ITERATOR_DEBUGGING	1
 #endif


 #if 199901L <= __STDC_VERSION__
 #if defined(__GNUC__) && defined(__cplusplus)
  #define _C99_float_complex	float __complex__
  #define _C99_double_complex	double __complex__
  #define _C99_ldouble_complex	long double __complex__
 #endif
 #endif


 #define _CRTIMP
 #define _CDECL

  #define _LONGLONG	long long
  #define _ULONGLONG	unsigned long long
  #define _LLONG_MAX	0x7fffffffffffffffLL
  #define _ULLONG_MAX	0xffffffffffffffffULL

_C_STD_BEGIN

#define _DBIAS	0x3fe
#define _DOFF	4
#define _FBIAS	0x7e
#define _FOFF	7
#define _FRND	1


#define _BITS_BYTE	8
#define _C2			1
#define _MBMAX		8
#define _ILONG		1

 #if defined(__s390__) || defined(__CHAR_UNSIGNED__)  \
	|| defined(_CHAR_UNSIGNED)
  #define _CSIGN	0

 #else
  #define _CSIGN	1
 #endif

#define _MAX_EXP_DIG	8
#define _MAX_INT_DIG	32
#define _MAX_SIG_DIG	36


#define _EXFAIL	1


#define _FNAMAX	260
#define _FOPMAX	20
#define _TNAMAX	16

  #define _FD_NO(str) ((str)->_Handle)
 #define _FD_VALID(fd)	(0 <= (fd))
 #define _FD_INVALID	(-1)
 #define _SYSCH(x)	x


#define _MEMBND	3U


#define _CPS	1
#define _TBIAS	((70 * 365LU + 17) * 86400)
_C_STD_END



 #if _MULTI_THREAD
_EXTERN_C
void _Locksyslock(int);
void _Unlocksyslock(int);
_END_EXTERN_C

 #else
  #define _Locksyslock(x)	(void)0
  #define _Unlocksyslock(x)	(void)0
 #endif


 #define _LOCK_LOCALE	0
 #define _LOCK_MALLOC	1
 #define _LOCK_STREAM	2
 #define _LOCK_DEBUG	3
 #define _MAX_LOCK		4

 #if _IOSTREAM_OP_LOCKS
  #define _MAYBE_LOCK

 #else
  #define _MAYBE_LOCK	\
	if (_Locktype == _LOCK_MALLOC || _Locktype == _LOCK_DEBUG)
 #endif

 #ifdef __cplusplus
_STD_BEGIN
extern "C++" {

class _Lockit
	{
public:

  #if !_MULTI_THREAD
   #define _LOCKIT(x)

	explicit _Lockit()
		{
		}

	explicit _Lockit(int)
		{
		}

	~_Lockit()
		{
		}

  #elif defined(_WIN32_WCE) || defined(_MSC_VER)
   #define _LOCKIT(x)	lockit x

	explicit _Lockit();
	explicit _Lockit(int);
	~_Lockit();

private:
	int _Locktype;

  #else
   #define _LOCKIT(x)	lockit x

	explicit _Lockit()
		: _Locktype(_LOCK_MALLOC)
		{
		_MAYBE_LOCK
			_Locksyslock(_Locktype);
		}

	explicit _Lockit(int _Type)
		: _Locktype(_Type)
		{
		_MAYBE_LOCK
			_Locksyslock(_Locktype);
		}

	~_Lockit()
		{
		_MAYBE_LOCK
			_Unlocksyslock(_Locktype);
		}

private:
	int _Locktype;
  #endif

public:
	_Lockit(const _Lockit&);
	_Lockit& operator=(const _Lockit&);
	};

class _Mutex
	{
public:

  #if !_MULTI_THREAD || !_IOSTREAM_OP_LOCKS
    void _Lock()
		{
		}

	void _Unlock()
		{
	}

  #else
	_Mutex();
	~_Mutex();
	void _Lock();
	void _Unlock();

private:
	_Mutex(const _Mutex&);
	_Mutex& operator=(const _Mutex&);
	void *_Mtx;
  #endif

	};
}
_STD_END
 #endif


#define _ATEXIT_T	void
#define _Atexit(x)	atexit(x)

#define _MAX	max
#define _MIN	min

 #define _TEMPLATE_STAT

#endif







