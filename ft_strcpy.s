.global _ft_strcpy
.align 2

_ft_strcpy:
	mov x2, x0
.loop:
	ldrb w3, [x1], #1
	strb w3, [x0], #1
	cbnz w3, .loop
	mov x0, x2
	ret
