/*
 * Copyright (c) 1991, 1993
 *	The Regents of the University of California.  All rights reserved.
 *
 * This code is derived from software contributed to Berkeley by
 * Berkeley Software Design, Inc.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 * 3. All advertising materials mentioning features or use of this software
 *    must display the following acknowledgement:
 *	This product includes software developed by the University of
 *	California, Berkeley and its contributors.
 * 4. Neither the name of the University nor the names of its contributors
 *    may be used to endorse or promote products derived from this software
 *    without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE REGENTS AND CONTRIBUTORS ``AS IS'' AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED.  IN NO EVENT SHALL THE REGENTS OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
 * OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
 * OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
 * SUCH DAMAGE.
 *
 *	@(#)cdefs.h	8.7 (Berkeley) 1/21/94
 */

#ifndef	__CDEFS_H_INCLUDED
#define	__CDEFS_H_INCLUDED

#ifndef _SYS_CDEFS_H_INCLUDED
  #define	_SYS_CDEFS_H_INCLUDED
#endif

#define _HAS_NAMESPACE	1
#define _STD_USING		1

#if defined(__GNUC__) && (__GNUC__ <= 2)
#define __deprecated__
#endif

#if defined (__cplusplus) || defined(__CPLUSPLUS__)
 #define _XSTD				::std::
 #define _X_STD_BEGIN		namespace std {
 #define _X_STD_END			}
_X_STD_BEGIN
_X_STD_END

 #if _ALT_NS > 0
  #define _STD				::_Dinkum_std::
  #define _STD_BEGIN		namespace _Dinkum_std {
  #define _STD_END			}
  #if _ALT_NS == 1
   #define _CSTD			::
   #define _C_STD_BEGIN
   #define _C_STD_END
  #else
   #define _CSTD			::_Dinkum_std::
   #define _C_STD_BEGIN		namespace _Dinkum_std {
   #define _C_STD_END		}
  #endif
_STD_BEGIN
_STD_END
_X_STD_BEGIN
	using namespace _Dinkum_std;
_X_STD_END
 #else
  #define _STD				::std::
  #define _STD_BEGIN		namespace std {
  #define _STD_END			}
  #if defined(_STD_USING)
   #define _CSTD			::std::
   #define _C_STD_BEGIN		namespace std {
   #define _C_STD_END	}
  #else
   #define _CSTD			::
   #define _C_STD_BEGIN
   #define _C_STD_END
  #endif
 #endif

 #if defined(_STD_USING)
  #undef _GLOBAL_USING
 #endif

 #define _C_LIB_DECL		extern "C" {
 #define _END_C_LIB_DECL	}
 #define _EXTERN_C			extern "C" {
 #define _END_EXTERN_C		}

#else
 #undef _STD_USING

 #define _STD
 #define _STD_BEGIN
 #define _STD_END

 #define _XSTD
 #define _X_STD_BEGIN
 #define _X_STD_END

 #define _CSTD
 #define _C_STD_BEGIN
 #define _C_STD_END

 #define _C_LIB_DECL
 #define _END_C_LIB_DECL
 #define _EXTERN_C
 #define _END_EXTERN_C
#endif

#ifndef __BEGIN_DECLS
	#define	__BEGIN_DECLS	_C_LIB_DECL
#endif
#ifndef __END_DECLS
	#define	__END_DECLS		_END_C_LIB_DECL
#endif

#ifndef _NO_RETURN
#define _NO_RETURN(__fun)	void __fun
#endif








#if defined(__STDC__) || defined(__cplusplus) || defined(__CPLUSPLUS__)
#undef __P
#define	__P(protos)	protos
#define	__CONCAT(x,y)	x ## y
#define	__STRING(x)		#x

#define	__const		const
#define	__signed	signed
#define	__volatile	volatile
#if defined(__cplusplus)
#define	__inline	inline
#else
#if !defined(__GNUC__) && !defined(__INTEL_COMPILER)
#define	__inline
#endif
#if __GNUC__ > 2 || (__GNUC__ == 2 && __GNUC_MINOR__ >= 9) || (__INTEL_COMPILER >= 800)

#else
#define __restrict
#endif
#endif

#else
#define	__P(protos)	()
#define	__CONCAT(x,y)	x y
#define	__STRING(x)	"x"

#if !defined(__GNUC__) && !defined(__INTEL_COMPILER)
#define	__const
#define	__inline
#define	__signed
#define	__volatile
#define __restrict








#ifndef	NO_ANSI_KEYWORDS
#define	const
#define	inline
#define	signed
#define	volatile
#define restrict
#endif
#endif
#endif









#if (!defined(__GNUC__) && !defined(__INTEL_COMPILER)) || (defined(__GNUC__) && __GNUC__ < 2 || (__GNUC__ == 2 && __GNUC_MINOR__ < 5))
#define	__attribute__(x)
#if (defined(__GNUC__) || defined(__INTEL_COMPILER)) && !defined(__STRICT_ANSI__)
#define	__dead		__volatile
#define	__pure		__const
#endif
#endif


#ifndef __dead
#define	__dead
#define	__pure
#endif

#define _Restrict	__restrict

#endif


