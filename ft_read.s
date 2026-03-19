.global _ft_read
.align 2

_ft_read:
	mov x16, #3
	svc #0x80
	b.cs .error
	ret
.error:
	mov x0, #-1
	ret
