	.file	"optimized.c"
	.intel_syntax noprefix
	.text
	.p2align 4
	.globl	optimized_build
	.type	optimized_build, @function
optimized_build:
.LFB5:
	.cfi_startproc
	pxor	xmm0, xmm0
	mov	QWORD PTR 16[rdi], 0
	movabs	rax, 192153584101141162
	movups	XMMWORD PTR [rdi], xmm0
	cmp	rax, rcx
	jb	.L24
	push	r15
	.cfi_def_cfa_offset 16
	.cfi_offset 15, -16
	push	r14
	.cfi_def_cfa_offset 24
	.cfi_offset 14, -24
	mov	r14, rcx
	push	r13
	.cfi_def_cfa_offset 32
	.cfi_offset 13, -32
	push	r12
	.cfi_def_cfa_offset 40
	.cfi_offset 12, -40
	push	rbp
	.cfi_def_cfa_offset 48
	.cfi_offset 6, -48
	push	rbx
	.cfi_def_cfa_offset 56
	.cfi_offset 3, -56
	sub	rsp, 24
	.cfi_def_cfa_offset 80
	test	rcx, rcx
	je	.L4
	test	r8, r8
	jne	.L28
.L3:
	add	rsp, 24
	.cfi_remember_state
	.cfi_def_cfa_offset 56
	xor	eax, eax
	pop	rbx
	.cfi_def_cfa_offset 48
	pop	rbp
	.cfi_def_cfa_offset 40
	pop	r12
	.cfi_def_cfa_offset 32
	pop	r13
	.cfi_def_cfa_offset 24
	pop	r14
	.cfi_def_cfa_offset 16
	pop	r15
	.cfi_def_cfa_offset 8
	ret
	.p2align 4,,10
	.p2align 3
.L6:
	.cfi_restore_state
	lea	rdi, [r14+r14*2]
	sal	rdi, 5
	call	malloc@PLT
	mov	QWORD PTR 8[rbx], rax
	test	rax, rax
	je	.L8
	xor	edx, edx
	jmp	.L10
	.p2align 4,,10
	.p2align 3
.L29:
	mov	rbp, QWORD PTR [rbx]
	mov	rax, QWORD PTR 8[rbx]
.L10:
	mov	rcx, QWORD PTR 0[r13+rdx]
	lea	rsi, [rcx+rcx*2]
	lea	rcx, [rcx+rsi*4]
	lea	rsi, [r12+rcx*8]
	mov	rcx, QWORD PTR [rsi]
	mov	QWORD PTR 0[rbp+rdx], rcx
	lea	rcx, [rdx+rdx*2]
	movdqu	xmm0, XMMWORD PTR 8[rsi]
	add	rdx, 8
	lea	rax, [rax+rcx*4]
	movups	XMMWORD PTR [rax], xmm0
	movdqu	xmm0, XMMWORD PTR 24[rsi]
	movups	XMMWORD PTR 16[rax], xmm0
	movdqu	xmm0, XMMWORD PTR 40[rsi]
	movups	XMMWORD PTR 32[rax], xmm0
	movdqu	xmm0, XMMWORD PTR 56[rsi]
	movups	XMMWORD PTR 48[rax], xmm0
	movdqu	xmm0, XMMWORD PTR 72[rsi]
	movups	XMMWORD PTR 64[rax], xmm0
	movdqu	xmm0, XMMWORD PTR 88[rsi]
	movups	XMMWORD PTR 80[rax], xmm0
	cmp	r15, rdx
	jne	.L29
	mov	QWORD PTR 16[rbx], r14
.L4:
	add	rsp, 24
	.cfi_def_cfa_offset 56
	mov	eax, 1
	pop	rbx
	.cfi_def_cfa_offset 48
	pop	rbp
	.cfi_def_cfa_offset 40
	pop	r12
	.cfi_def_cfa_offset 32
	pop	r13
	.cfi_def_cfa_offset 24
	pop	r14
	.cfi_def_cfa_offset 16
	pop	r15
	.cfi_def_cfa_offset 8
	ret
	.p2align 4,,10
	.p2align 3
.L24:
	.cfi_restore 3
	.cfi_restore 6
	.cfi_restore 12
	.cfi_restore 13
	.cfi_restore 14
	.cfi_restore 15
	xor	eax, eax
	ret
	.p2align 4,,10
	.p2align 3
.L28:
	.cfi_def_cfa_offset 80
	.cfi_offset 3, -56
	.cfi_offset 6, -48
	.cfi_offset 12, -40
	.cfi_offset 13, -32
	.cfi_offset 14, -24
	.cfi_offset 15, -16
	mov	rbx, rdi
	mov	QWORD PTR 8[rsp], r8
	mov	r12, rsi
	mov	r13, rdx
	lea	r15, 0[0+rcx*8]
	mov	rdi, r15
	call	malloc@PLT
	mov	QWORD PTR [rbx], rax
	mov	rbp, rax
	test	rax, rax
	je	.L3
	mov	r8, QWORD PTR 8[rsp]
	cmp	r8, 1
	jne	.L6
.L8:
	mov	rdi, rbp
	call	free@PLT
	mov	QWORD PTR [rbx], 0
	jmp	.L3
	.cfi_endproc
.LFE5:
	.size	optimized_build, .-optimized_build
	.p2align 4
	.globl	optimized_total
	.type	optimized_total, @function
optimized_total:
.LFB6:
	.cfi_startproc
	test	rsi, rsi
	je	.L33
	lea	rsi, [rdi+rsi*8]
	xor	edx, edx
	.p2align 5
	.p2align 4
	.p2align 3
.L32:
	mov	eax, DWORD PTR [rdi]
	mov	ecx, DWORD PTR 4[rdi]
	add	rdi, 8
	imul	rax, rcx
	add	rdx, rax
	cmp	rsi, rdi
	jne	.L32
	mov	rax, rdx
	ret
	.p2align 4,,10
	.p2align 3
.L33:
	xor	edx, edx
	mov	rax, rdx
	ret
	.cfi_endproc
.LFE6:
	.size	optimized_total, .-optimized_total
	.p2align 4
	.globl	optimized_free
	.type	optimized_free, @function
optimized_free:
.LFB7:
	.cfi_startproc
	push	rbx
	.cfi_def_cfa_offset 16
	.cfi_offset 3, -16
	mov	rbx, rdi
	mov	rdi, QWORD PTR [rdi]
	call	free@PLT
	mov	rdi, QWORD PTR 8[rbx]
	call	free@PLT
	pxor	xmm0, xmm0
	mov	QWORD PTR 16[rbx], 0
	movups	XMMWORD PTR [rbx], xmm0
	pop	rbx
	.cfi_def_cfa_offset 8
	ret
	.cfi_endproc
.LFE7:
	.size	optimized_free, .-optimized_free
	.ident	"GCC: (Debian 14.2.0-19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
