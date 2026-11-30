
	.export __cpu_to_le32
	.export __le32_to_cpu
	.export __be32_to_cpu
	.export __cpu_to_be32

	.code

__cpu_to_le32:
__le32_to_cpu:
	; Argument at 2-5,x, result in sreg:D
	tsx
	ldab 4,x
	ldaa 5,x
	stab @sreg+1
	staa @sreg
	ldab 2,x
	ldaa 3,x
	jmp ret4

__cpu_to_be32:
__be32_to_cpu:
	tsx
	ldab 3,x
	ldaa 2,x
	stab @sreg+1
	staa @sreg
	ldab 5,x
	ldaa 4,x
	jmp ret4
