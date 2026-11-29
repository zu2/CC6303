	.setcpu 6803
		.export laddeqstatic8
		.export laddeqstatic16
		.code

laddeqstatic8:
		clra

; (0-3,x) += D
; @sreg:D = (0-3,x)
laddeqstatic16:
		addd 2,x
		std 2,x
		pshb
		psha
		ldd ,x
		adcb #0
		adca #0
		std ,x
		std @sreg
		pula
		pulb
		rts
