	.export __setjmp
	.code

__setjmp:
	tsx
	ldab	1,x
	ldaa	,x
	ldx	2,x
	sts	,x
	stab	3,x
	staa	2,x
	ldab	@fp+1
	ldaa	@fp
	stab	5,x
	staa	4,x
	ldab	@reg+1
	ldaa	@reg
	stab	7,x
	staa	6,x
	ldab	@reg+3
	ldaa	@reg+2
	stab	9,x
	staa	8,x
	ldab	@reg+5
	ldaa	@reg+4
	stab	11,x
	staa	10,x
	clra
	clrb
	jmp	ret2
