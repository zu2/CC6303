	.setcpu 6803
	.code
	.export _strlen
_strlen:
	tsx
	ldx 2,x
loop:
	tst ,x
	beq done
	inx
	bra loop
done:
	stx @tmp
	tsx
	ldd @tmp
	subd 2,x
	rts
