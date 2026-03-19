.global _ft_list_sort
.align 2

_ft_list_sort:
	stp x29, x30, [sp, #-64]!
	mov x29, sp
	stp x19, x20, [sp, #16]
	stp x21, x22, [sp, #32]
	stp x23, x24, [sp, #48]

	cbz x0, return_sort
	ldr x19, [x0]
	cbz x19, return_sort

	mov x20, x1
	mov x23, x0

outer_loop:
	mov x24, #0
	ldr x21, [x23]

inner_loop:
	cbz x21, check_swap
	ldr x22, [x21, #8]
	cbz x22, check_swap

	ldr x0, [x21]
	ldr x1, [x22]
	blr x20

	cmp w0, #0
	b.le no_swap

	ldr x5, [x21]
	ldr x6, [x22]
	str x6, [x21]
	str x5, [x22]
	mov x24, #1

no_swap:
	ldr x21, [x21, #8]
	b inner_loop

check_swap:
	cbnz x24, outer_loop

return_sort:
	ldp x23, x24, [sp, #48]
	ldp x21, x22, [sp, #32]
	ldp x19, x20, [sp, #16]
	ldp x29, x30, [sp], #64
	ret
