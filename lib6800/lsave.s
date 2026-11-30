;
;	Save and restore the 32bit working register to a workspace
;

	.export saveeax
	.export resteax

	.code

saveeax:
	stab @regsave+1
	staa @regsave
	ldab @sreg+1
	ldaa @sreg
	stab @regsaveh+1
	staa @regsaveh
	ldab @regsave+1
	ldaa @regsave
	rts
resteax:
	ldab @regsaveh+1
	ldaa @regsaveh
	stab @sreg+1
	staa @sreg
	ldab @regsave+1
	ldaa @regsave
	rts

	.zp

regsave:
	.word 0
regsaveh:
	.word 0
