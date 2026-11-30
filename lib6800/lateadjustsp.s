	.export lateadjustsp

	.code
;
;	Entered with X pointing to the 16bit modifier
;
lateadjustsp:
	sts @tmp
	ldab @tmp+1
	ldaa @tmp
	addb 1,x
	adca ,x
	stab @tmp+1
	staa @tmp
	tsx
	ldx ,x		; save the return address before changing SP
	lds @tmp
	ins
	ins
	jmp ,x
