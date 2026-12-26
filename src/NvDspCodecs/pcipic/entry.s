	.section .entry, "ax"
	.global entry_sched
entry_sched:
	b .S1 pcipic_sched
	nop 5
	.p2align 5
	.global entry_queue
entry_queue:
	b .S1 pcipic_queue
	nop 5
