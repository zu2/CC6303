;
;	Right shift unsigned  TOS >> D
;

	.export tosshrax

	.setcpu 6803
	.code

tosshrax:
	tstb
	beq noshift
	cmpb #15
	bgt ret0
	tsx
	cmpb #8
	beq shr8
	blo word
	subb #8
	stab @tmp
	ldab 2,x
	clra
	bra check
word:
	stab @tmp
	ldd 2,x
check:
	tst @tmp
	beq done
loop:
	lsrd
	dec @tmp
	bne loop
done:
	jmp pop2
ret0:
	ldd @zero
	jmp pop2
noshift:
	jmp pop2get
shr8:
	ldab 2,x
	clra
	jmp pop2
