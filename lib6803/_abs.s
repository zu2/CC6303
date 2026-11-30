
		.export _abs

		.setcpu 6803
		.code

_abs:
		tsx
		ldd 2,x
		bpl absdone
		nega
		negb
		sbca #0
absdone:
		rts
