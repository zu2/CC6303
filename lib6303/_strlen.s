	.setcpu 6303
	.code
	.export _strlen

_strlen:
	tsx
	ldx 2,x
	stx @tmp
loop:
	tst ,x
	beq done
	inx
	bra loop
done:
	xgdx
	subd @tmp
	rts
