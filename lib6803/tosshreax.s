;
; Unsigned 32-bit shift right. The count is in B and the value is on TOS.
;
	.setcpu 6803
	.export tosshreax
	.code

tosshreax:
	cmpb #32
	bcc ret0
	tsx
	tstb
	beq load
loop:
	lsr 2,x
	ror 3,x
	ror 4,x
	ror 5,x
	decb
	bne loop
load:
	ldd 2,x
	std @sreg
	ldd 4,x
	jmp pop4
ret0:
	clra
	clrb
	std @sreg
	jmp pop4
