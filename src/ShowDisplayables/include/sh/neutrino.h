#ifndef __SH_NEUTRINO_H_INCLUDED
#define __SH_NEUTRINO_H_INCLUDED












extern volatile unsigned long *__shadow_imask;

static __inline__ unsigned long __attribute__((__unused__)) __sh_imask(void)
{
    return *__shadow_imask;
}

#endif
