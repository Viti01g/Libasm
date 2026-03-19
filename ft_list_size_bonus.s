.global _ft_list_size
.align 2

_ft_list_size:
	mov x1, #0
.loop:
	cbz x0, .end
	add x1, x1, #1
	ldr x0, [x0, #8]
	b .loop
.end:
	mov x0, x1
	ret
