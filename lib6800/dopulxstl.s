	.export dopulxstl
	.code

; Pop the destination pointer and store @sreg:AB, keeping the value.
dopulxstl:
	tsx
	ldx ,x
	stx @tmp
	tsx
	ldx 2,x
	psha
	stab 3,x
	staa 2,x
	ldaa @sreg
	staa ,x
	ldaa @sreg+1
	staa 1,x
	pula
	jmp dopulxret
