#ifndef KDEBUG_H
#define KDEBUG_H

struct kdebug_private {
	unsigned flags;
	void *actives;
	void *aspaces;
	void **irqstack;
	void *process_vector;
	unsigned short vector_ver;
	unsigned short th_tid_off;
	unsigned short th_reg_off;
	unsigned short th_process_off;
	unsigned short pr_pid_off;
	unsigned short pr_debug_name_off;
	unsigned short irq_reg_off;
	unsigned short pr_threads_off;
	unsigned short pr_kdebug_off;
	unsigned short th_pri_off;
	unsigned short pr_memory_off;
};

struct kdebug_info {
	unsigned char proc_version;
	unsigned char debug_version;
	unsigned short flags;
	void *process_list;
	void *resident_list;
	void *debug_path;
	void *request;
	const struct kdebug_private *kdbg_private;
};

struct process_entry {
	unsigned link;
	int pid;
};

struct thread_entry {
	unsigned link[2];
	unsigned char type;
	unsigned char priority;
	unsigned char spare[34];
	struct process_entry *process;
	int tid;
	unsigned args[5];
	struct thread_entry *client;
};

#endif
