;
;	Negate the working register
;
	.export negeax

	.setcpu 6303
	.code

negeax:
	subd #1
	xgdx		; keep the low word in X
	ldd @sreg
	sbcb #0
	sbca #0
	coma
	comb
	std @sreg
	xgdx		; restore the low word to D
	coma
	comb
	rts
