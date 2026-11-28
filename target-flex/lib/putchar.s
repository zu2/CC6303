		.export _putchar
		.code

_putchar:
		tsx
		ldaa 3,x
		cmpa #10
		beq newline
		jsr $AD18
		bra done
newline:	jsr $AD24
done:		tsx
		ldab 3,x
		clra
		jmp ret2
