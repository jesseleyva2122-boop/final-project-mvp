optimized_total:
.LFB6:
	.cfi_startproc
	test	rsi, rsi
	je	.L36
	lea	rsi, [rdi+rsi*8]
	xor	edx, edx
	.p2align 5
	.p2align 4
	.p2align 3
.L35:
	mov	eax, DWORD PTR [rdi]
	mov	ecx, DWORD PTR 4[rdi]
	add	rdi, 8
	imul	rax, rcx
	add	rdx, rax
	cmp	rsi, rdi
	jne	.L35
	mov	rax, rdx
	ret
	.p2align 4,,10
	.p2align 3
.L36:
	xor	edx, edx
	mov	rax, rdx
	ret
	.cfi_endproc
.LFE6:
	.size	optimized_total, .-optimized_total
