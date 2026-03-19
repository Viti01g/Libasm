.global _ft_strdup
.align 2

_ft_strdup:
	stp x29, x30, [sp, #-32]!
	stp x19, x20, [sp, #16]
	mov x19, x0
	bl _ft_strlen
	add x0, x0, #1
	bl _malloc
	cbz x0, .end
	mov x20, x0
	mov x1, x19
	bl _ft_strcpy
	mov x0, x20
.end:
	ldp x19, x20, [sp, #16]
	ldp x29, x30, [sp], #32
	ret
