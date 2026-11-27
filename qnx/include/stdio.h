





















#ifndef _STDIO_H_INCLUDED

#if defined(__WATCOMC__) && !defined(_ENABLE_AUTODEPEND)
 #pragma read_only_file;
#endif

#ifndef __PLATFORM_H_INCLUDED
#include <sys/platform.h>
#endif

#if !defined(__cplusplus) || defined(_STD_USING) || defined(_GLOBAL_USING)
#define _STDIO_H_INCLUDED
#endif

#ifndef _STDIO_H_DECLARED
#define _STDIO_H_DECLARED

#include <_pack64.h>

_C_STD_BEGIN

#define _HAS_DINKUM_CLIB 1

#if defined(__SIZE_T)
typedef __SIZE_T	size_t;
#undef __SIZE_T
#endif

#ifndef _SYSCH_T
typedef char _Sysch_t;
#define _SYSCH_T
#endif

_C_STD_END

#if defined(__OFF_T)
typedef __OFF_T		off_t;
#undef __OFF_T
#endif

#if defined(__OFF64_T)
typedef __OFF64_T   off64_t;
#undef __OFF64_T
#endif

#ifndef NULL
#define NULL   		_NULL
#endif

#define BUFSIZ          1024
#define _NFILES         16
#define FILENAME_MAX    255

#define _IOFBF		0
#define _IOLBF		1
#define _IONBF		2

typedef struct _Filet {
	unsigned int	_Mode;
	int				_Handle;
	unsigned char	*_Buf;
	unsigned char	*_Bend;
	unsigned char	*_Next;
	unsigned char	*_Rend;
	unsigned char	*_Wend;
	unsigned char	*_Rback;
	_Wchart			*_WRback;
	_Wchart			_WBack[2];
	unsigned char	*_Rsave;
	unsigned char	*_WRend;
	unsigned char	*_WWend;
	_Mbstatet		_Wstate;
	struct _Filet	*_NextFile;
	unsigned char	_Back[2];
	unsigned char	_Cbuf;
	void *_Flock;
	unsigned char	_Spare[4];
} _Filet;

_C_STD_BEGIN
#define _FD_TYPE		int
#define __iobuf			_Filet
typedef _Filet			FILE;

#if defined(__FPOS_T)
typedef __FPOS_T		fpos_t;
#undef __FPOS_T
#endif

_C_STD_END

#define FOPEN_MAX   _NFILES

__BEGIN_DECLS

extern _CSTD FILE *_Files[FOPEN_MAX];







#define stdin		(&_CSTD _Stdin)
#define stdout		(&_CSTD _Stdout)
#define stderr		(&_CSTD _Stderr)
_C_STD_BEGIN
extern FILE _Stdin, _Stdout, _Stderr;
_C_STD_END

#define EOF         (-1)

#if defined(__SLIB_DATA_INDIRECT) && !defined(_Multi_threaded) && !defined(__SLIB)
  int *__get_Multi_threaded_ptr(void);
  #define _Multi_threaded (*__get_Multi_threaded_ptr())
#else
  extern int          _Multi_threaded;
#endif
#if !defined(__EXT_POSIX1_199506)
#define _Multi_threaded			0
#endif

#define SEEK_SET    0
#define SEEK_CUR    1
#define SEEK_END    2



#define _MULTI_THREAD       1

#if _MULTI_THREAD
#define _Lockfile(str)        _Lockfilelock(str)
#define _Unlockfile(str)      _Unlockfilelock(str)

void _Lockfilelock(_Filet *);
void _Unlockfilelock(_Filet *);

#else
#define _Lockfile(x)          (void)0
#define _Unlockfile(x)        (void)0
#endif

#if defined(__EXT_POSIX1_199009)
#define L_cuserid   14
#define L_ctermid   16
#define P_tmpdir    "/tmp"
#endif
#define L_tmpnam    255
#define TMP_MAX     (26*26*26)

#if _LARGEFILE64_SOURCE - 0 > 0
extern _CSTD FILE *fopen64(const char *__filename, const char *__mode);
extern _CSTD FILE *freopen64(const char *__filename, const char *__mode, _CSTD FILE *__fp);
extern _CSTD FILE *tmpfile64(void);
extern int     fseeko64(_CSTD FILE *__fp, off64_t __offset, int __whence);
extern off64_t ftello64(_CSTD FILE *__fp);
#endif

#if _FILE_OFFSET_BITS - 0 == 64
#if defined(__GNUC__)
_C_STD_BEGIN
extern FILE *fopen(const char *, const char *) __asm__("fopen64");
extern FILE *freopen(const char *, const char *, FILE *) __asm__("freopen64");
extern FILE *tmpfile(void) __asm__("tmpfile64");
_C_STD_END
extern int fseeko(_CSTD FILE *, off64_t, int) __asm__("fseeko64");
extern off_t ftello(_CSTD FILE *) __asm__("ftello64");
#elif defined(__WATCOMC__)
#pragma aux fopen "fopen64";
#pragma aux freopen "freopen64";
#pragma aux tmpfile "tmpfile64";
#pragma aux fseeko "fseeko64";
#pragma aux ftello "ftello64";
#elif defined(_PRAGMA_REDEFINE_EXTNAME)
#pragma redefine_extname fopen fopen64
#pragma redefine_extname freopen freopen64
#pragma redefine_extname tmpfile tmpfile64
#pragma redefine_extname fseeko fseeko64
#pragma redefine_extname ftello ftello64
#else
#define fopen fopen64
#define freopen freopen64
#define tmpfile tmpfile64
#define fseeko fseeko64
#define ftello ftello64
#endif
#endif

#if defined(__EXT_UNIX_HIST) || defined(__EXT_POSIX1_200112)
extern char 	*ctermid(char *__s);
#endif
#if defined(__EXT_UNIX_HIST)
extern int		getw(_CSTD FILE *__fp);
#endif
_C_STD_BEGIN
extern void     clearerr( FILE *__fp );
extern int      fclose( FILE *__fp );
extern int      feof( FILE *__fp );
extern int      ferror( FILE *__fp );
extern int      fflush( FILE *__fp );
extern int      fgetc( FILE *__fp );
extern int      fgetpos( FILE *__fp, fpos_t *__pos );
extern char     *fgets( char *__s, int __n, FILE *__fp );
extern FILE     *fopen( const char *__filename, const char *__mode );
extern int      fprintf( FILE *__fp, const char *__format, ... );
extern int      fputc( int __c, FILE *__fp );
extern int      fputs( const char *__s, FILE *__fp );
extern size_t   fread( void *__ptr, size_t __size, size_t __n, FILE *__fp );
extern FILE     *freopen( const char *__filename, const char *__mode, FILE *__fp );
extern int      fscanf( FILE*__fp, const char *__format, ... );
extern int      fseek( FILE *__fp, long int __offset, int __whence );
extern int      fsetpos( FILE *__fp, const fpos_t *__pos );
extern long int ftell( FILE *__fp );
extern size_t   fwrite( const void *__ptr, size_t __size, size_t __n, FILE *__fp );
extern char     *gets( char *__s );
extern void     perror( const char *__s );
extern int      printf( const char *__format, ... );
extern int      puts( const char *__s );
extern int      remove( const char *__filename );
extern int      rename( const char *__old, const char *__new );
extern void     rewind( FILE *__fp );
extern int      scanf( const char *__format, ... );
extern void     setbuf( FILE *__fp, char *__buf );
extern int      setvbuf( FILE *__fp, char *__buf, int __mode, size_t __size );
extern int      sprintf( char *__s, const char *__format, ... );
extern int      sscanf( const char *__s, const char *__format, ... );
extern FILE     *tmpfile( void );
extern char     *tmpnam( char *__s );
extern int      ungetc( int __c, FILE *__fp );
extern int      vfprintf( FILE *__fp, const char *__format, __va_list __arg );
extern int      vprintf( const char *__format, __va_list __arg );
extern int      vsprintf( char *__s, const char *__format, __va_list __arg );
extern int      vsnprintf( char *__s, size_t __size, const char *__format, __va_list __arg) __attribute__((format (printf, 3, 0)));
extern FILE	*fdopen( int __handle, const char *__mode );
extern int	fileno(_CSTD FILE *__fp);
_C_STD_END

extern int      fseeko(_CSTD FILE *__fp, off_t __offset, int __whence);
extern off_t    ftello(_CSTD FILE *__fp);
extern int      putw(int __w, _CSTD FILE *__stream);
extern int      snprintf(char *__s, _CSTD size_t __size, const char *__format, ...) __attribute__((format (printf, 3, 4)));

#if defined(__EXT_QNX)
extern _CSTD FILE *_fsopen( const char *__filename, const char *__mode, int __shflag );
extern int      _grow_handles( int __new_count );
extern int      fcloseall( void );
extern int      fgetchar( void );
extern int      flushall( void );
extern int      fputchar( int __c );
#ifdef _this_belongs_in_a_private_qnx_header
 extern int _input_line_max;
 char   *input_line( _CSTD FILE *, char *, int );
#endif
#endif
#if defined(__EXT_QNX) || defined(__EXT_POSIX1_200112)
extern int      vfscanf( _CSTD FILE *__fp, const char *__format, __va_list __arg ) __attribute__((format (scanf, 2, 0)));
extern int      vscanf( const char *__format, __va_list __arg ) __attribute__((format (scanf, 1, 0)));
extern int      vsscanf( const char *__s, const char *__format, __va_list __arg ) __attribute__((format (scanf, 2, 0)));
#endif

#if defined(__EXT_UNIX_HIST)
#if defined(__SLIB_DATA_INDIRECT) && !defined(optind) && !defined(__SLIB)
   int *__get_optind_ptr(void);
   #define optind (*__get_optind_ptr())
#else
   extern int   optind;
#endif

#if defined(__SLIB_DATA_INDIRECT) && !defined(optarg) && !defined(__SLIB)
   char **__get_optarg_ptr(void);
   #define optarg (*__get_optarg_ptr())
#else
   extern char *optarg;
#endif

#if defined(__SLIB_DATA_INDIRECT) && !defined(opterr) && !defined(__SLIB)
   int *__get_opterr_ptr(void);
   #define opterr (*__get_opterr_ptr())
#else
   extern int   opterr;
#endif

#if defined(__SLIB_DATA_INDIRECT) && !defined(optopt) && !defined(__SLIB)
   int *__get_optopt_ptr(void);
   #define optopt (*__get_optopt_ptr())
#else
   extern int   optopt;
#endif

extern int      getopt(int __argc, char * const __argv[], const char *__optstring);
#endif

#if defined(__EXT_XOPEN_EX) || defined(__EXT_POSIX1_200112)
extern _CSTD FILE     *popen( const char *__filename, const char *__mode );
extern int      pclose( _CSTD FILE *__stream );
#endif
#if defined(__EXT_XOPEN_EX)
extern char		*tempnam(const char *__dir, const char *__pfx);
#endif

__END_DECLS
#ifdef __cplusplus
_C_STD_BEGIN

inline int getc(FILE *_Str)
	{
	return (((_Multi_threaded || _Str->_Next >= _Str->_Rend)
		? fgetc(_Str) : *_Str->_Next++)); }

inline int getchar()
	{
	return (((_Multi_threaded || _Files[0]->_Next >= _Files[0]->_Rend)
	? fgetc(_Files[0]) : *_Files[0]->_Next++)); }

inline int putc(int _C, FILE *_Str)
	{
	return (((_Multi_threaded || _Str->_Next >= _Str->_Wend)
		? fputc(_C, _Str) : (*_Str->_Next++ = _C))); }

inline int putchar(int _C)
	{
	return (((_Multi_threaded || _Files[1]->_Next >= _Files[1]->_Wend)
	? fputc(_C, _Files[1]) : (*_Files[1]->_Next++ = _C))); }
_C_STD_END

#if defined(__EXT_POSIX1_199506)
inline int getc_unlocked(_CSTD FILE *_Str)
	{
	return ((_Str->_Next < _Str->_Rend
		? *_Str->_Next++ : _CSTD fgetc(_Str))); }

inline int getchar_unlocked()
	{
	return ((_Files[0]->_Next < _Files[0]->_Rend
	? *_Files[0]->_Next++ : _CSTD fgetc(_Files[0]))); }

inline int putc_unlocked(int _C, _CSTD FILE *_Str)
	{
	return ((_Str->_Next < _Str->_Wend
		? (*_Str->_Next++ = _C) : _CSTD fputc(_C, _Str))); }

inline int putchar_unlocked(int _C)
	{
	return ((_Files[1]->_Next < _Files[1]->_Wend
	? (*_Files[1]->_Next++ = _C) : _CSTD fputc(_C, _Files[1]))); }
#endif

#else
__BEGIN_DECLS
extern int      getc( FILE *__fp );
extern int      getchar( void );
extern int      putc( int __c, FILE *__fp );
extern int      putchar( int __c );
__END_DECLS
#if defined(__WATCOMC__) && (defined(__SW_BD) || defined(__SW_BM))
#define getc(__fp)          (fgetc)(__fp)
#define putc(__c,__fp)      (fputc)(__c,__fp)
#define getchar()           (fgetc)(_Files[0])
#define putchar(__c)	    (fputc)(__c,_Files[1])
#else
#define getc(__fp) \
	((_Multi_threaded || (__fp)->_Next >= (__fp)->_Rend) ? \
	(fgetc)(__fp) : *(__fp)->_Next++)
#define getchar() \
	((_Multi_threaded || _Files[0]->_Next >= _Files[0]->_Rend) ? \
	(fgetc)(_Files[0]) : *_Files[0]->_Next++)
#define putc(__c, __fp) \
	((_Multi_threaded || (__fp)->_Next >= (__fp)->_Wend) ? \
	(fputc)(__c, __fp) : (*(__fp)->_Next++ = __c))
#define putchar(__c) \
	((_Multi_threaded || _Files[1]->_Next >= _Files[1]->_Wend) ? \
	(fputc)(__c, _Files[1]) : (*_Files[1]->_Next++ = __c))
#endif

#if defined(__EXT_POSIX1_199506)
#if !defined(__WATCOMC__) || !(defined(__SW_BD) || defined(__SW_BM))
#define getc_unlocked(__fp) \
	((__fp)->_Next >= (__fp)->_Rend ? \
	(fgetc)(__fp) : *(__fp)->_Next++)
#define getchar_unlocked() \
	(_Files[0]->_Next >= _Files[0]->_Rend ? \
	(fgetc)(_Files[0]) : *_Files[0]->_Next++)
#define putc_unlocked(__c, __fp) \
	((__fp)->_Next >= (__fp)->_Wend ? \
	(fputc)(__c, __fp) : (*(__fp)->_Next++ = __c))
#define putchar_unlocked(__c) \
	(_Files[1]->_Next >= _Files[1]->_Wend ? \
	(fputc)(__c, _Files[1]) : (*_Files[1]->_Next++ = __c))
#endif
#endif
#endif

#if defined(__EXT_POSIX1_199506)
__BEGIN_DECLS
extern void flockfile(_CSTD FILE *fp);
extern int ftrylockfile(_CSTD FILE *fp);
extern void funlockfile(_CSTD FILE *fp);
__END_DECLS
#endif

#include <_packpop.h>

#endif

#ifdef _STD_USING
using std::fdopen; using std::fileno;
using std::size_t; using std::fpos_t; using std::FILE;
using std::clearerr; using std::fclose; using std::feof;
using std::ferror; using std::fflush; using std::fgetc;
using std::fgetpos; using std::fgets; using std::fopen;
using std::fprintf; using std::fputc; using std::fputs;
using std::fread; using std::freopen; using std::fscanf;
using std::fseek; using std::fsetpos; using std::ftell;
using std::fwrite; using std::getc; using std::getchar;
using std::gets; using std::perror;
using std::putc; using std::putchar;
using std::printf; using std::puts; using std::remove;
using std::rename; using std::rewind; using std::scanf;
using std::setbuf; using std::setvbuf; using std::sprintf;
using std::sscanf; using std::tmpfile; using std::tmpnam;
using std::ungetc; using std::vfprintf; using std::vprintf;
using std::vsprintf; using std::vsnprintf;
#endif

#endif


