;
;	6803 lacks xgdx...
;
	.setcpu 6803
	.code
	.export swapstk

swapstk:
	tsx
	ldx 2,x
	stx @tmp
	tsx
	std 2,x
	ldd @tmp
	rts
