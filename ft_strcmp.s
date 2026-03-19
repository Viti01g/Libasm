.global _ft_strcmp
.align 2

_ft_strcmp:
.loop:
	ldrb w2, [x0], #1
	ldrb w3, [x1], #1
	cmp w2, w3
	b.ne .diff
	cbz w2, .end
	b .loop
.diff:
	sub w0, w2, w3
	ret
.end:
	mov w0, #0
	ret
