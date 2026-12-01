	.export dswapxstore
	.code

; AB = address, X = value. Return AB = value, X = address.
dswapxstore:
	stx @tmp2
	stab @tmp+1
	staa @tmp
	ldx @tmp
	clra
	ldab @tmp2+1
	ldaa @tmp2
	stab 1,x
	staa ,x
	rts
