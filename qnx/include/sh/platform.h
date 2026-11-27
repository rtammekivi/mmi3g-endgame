


















#ifndef _SH_PLATFORM_H_INCLUDED
#define _SH_PLATFORM_H_INCLUDED

#ifndef __PLATFORM_H_INCLUDED
#error sh/platform.h should not be included directly.
#endif

#if defined(__QNXNTO__)





#if (defined(__GNUC__) && __GNUC__ < 3)
#define	__va_list	__gnuc_va_list






#if defined (__SH3E__) || defined (__SH4_SINGLE__) || defined (__SH4__) || defined (__SH4_SINGLE_ONLY__)

typedef long __va_greg;
typedef float __va_freg;

typedef struct {
  __va_greg * __va_next_o;
  __va_greg * __va_next_o_limit;
  __va_freg * __va_next_fp;
  __va_freg * __va_next_fp_limit;
  __va_greg * __va_next_stack;
} __gnuc_va_list;
#else

typedef void *__gnuc_va_list;

#endif

#if defined (__SH3E__) || defined (__SH4_SINGLE__) || defined (__SH4__) || defined (__SH4_SINGLE_ONLY__)

#define __va_start_stdarg(AP, LASTARG) \
__extension__ \
  ({ \
     (AP).__va_next_fp = (__va_freg *) __builtin_saveregs (); \
     (AP).__va_next_fp_limit = ((AP).__va_next_fp + \
			      (__builtin_args_info (1) < 8 ? 8 - __builtin_args_info (1) : 0)); \
     (AP).__va_next_o = (__va_greg *) (AP).__va_next_fp_limit; \
     (AP).__va_next_o_limit = ((AP).__va_next_o + \
			     (__builtin_args_info (0) < 4 ? 4 - __builtin_args_info (0) : 0)); \
     (AP).__va_next_stack = (__va_greg *) __builtin_next_arg (LASTARG); \
  })

#else

#define __va_start_stdarg(AP, LASTARG) 						\
 ((AP) = ((__gnuc_va_list) __builtin_next_arg (LASTARG)))

#endif






#define __va_alist  __builtin_va_alist
#define __va_dcl    int __builtin_va_alist;...

#if defined (__SH3E__) || defined (__SH4_SINGLE__) || defined (__SH4__) || defined (__SH4_SINGLE_ONLY__)

#define __va_start_vararg(AP) \
__extension__ \
  ({ \
     (AP).__va_next_fp = ((__va_freg *) __builtin_saveregs ()); \
     (AP).__va_next_fp_limit = ((AP).__va_next_fp + \
			      (__builtin_args_info (1) < 8 ? 8 - __builtin_args_info (1) : 0)); \
     (AP).__va_next_o = (__va_greg *) (AP).__va_next_fp_limit; \
     (AP).__va_next_o_limit = ((AP).__va_next_o + \
			     (__builtin_args_info (0) < 4 ? 4 - __builtin_args_info (0) : 0)); \
     (AP).__va_next_stack \
       = ((__va_greg *) __builtin_next_arg (__builtin_va_alist) \
	  - (__builtin_args_info (0) >= 4 || __builtin_args_info (1) >= 8 \
	     ? 1 : 0)); \
  })

#else

#define __va_start_vararg(AP)  ((AP) = (char *) &__builtin_va_alist)

#endif

#ifndef va_end
void va_end (__gnuc_va_list);



enum __va_type_classes {
  __no_type_class = -1,
  __void_type_class,
  __integer_type_class,
  __char_type_class,
  __enumeral_type_class,
  __boolean_type_class,
  __pointer_type_class,
  __reference_type_class,
  __offset_type_class,
  __real_type_class,
  __complex_type_class,
  __function_type_class,
  __method_type_class,
  __record_type_class,
  __union_type_class,
  __array_type_class,
  __string_type_class,
  __set_type_class,
  __file_type_class,
  __lang_type_class
};

#endif
#define __va_end(pvar)	((void)0)

#ifdef __LITTLE_ENDIAN__
#define __LITTLE_ENDIAN_P 1
#else
#define __LITTLE_ENDIAN_P 0
#endif

#define __SCALAR_TYPE(TYPE)					\
  ((TYPE) == __integer_type_class				\
   || (TYPE) == __char_type_class				\
   || (TYPE) == __enumeral_type_class)
















#ifdef __cplusplus
#define __VA_REF &
#else
#define __VA_REF
#endif

#define __va_arg_sh1(AP, TYPE) __extension__ 				\
({(sizeof (TYPE) == 1							\
   ? ({union {TYPE t; char c;} __t;					\
       __asm(""								\
	     : "=r" (__t.c)						\
	     : "0" ((((union { int i, j; } *__VA_REF) (AP))++)->i));	\
       __t.t;})								\
   : sizeof (TYPE) == 2							\
   ? ({union {TYPE t; short s;} __t;					\
       __asm(""								\
	     : "=r" (__t.s)						\
	     : "0" ((((union { int i, j; } *__VA_REF) (AP))++)->i));	\
       __t.t;})								\
   : sizeof (TYPE) >= 4 || __LITTLE_ENDIAN_P				\
   ? (((union { TYPE t; int i;} *__VA_REF) (AP))++)->t			\
   : ((union {TYPE t;TYPE u;}*) ((char *)++(int *__VA_REF)(AP) - sizeof (TYPE)))->t);})

#if defined (__SH3E__) || defined (__SH4_SINGLE__) || defined (__SH4__) || defined (__SH4_SINGLE_ONLY__)

#define __PASS_AS_FLOAT(TYPE_CLASS,SIZE) \
  (TYPE_CLASS == __real_type_class && SIZE == 4)

#define __TARGET_SH4_P 0

#if defined(__SH4__) || defined(__SH4_SINGLE__)
#undef __PASS_AS_FLOAT
#define __PASS_AS_FLOAT(TYPE_CLASS,SIZE) \
  ((TYPE_CLASS == __real_type_class && SIZE <= 8) \
   || (TYPE_CLASS == __complex_type_class && SIZE <= 16))
#undef __TARGET_SH4_P
#define __TARGET_SH4_P 1
#endif

#define __va_arg(pvar,TYPE)					\
__extension__							\
({int __type = __builtin_classify_type (* (TYPE *) 0);		\
  void * __result_p;						\
  if (__PASS_AS_FLOAT (__type, sizeof(TYPE)))			\
    {								\
      if ((pvar).__va_next_fp < (pvar).__va_next_fp_limit)	\
	{							\
	  if (((__type == __real_type_class && sizeof (TYPE) > 4)\
	       || sizeof (TYPE) > 8)				\
	      && (((int) (pvar).__va_next_fp ^ (int) (pvar).__va_next_fp_limit)\
		  & 4))						\
	    (pvar).__va_next_fp++;				\
	  __result_p = &(pvar).__va_next_fp;			\
	}							\
      else							\
	__result_p = &(pvar).__va_next_stack;			\
    }								\
  else								\
    {								\
      if ((pvar).__va_next_o + ((sizeof (TYPE) + 3) / 4)	\
	  <= (pvar).__va_next_o_limit) 				\
	__result_p = &(pvar).__va_next_o;			\
      else							\
	{							\
	  if (sizeof (TYPE) > 4)				\
	   if (! __TARGET_SH4_P)				\
	    (pvar).__va_next_o = (pvar).__va_next_o_limit;	\
								\
	  __result_p = &(pvar).__va_next_stack;			\
	}							\
    } 								\
  __va_arg_sh1(*(void **)__result_p, TYPE);})

#else

#define __va_arg(AP, TYPE) __va_arg_sh1((AP), TYPE)

#endif


#define __va_copy(dest, src) ((dest) = (src))

#endif

#define __JMPBUFSIZE	16
typedef	double			__jmpbufalign;

#else
#error Not configured for target
#endif




#if defined __GNUC__ && ( __GNUC__ >= 4 || (__GNUC__ >= 3 && __GNUC_MINOR__ >= 4))

#if defined __SH4A__ && defined __FAST_MATH__



#define _FAST_SIN(val) __builtin_sin(val)
#define _FAST_COS(val) __builtin_cos(val)
#define _FAST_SINL(val) __builtin_sinl(val)
#define _FAST_COSL(val) __builtin_cosl(val)
#define _FAST_SINF(val) __builtin_sinf(val)
#define _FAST_COSF(val) __builtin_cosf(val)

#endif
#endif


#endif


