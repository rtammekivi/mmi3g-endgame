/* cflags: -gcc=2.95 -O2 -fno-delayed-branch -msmallpools */
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <pthread.h>
#include <limits.h>
#include <sys/mman.h>

#define ALIGN(x)			((unsigned)((((unsigned)(x))+7)&~7))
#define PTRADD(x, y)		((void *)((char *)(x)+(y)))

extern struct free_entry {
	struct free_entry			*next;
	unsigned					size;
}							*_Sfree_list;

extern pthread_mutex_t		_Salloc_mutex;
extern pthread_once_t		_Salloc_once;
extern void					*_curbrk;

static void alloc_prepare(void) {
	pthread_mutex_lock(&_Salloc_mutex);
}

static void alloc_parent(void) {
	pthread_mutex_unlock(&_Salloc_mutex);
}

static void alloc_child(void) {
	static const pthread_mutex_t			mutex = PTHREAD_MUTEX_INITIALIZER;

	_Salloc_mutex = mutex;
}

static void alloc_init(void) {
	(void)pthread_atfork(alloc_prepare, alloc_parent, alloc_child);
}

void *_sreallocfunc(void *data, unsigned old_size, unsigned new_size, unsigned (*alloc)(unsigned size, void **addr)) {
	struct free_entry			*p, *prev, *new, **pp, **fit, *add;

	pthread_once(&_Salloc_once, alloc_init);

	if(pthread_mutex_lock(&_Salloc_mutex) != EOK) {
		return 0;
	}

	if(new_size) {
		new_size = new_size <= sizeof *p ? sizeof *p : ALIGN(new_size);
	}

	add = 0;
addmem:
	pp = fit = &_Sfree_list;
	p = prev = new = 0;
	if(data && old_size) {

		old_size = old_size < sizeof *p ? sizeof *p : ALIGN(old_size);

		if(new_size == old_size) {

			pthread_mutex_unlock(&_Salloc_mutex);
			return data;
		}
		if(new_size && new_size + sizeof *p <= old_size) {

			new = data;
			data = PTRADD(data, new_size);
			old_size -= new_size;
			new_size = 0;
		}

		for(pp = fit, fit = 0, prev = 0; (p = *pp); pp = &(prev = p)->next) {
			if(new_size && (p->size == new_size ||
					(!fit && p->size >= new_size + sizeof *p))) {
				fit = pp;
			}

			if(data && ((unsigned)data >= (unsigned)p && (unsigned)data < ((unsigned)p + p->size))) {
				pthread_mutex_unlock(&_Salloc_mutex);
				return 0;
			}

			if(data && (unsigned)p > (unsigned)data) {
				break;
			}
		}
#if 0
	} else {

		old_size = 0;
		data = 0;
#endif
	}

	if(new_size) {
		if(data && PTRADD(data, old_size) == p) {
			if(new_size == old_size + p->size) {
				*pp = p->next;
				pthread_mutex_unlock(&_Salloc_mutex);
				return data;
			} else if(new_size + sizeof *p <= old_size + p->size) {

				struct free_entry			save = *p;

				prev = PTRADD(data, new_size);
				prev->size = (old_size + save.size) - new_size;
				prev->next = save.next;
				*pp = prev;
				pthread_mutex_unlock(&_Salloc_mutex);
				return data;
			}
		}
		for(fit = fit ? fit : pp; (new = *fit); fit = &new->next) {
			if(new->size == new_size) {
				*fit = new->next;
				if(prev == new) {
					pp = fit;
					prev = 0;
				}
				break;
			}
			if(new->size >= new_size + sizeof *new) {
				p = PTRADD(new, new_size);
				p->size = new->size - new_size;
				p->next = new->next;
				*fit = p;
				if(prev == new) {
					pp = &p->next;
					prev = p;
				}
				break;
			}
		}
		if(!new) {
			unsigned					size;

			if(alloc && (size = alloc(new_size + sizeof *new, (void **)&new))) {
				if((size -= new_size)) {
					add = PTRADD(new, new_size);
					add->size = size;

					if((unsigned)add > (unsigned)fit) {
						add->next = *fit;
						*fit = add;
						add = 0;
					}
				}
			} else {

				new = 0;
				data = 0;
			}
		}
		if(data && new) {

			memcpy(new, data, min(new_size, old_size));
		}
	} else if(!data && old_size == 0) {

		new = *fit;
	}
	if(data) {

		if(prev && PTRADD(prev, prev->size) == data) {

			prev->size += old_size;
		} else {

			prev = data;
			prev->next = *pp;
			prev->size = old_size;
			*pp = prev;
		}
		if(PTRADD(prev, prev->size) == (p = prev->next)) {

			prev->next = p->next;
			prev->size += p->size;
		}
	}

	if(add) {
		if(alloc) {
			data = add;
			old_size = add->size;
			new_size = 0;
			add = new;
			alloc = 0;
			goto addmem;
		}
		new = add;
	}
	pthread_mutex_unlock(&_Salloc_mutex);
	return new;
}

void _salloc_init(void *data, unsigned size) {
	if(data && size) {
		(void)_sreallocfunc(data, size, 0, 0);
	}
}
	
unsigned _heap_alloc(unsigned size, void **addr);

void *_srealloc(void *data, unsigned old_size, unsigned new_size) {
	return _sreallocfunc(data, old_size, new_size, _heap_alloc);
}

void _sfree(void *data, unsigned size) {
	(void)_sreallocfunc(data, size, 0, _heap_alloc);
}

void *_smalloc(unsigned size) {
	return _sreallocfunc(0, 0, size, _heap_alloc);
}

void *_scalloc(unsigned size) {
	void						*p;

	if((p = _sreallocfunc(0, 0, size, _heap_alloc))) {
		memset(p, 0x00, size);
	}
	return p;
}

static int _brk(void *brkpt) {
	if(brkpt > _curbrk) {
		unsigned			size = (char *)brkpt - (char *)_curbrk;

		if((brkpt = mmap(_curbrk, size, PROT_READ | PROT_WRITE, MAP_ANON|MAP_PRIVATE, -1, 0)) == MAP_FAILED) {
			return -1;
		}
		brkpt = (char *)brkpt + size;
	} else if(brkpt < _curbrk) {
		if(munmap(brkpt, (char *)_curbrk - (char *)brkpt) == -1) {
			return -1;
		}
	}
	_curbrk = brkpt;
	return (int)brkpt;
}

int brk(void *brkpt) {
	pthread_mutex_lock(&_Salloc_mutex);
	brkpt = (void *)_brk(brkpt);
	pthread_mutex_unlock(&_Salloc_mutex);
	return ((int)brkpt == -1) ? -1 : 0;
}

void *sbrk(int increment) {
	void				*oldbrk;

	pthread_mutex_lock(&_Salloc_mutex);
	if(_brk((char *)(oldbrk = _curbrk) + increment) == -1) {
		oldbrk = (void *)-1;
	}
	pthread_mutex_unlock(&_Salloc_mutex);
	return oldbrk;
}

unsigned _heap_alloc(unsigned len, void **addr) {
	size_t							size;

	len = max(len, _amblksiz);
	if(_mmap(0, len, PROT_READ | PROT_WRITE, MAP_ANON|MAP_PRIVATE, NOFD, 0, 0, addr, &size) == MAP_FAILED) {
		return 0;
	}
	_curbrk = (char *)*addr + size;
	return size;
}

size_t qnx_heap_alloc(size_t size, void **addr) {
	pthread_mutex_lock(&_Salloc_mutex);
	size = _heap_alloc(size, addr);
	pthread_mutex_unlock(&_Salloc_mutex);
	return size;
}

