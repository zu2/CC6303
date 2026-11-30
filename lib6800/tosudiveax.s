;
;	Unsigned 32bit divide TOS by sreg:d
;

		.export tosudiveax
		.code

tosudiveax:
		; Arrange stack for the divide helper. TOS is already right
		; so push the other 4 bytes we need. The divide helper knows
		; about the fact there is junk (return address) between the
		; two
		pshb
		psha
		ldab @sreg+1
		ldaa @sreg
		pshb
		psha
		tsx
		jsr div32x32
		; Extract the result
		ldab 7,x
		ldaa 6,x
	        stab @sreg+1
		staa @sreg
		ldab 9,x
		ldaa 8,x
		; Fix up the stack
		ins
		ins
		ins
		ins
		jmp pop4
