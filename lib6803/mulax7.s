;
;	Multiply D by 7
;
	.export mulax7

	.setcpu 6803
	.code

mulax7:
	std @tmp1
	lsld
	lsld
	lsld
	subd @tmp1
	rts
