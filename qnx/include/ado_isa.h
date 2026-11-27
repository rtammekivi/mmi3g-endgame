
















#ifndef _ADO_ISA_H_INCLUDED_
#define _ADO_ISA_H_INCLUDED_

#if defined(__X86__)


#define ISADMA_MODE_READ		0x44
#define ISADMA_MODE_WRITE		0x48
#define ISADMA_MODE_AUTOINIT	0x10


typedef struct ado_isadma ado_isadma_t;


struct ado_isadma {
	uint32_t channel;
	uint32_t mode;
	ado_pcm_dmabuf_t *buf;
};



void ado_isadma_configure (ado_isadma_t *isadma);
void ado_isadma_release (ado_isadma_t *isadma);
uint32_t ado_isadma_remainder (ado_isadma_t *isadma);

#endif
#endif
