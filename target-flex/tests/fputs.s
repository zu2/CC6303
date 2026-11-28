; From target-flex/tests:
; cc68 -m6800 -o test-fputs fputs.s ../lib/fputs.s
; emu6800 6800 test-fputs /dev/null

	.export _main
	.export fcb_to_errno
	.code
_main:
	tsx
	stx expected
	ldab #<empty
	ldaa #>empty
	pshb
	psha
	ldab #<console
	ldaa #>console
	pshb
	psha
	jsr _fputs
	tsx
	cpx expected
	bne fail
	tsta
	bne fail
	cmpb #1
	bne fail
	clrb
	rts
fail:
	ldx expected
	txs
	ldab #1
	rts

; The empty string takes the console path without calling FLEX.
fcb_to_errno:
	rts

	.data
empty:	.byte 0
console: .byte 1
	.bss
expected: .word 0
