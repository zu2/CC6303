	.export _abs
	.setcpu 6800
	.code

_abs:
	tsx
	ldx	,x		; keep the return address in X
	ins
	ins
	pula			; consume the argument, high byte first
	pulb
	tsta
	bpl	done
	nega
	negb
	sbca	#0
done:
	jmp	,x
