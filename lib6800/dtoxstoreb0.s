	.export dtoxstoreb0
	.code

; AB = address. Clear one byte and return AB = 0, X = address.
dtoxstoreb0:
	stab @tmp+1
	staa @tmp
	ldx @tmp
	clra
	clrb
	stab ,x
	rts
