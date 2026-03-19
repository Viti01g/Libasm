.global _ft_atoi_base
.align 2

_ft_atoi_base:
	stp x29, x30, [sp, #-80]!
	mov x29, sp
	stp x19, x20, [sp, #16]
	stp x21, x22, [sp, #32]
	stp x23, x24, [sp, #48]
	str x25, [sp, #64]

	mov x19, x0				// str
	mov x20, x1				// base
	mov x21, #0				// result
	mov x22, #1				// sign = 1

	cbz x20, invalid
	mov x0, x20
	bl validate_base
	cbz x0, invalid
	mov x23, x0				// base_len

skip_spaces:
	ldrb w2, [x19]
	cmp w2, #32				// ' '
	b.eq next_space
	cmp w2, #9				// '\t'
	b.lt check_sign
	cmp w2, #13
	b.gt check_sign
next_space:
	add x19, x19, #1
	b skip_spaces

check_sign:
	ldrb w2, [x19]
	cmp w2, #45				// '-'
	b.ne check_plus
	neg x22, x22
	add x19, x19, #1
	b convert
check_plus:
	cmp w2, #43				// '+'
	b.ne convert
	add x19, x19, #1

convert:
	ldrb w2, [x19]
	cbz w2, end_convert
	mov x0, x20
	mov w1, w2
	bl find_in_base
	cmp x0, #-1
	b.eq end_convert
	mul x21, x21, x23
	add x21, x21, x0
	add x19, x19, #1
	b convert

end_convert:
	mul x0, x21, x22
	b return_atoi

invalid:
	mov x0, #0

return_atoi:
	ldr x25, [sp, #64]
	ldp x23, x24, [sp, #48]
	ldp x21, x22, [sp, #32]
	ldp x19, x20, [sp, #16]
	ldp x29, x30, [sp], #80
	ret

validate_base:
	mov x2, #0				// len

val_loop:
	ldrb w1, [x0, x2]
	cbz w1, val_check_len

	cmp w1, #43				// '+'
	b.eq val_invalid
	cmp w1, #45				// '-'
	b.eq val_invalid
	cmp w1, #32				// ' '
	b.eq val_invalid
	cmp w1, #9
	b.lt val_check_dup
	cmp w1, #13
	b.le val_invalid

val_check_dup:
	mov x3, #0
val_dup_loop:
	cmp x3, x2
	b.ge val_next
	ldrb w4, [x0, x3]
	cmp w4, w1
	b.eq val_invalid
	add x3, x3, #1
	b val_dup_loop

val_next:
	add x2, x2, #1
	b val_loop

val_check_len:
	cmp x2, #2
	b.lt val_invalid
	mov x0, x2
	ret

val_invalid:
	mov x0, #0
	ret

find_in_base:
	mov x2, #0
find_loop:
	ldrb w3, [x0, x2]
	cbz w3, find_not_found
	cmp w3, w1
	b.eq find_found
	add x2, x2, #1
	b find_loop
find_found:
	mov x0, x2
	ret
find_not_found:
	mov x0, #-1
	ret
