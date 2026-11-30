;
;	Uninlined pulx followed by std ,x equivalent
;
	.export dopulxstd
	.code

dopulxstd:
	tsx
	ldx ,x
	stx @tmp
	tsx
	ldx 2,x
	ins
	ins
	ins
	ins
	stab 1,x
	staa ,x
	jmp jmptmp
