optimized_total:
.LFB6:
	.cfi_startproc
	mov	r9, rdi
	mov	rcx, rsi
	test	rsi, rsi
	je	.L39
	lea	rax, -1[rsi]
	cmp	rax, 2
	jbe	.L40
	mov	rdx, rsi
	mov	rax, rdi
	pxor	xmm3, xmm3
	shr	rdx, 2
	sal	rdx, 5
	add	rdx, rdi
	.p2align 4
	.p2align 3
.L36:
	movdqu	xmm0, XMMWORD PTR [rax]
	movdqu	xmm2, XMMWORD PTR 16[rax]
	add	rax, 32
	movdqa	xmm1, xmm0
	shufps	xmm0, xmm2, 221
	movdqa	xmm4, xmm0
	shufps	xmm1, xmm2, 136
	movdqa	xmm2, xmm1
	punpckldq	xmm4, xmm0
	punpckhdq	xmm0, xmm0
	punpckldq	xmm2, xmm1
	punpckhdq	xmm1, xmm1
	pmuludq	xmm2, xmm4
	pmuludq	xmm1, xmm0
	paddq	xmm2, xmm1
	paddq	xmm3, xmm2
	cmp	rax, rdx
	jne	.L36
	movdqa	xmm0, xmm3
	psrldq	xmm0, 8
	paddq	xmm3, xmm0
	movq	rax, xmm3
	test	cl, 3
	je	.L33
	mov	rdx, rcx
	and	rdx, -4
.L35:
	lea	rdi, 0[0+rdx*8]
	lea	r8, [r9+rdi]
	mov	esi, DWORD PTR [r8]
	mov	r8d, DWORD PTR 4[r8]
	imul	rsi, r8
	add	rax, rsi
	lea	rsi, 1[rdx]
	cmp	rsi, rcx
	jnb	.L33
	lea	r8, 8[r9+rdi]
	add	rdx, 2
	mov	esi, DWORD PTR [r8]
	mov	r8d, DWORD PTR 4[r8]
	imul	rsi, r8
	add	rax, rsi
	cmp	rdx, rcx
	jnb	.L33
	lea	rcx, 16[r9+rdi]
	mov	edx, DWORD PTR 4[rcx]
	mov	ecx, DWORD PTR [rcx]
	imul	rdx, rcx
	add	rax, rdx
	ret
	.p2align 4,,10
	.p2align 3
.L39:
	xor	eax, eax
.L33:
	ret
.L40:
	xor	edx, edx
	xor	eax, eax
	jmp	.L35
	.cfi_endproc
.LFE6:
	.size	optimized_total, .-optimized_total
