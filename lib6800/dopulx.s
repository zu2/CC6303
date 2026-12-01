;
;	Uninlined pulx equivalent
;
	.export dopulx
	.export dopulxret
	.code

dopulx:
	tsx
	ldx ,x
	stx @tmp
	tsx
	ldx 2,x
dopulxret:
	ins
	ins
	ins
	ins
	jmp jmptmp
