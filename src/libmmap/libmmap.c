typedef unsigned short _Uint16t;
typedef unsigned int _Uint32t;
typedef int _Int32t;
typedef unsigned long long _Uint64t;
typedef long long off64_t;
typedef long off_t;
typedef unsigned int size_t;
typedef unsigned int uintptr_t;

#define _MEM_MAP 0x40
#define _MEM_CTRL 0x41
#define _MEM_CTRL_UNMAP 0
#define MEMMGR_COID 0x40000000
#define MAP_FAILED ((void *)-1)
#define _NTO_TRACE_INSERTCUSEREVENT 0x4000001f
#define TRACE_MMAP 37
#define TRACE_MUNMAP 38

int getpid(void);
int MsgSendnc(int coid, const void *smsg, int sbytes, void *rmsg, int rbytes);
int TraceEvent(int code, ...);

struct _mem_map {
	_Uint16t type;
	_Uint16t zero;
	_Uint32t reserved1;
	_Uint64t addr;
	_Uint64t len;
	_Uint32t prot;
	_Uint32t flags;
	_Int32t fd;
	_Uint32t preload;
	_Uint64t align;
	off64_t offset;
};

struct _mem_map_reply {
	_Uint64t real_size;
	_Uint64t real_addr;
	_Uint64t addr;
};

typedef union {
	struct _mem_map i;
	struct _mem_map_reply o;
} mem_map_t;

struct _mem_ctrl {
	_Uint16t type;
	_Uint16t subtype;
	_Uint32t flags;
	_Uint64t addr;
	_Uint64t len;
};

typedef union {
	struct _mem_ctrl i;
} mem_ctrl_t;

void *
sp_mmap(void *addr, size_t len, int prot, int flags, int fd, off64_t off,
		unsigned align, void **base, size_t *size) {
	mem_map_t msg;
	unsigned trace[8];

	msg.i.type = _MEM_MAP;
	msg.i.zero = 0;
	msg.i.addr = (uintptr_t)addr;
	msg.i.len = len;
	msg.i.prot = prot;
	msg.i.flags = flags;
	msg.i.fd = fd;
	msg.i.offset = off;
	msg.i.align = align;
	msg.i.reserved1 = 0;
	if(MsgSendnc(MEMMGR_COID, &msg.i, sizeof msg.i, &msg.o, sizeof msg.o) == -1) {
		return MAP_FAILED;
	}
	trace[0] = getpid();
	trace[1] = (uintptr_t)msg.o.addr;
	trace[2] = len;
	trace[3] = flags;
	trace[4] = prot;
	trace[5] = fd;
	trace[6] = align;
	trace[7] = (unsigned)off;
	TraceEvent(_NTO_TRACE_INSERTCUSEREVENT, TRACE_MMAP, trace, 8);
	if(base) {
		*base = (void *)(uintptr_t)msg.o.real_addr;
	}
	if(size) {
		*size = msg.o.real_size;
	}
	return (void *)(uintptr_t)msg.o.addr;
}

void *
mmap64(void *addr, size_t len, int prot, int flags, int fd, off64_t off) {
	return sp_mmap(addr, len, prot, flags, fd, off, 0, 0, 0);
}

typedef _Uint32t uoff_t;

void *
mmap(void *addr, size_t len, int prot, int flags, int fd, off_t off) {
	return mmap64(addr, len, prot, flags, fd, (uoff_t)off);
}

int
munmap(void *addr, size_t len) {
	mem_ctrl_t msg;
	unsigned trace[3];

	msg.i.type = _MEM_CTRL;
	msg.i.subtype = _MEM_CTRL_UNMAP;
	msg.i.addr = (uintptr_t)addr;
	msg.i.len = len;
	msg.i.flags = 0;
	trace[0] = getpid();
	trace[1] = (uintptr_t)addr;
	trace[2] = len;
	TraceEvent(_NTO_TRACE_INSERTCUSEREVENT, TRACE_MUNMAP, trace, 3);
	return MsgSendnc(MEMMGR_COID, &msg.i, sizeof msg.i, 0, 0);
}
