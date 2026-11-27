
















#ifndef _ADO_MEMORY_H_INCLUDED_
#define _ADO_MEMORY_H_INCLUDED_


#define	ADO_SHM_DMA_SAFE	(1<<0)
#define	ADO_SHM_DMA_ISA		(1<<1)
#define	ADO_SHM_DMA_16M		(1<<2)


#ifdef ADO_DEBUG

#define		ado_malloc(s)		ado_malloc_debug(s, __FILE__, __LINE__)
#define		ado_calloc(n,s)		ado_calloc_debug(n, s, __FILE__, __LINE__)
#define		ado_realloc(p,s)	ado_realloc_debug(p, s, __FILE__, __LINE__)
#define		ado_strdup(s)		ado_strdup_debug(s, __FILE__, __LINE__)
#define		ado_free(p)			ado_free_debug(p, __FILE__, __LINE__)

#else

#define		ado_malloc			malloc
#define		ado_calloc			calloc
#define		ado_realloc			realloc
#define		ado_strdup			strdup
#define		ado_free			free

#endif





void ado_memory_dump ( void );
void *ado_malloc_debug ( size_t size , const char *filename , int line );
void *ado_calloc_debug ( size_t n , size_t size , const char *filename , int line );
void *ado_realloc_debug ( void *ptr , size_t size , const char *filename , int line );
char *ado_strdup_debug ( const char *src , const char *filename , int line );
void ado_free_debug ( void *ptr , const char *filename , int line );
void ado_memory_dump ( void );
void *ado_device_mmap ( unsigned long addr , unsigned long size );
int ado_device_munmap ( void *addr , unsigned long size );
void *ado_shm_alloc ( size_t size , char *name , int32_t flags , off64_t *phys_addr );
void *ado_shm_mmap ( off64_t phys_addr , size_t size , char *name );
void ado_shm_free ( void *ptr , size_t size , char *name );

#endif
