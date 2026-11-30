;
;	Multiply D by 6
;
	.export mulax6

	.code

mulax6:
	stab @tmp1+1
	staa @tmp1
	lslb
	rola
	addb @tmp1+1
	adca @tmp1
	lslb
	rola
	rts
