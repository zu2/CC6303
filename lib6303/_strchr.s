		.export _strchr
		.setcpu 6303
		.code

_strchr:
		tsx
		ldab 3,x
		ldx 4,x
		; Must do the compare before the end check, see the C
		; standard.
_strchrl:
		cmpb ,x
		beq strmatch
		tst ,x
		beq retnull
		inx
		bra _strchrl
strmatch:
		xgdx
		rts
retnull:
		clra
		clrb
		rts
