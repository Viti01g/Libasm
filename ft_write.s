.global _ft_write
.align 2

_ft_write:
	mov x16, #4
	svc #0x80
	b.cs .error
	ret
.error:
	mov x0, #-1
	ret
