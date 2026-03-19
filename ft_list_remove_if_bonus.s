.global _ft_list_remove_if
.align 2

_ft_list_remove_if:
	stp x29, x30, [sp, #-64]!
	mov x29, sp
	stp x19, x20, [sp, #16]
	stp x21, x22, [sp, #32]
	stp x23, x24, [sp, #48]

	mov x19, x0
	mov x20, x1
	mov x21, x2
	mov x22, x3

	cbz x19, .return

.loop_start:
	ldr x23, [x19]
	cbz x23, .return

	ldr x0, [x23]
	mov x1, x20
	blr x21
	
	cbnz w0, .next

	ldr x24, [x23, #8]
	str x24, [x19]

	ldr x0, [x23]
	blr x22

	mov x0, x23
	bl _free

	b .loop_start
	
.next:
	add x19, x23, #8
	b .loop_start

.return:
	ldp x23, x24, [sp, #48]
	ldp x21, x22, [sp, #32]
	ldp x19, x20, [sp, #16]
	ldp x29, x30, [sp], #64
	ret
