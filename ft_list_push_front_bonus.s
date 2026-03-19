.global _ft_list_push_front
.align 2

_ft_list_push_front:
	stp x29, x30, [sp, #-32]!
	mov x29, sp
	stp x19, x20, [sp, #16]

	mov x19, x0
	mov x20, x1

	mov x0, #16
	bl _malloc
	cbz x0, .end

	str x20, [x0]

	ldr x1, [x19]
	str x1, [x0, #8]

	str x0, [x19]

.end:
	ldp x19, x20, [sp, #16]
	ldp x29, x30, [sp], #32
	ret
