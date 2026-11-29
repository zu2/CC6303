;
;	Complement the 32bit working register
;
	.setcpu 6303
	.export compleax

	.code

compleax:
	xgdx		; keep the low word in X
	ldd @sreg
	coma
	comb
	std @sreg
	xgdx		; restore the low word to D
	coma
	comb
	rts
