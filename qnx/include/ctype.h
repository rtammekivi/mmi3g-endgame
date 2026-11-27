




















#ifndef _CTYPE_H_INCLUDED

#ifndef __PLATFORM_H_INCLUDED
#include <sys/platform.h>
#endif

#if !defined(__cplusplus) || defined(_STD_USING) || defined(_GLOBAL_USING)
#define _CTYPE_H_INCLUDED
#endif

#ifndef _CTYPE_H_DECLARED
#define _CTYPE_H_DECLARED

_C_STD_BEGIN


#define _XB		0x400
#define _XA		0x200
#define _XS		0x100
#define _BB		0x80
#define _CN		0x40
#define _DI		0x20
#define _LO		0x10
#define _PU		0x08
#define _SP		0x04
#define _UP		0x02
#define _XD		0x01

_C_LIB_DECL
typedef const short *_Ctype_t;

_Ctype_t _Getpctype(void);
_Ctype_t _Getptolower(void);
_Ctype_t _Getptoupper(void);

extern _Ctype_t _Ctype;
extern _Ctype_t _Tolotab;
extern _Ctype_t _Touptab;

  #define _Getpctype()		_Ctype
  #define _Getptolower()	_Tolotab
  #define _Getptoupper()	_Touptab

#define _Getchrtype(x)	_Getpctype()[(int)(x)]
#define _CTolower(x)	_Getptolower()[(int)(x)]
#define _CToupper(x)	_Getptoupper()[(int)(x)]
_END_C_LIB_DECL

 #if defined(__cplusplus) && !defined(_NO_CPP_INLINES)

_C_LIB_DECL
inline int isalnum(int _C)
	{
	return (_Getchrtype(_C) & (_DI|_LO|_UP|_XA));
	}

inline int isalpha(int _C)
	{
	return (_Getchrtype(_C) & (_LO|_UP|_XA));
	}

inline int iscntrl(int _C)
	{
	return (_Getchrtype(_C) & _BB);
	}

inline int isdigit(int _C)
	{
	return (_Getchrtype(_C) & _DI);
	}

inline int isgraph(int _C)
	{
	return (_Getchrtype(_C) & (_DI|_LO|_PU|_UP|_XA));
	}

inline int islower(int _C)
	{
	return (_Getchrtype(_C) & _LO);
	}

inline int isprint(int _C)
	{
	return (_Getchrtype(_C) & (_DI|_LO|_PU|_SP|_UP|_XA));
	}

inline int ispunct(int _C)
	{
	return (_Getchrtype(_C) & _PU);
	}

inline int _Isspace(int _C)
	{
	return (_Getchrtype(_C) & (_CN|_SP|_XS));
	}

inline int isspace(int _C)
	{
	return (_Isspace(_C));
	}

inline int isupper(int _C)
	{
	return (_Getchrtype(_C) & _UP);
	}

inline int isxdigit(int _C)
	{
	return (_Getchrtype(_C) & _XD);
	}

inline int isblank(int _C)
	{
	return (_Getchrtype(_C) & (_SP|_XB));
	}

inline int tolower(int _C)
	{
	return (_CTolower(_C));
	}

inline int toupper(int _C)
	{
	return (_CToupper(_C));
	}
_END_C_LIB_DECL

#ifdef __EXT_XOPEN_EX

inline int _tolower(int _C) {
	return (_CSTD _Tolotab[_C]); }

inline int _toupper(int _C) {
	return (_CSTD _Touptab[_C]); }

inline int isascii(int _C) {
	return ((unsigned)(_C) <= 0x7f); }

inline int toascii(int _C) {
	return ((_C) & 0x7f); }

#endif

inline int __isascii(int _C) {
	return ((unsigned)(_C) <= 0x7f); }

inline int __toascii(int _C) {
	return ((int)(_C) & 0x7f); }

inline int __iscsymf(int _C) {
	return (_CSTD isalpha(_C)||(_C)=='_'); }

inline int __iscsym(int _C) {
	return (_CSTD isalnum(_C)||(_C)=='_'); }

 #else

_C_LIB_DECL

extern int isalnum(int), isalpha(int), iscntrl(int);
extern int isdigit(int), isgraph(int), islower(int);
extern int isprint(int), ispunct(int), isspace(int);
extern int isupper(int), isxdigit(int), tolower(int);
extern int toupper(int), isblank(int);

#ifdef __EXT_XOPEN_EX
extern int _tolower(int), _toupper(int);
extern int isascii(int), toascii(int);
#endif
extern int __isascii(int), __toascii(int);
extern int __iscsymf(int), __iscsym(int);

_END_C_LIB_DECL

  #define isalnum(c)	(_Getchrtype(c) & (_DI|_LO|_UP|_XA))
  #define isalpha(c)	(_Getchrtype(c) & (_LO|_UP|_XA))
  #define iscntrl(c)	(_Getchrtype(c) & _BB)
  #define isdigit(c)	(_Getchrtype(c) & _DI)
  #define isgraph(c)	(_Getchrtype(c) & (_DI|_LO|_PU|_UP|_XA))
  #define islower(c)	(_Getchrtype(c) & _LO)
  #define isprint(c)	(_Getchrtype(c) & (_DI|_LO|_PU|_SP|_UP|_XA))
  #define ispunct(c)	(_Getchrtype(c) & _PU)
  #define isspace(c)	(_Getchrtype(c) & (_CN|_SP|_XS))
  #define isupper(c)	(_Getchrtype(c) & _UP)
  #define isxdigit(c)	(_Getchrtype(c) & _XD)
  #define isblank(c)	(_Getchrtype(c) & (_SP|_XB))

   #define tolower(c)	_CTolower(c)
   #define toupper(c)	_CToupper(c)

#ifdef __EXT_XOPEN_EX
#define _tolower(__c)	_CTolower(__c)
#define _toupper(__c)	_CToupper(__c)
#define isascii(__c)	((unsigned)(__c) <= 0x7f)
#define toascii(__c)	((__c) & 0x7f)
#endif
#define __iscsymf(__c)	(isalpha(__c)||((__c)=='_'))
#define __iscsym(__c)	(isalnum(__c)||((__c)=='_'))
#define __isascii(__c)	((unsigned)(__c) <= 0x7f)
#define __toascii(__c)	((__c) & 0x7f)

 #endif

_C_STD_END
#endif

#ifdef _STD_USING
using _CSTD isalnum; using _CSTD isalpha; using _CSTD iscntrl;
using _CSTD isdigit; using _CSTD isgraph; using _CSTD islower;
using _CSTD isprint; using _CSTD ispunct; using _CSTD isspace;
using _CSTD isupper; using _CSTD isxdigit; using _CSTD tolower;
using _CSTD toupper; using _CSTD isblank;
#ifdef __EXT_XOPEN_EX
using _CSTD toascii; using _CSTD isascii;
#endif

#endif

#endif







