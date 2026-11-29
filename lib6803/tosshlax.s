;
;	Shift TOS left by D
;
	.export tosshlax		; unsigned
	.export tosaslax		; signed
	.export pop2get

	.setcpu 6803
	.code

tosaslax:
tosshlax:
	tstb
	beq pop2get
	cmpb #15
	bgt shiftout
	tsx
	cmpb #8
	blo word
	subb #8
	stab @tmp
	ldaa 3,x
	clrb
	bra check
word:
	stab @tmp
	ldd 2,x
check:
	tst @tmp
	beq shiftdone
shloop:
	asld
	dec @tmp
	bne shloop
shiftdone:
	jmp pop2
shiftout:
	ldd @zero
	jmp pop2

;
;	Like pop2 but used when the result ends up in situ
;
pop2get:
	pulx
	pula
	pulb
	jmp ,x
