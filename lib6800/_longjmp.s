
	.export	_longjmp

	.code

_longjmp:
	tsx
	ldx	4,x
	ldab	5,x
	ldaa	4,x
	stab	@fp+1
	staa	@fp
	ldab	7,x
	ldaa	6,x
	stab	@reg+1
	staa	@reg
	ldab	9,x
	ldaa	8,x
	stab	@reg+3
	staa	@reg+2
	ldab	11,x
	ldaa	10,x
	stab	@reg+5
	staa	@reg+4
	tsx
	ldab	3,x
	ldaa	2,x
	bne	retok
	tstb
	bne	retok
	incb
retok:
	ldx	4,x
	lds	,x
	ldx	2,x
	ins
	ins
	ins
	ins
	jmp	,x
