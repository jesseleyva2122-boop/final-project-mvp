	.file	"baseline.c"
	.intel_syntax noprefix
	.text
	.p2align 4
	.globl	baseline_build
	.type	baseline_build, @function
baseline_build:
.LFB5:
	.cfi_startproc
	movabs	rax, 164703072086692425
	push	r15
	.cfi_def_cfa_offset 16
	.cfi_offset 15, -16
	push	r14
	.cfi_def_cfa_offset 24
	.cfi_offset 14, -24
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
	sub	rsp, 40
	.cfi_def_cfa_offset 96
	mov	QWORD PTR [rdi], 0
	mov	QWORD PTR 8[rsp], rdi
	mov	QWORD PTR 16[rsp], rdx
	mov	QWORD PTR [rsp], r8
	mov	QWORD PTR 8[rdi], 0
	cmp	rax, rcx
	jb	.L3
	mov	rbx, rcx
	test	rcx, rcx
	jne	.L34
.L4:
	add	rsp, 40
	.cfi_remember_state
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
.L34:
	.cfi_restore_state
	lea	rax, 0[0+rcx*8]
	mov	r12, rsi
	mov	rdi, rax
	mov	QWORD PTR 24[rsp], rax
	call	malloc@PLT
	mov	r14, rax
	test	rax, rax
	je	.L3
	mov	rbp, rax
	add	r12, 8
	mov	r13, rax
	xor	r15d, r15d
	jmp	.L13
	.p2align 4,,10
	.p2align 3
.L6:
	mov	edi, 112
	call	malloc@PLT
	mov	QWORD PTR 0[r13], rax
	test	rax, rax
	je	.L9
	movdqu	xmm0, XMMWORD PTR [r12]
	add	r15, 1
	add	r13, 8
	mov	rcx, QWORD PTR -8[r12]
	mov	QWORD PTR 104[rax], 0
	add	r12, 104
	movups	XMMWORD PTR 8[rax], xmm0
	movdqu	xmm0, XMMWORD PTR -88[r12]
	mov	QWORD PTR [rax], rcx
	movups	XMMWORD PTR 24[rax], xmm0
	movdqu	xmm0, XMMWORD PTR -72[r12]
	movups	XMMWORD PTR 40[rax], xmm0
	movdqu	xmm0, XMMWORD PTR -56[r12]
	movups	XMMWORD PTR 56[rax], xmm0
	movdqu	xmm0, XMMWORD PTR -40[r12]
	movups	XMMWORD PTR 72[rax], xmm0
	movdqu	xmm0, XMMWORD PTR -24[r12]
	movups	XMMWORD PTR 88[rax], xmm0
	cmp	rbx, r15
	je	.L35
.L13:
	cmp	QWORD PTR [rsp], r15
	jne	.L6
	mov	QWORD PTR 0[r13], 0
.L9:
	lea	rbx, [r14+r15*8]
	test	r15, r15
	je	.L12
.L11:
	mov	rdi, QWORD PTR 0[rbp]
	add	rbp, 8
	call	free@PLT
	cmp	rbx, rbp
	jne	.L11
.L12:
	mov	rdi, r14
	call	free@PLT
.L3:
	add	rsp, 40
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
.L35:
	.cfi_restore_state
	mov	rsi, QWORD PTR 16[rsp]
	mov	r13, QWORD PTR 24[rsp]
	mov	rax, QWORD PTR [rsi]
	add	r13, rsi
	mov	rdi, QWORD PTR [r14+rax*8]
	lea	rax, 8[rsi]
	mov	rdx, rdi
	cmp	r15, 1
	je	.L16
	.p2align 5
	.p2align 4
	.p2align 3
.L15:
	mov	rcx, rdx
	mov	rdx, QWORD PTR [rax]
	add	rax, 8
	mov	rdx, QWORD PTR [r14+rdx*8]
	mov	QWORD PTR 104[rcx], rdx
	cmp	rax, r13
	jne	.L15
.L16:
	mov	rax, QWORD PTR 8[rsp]
	mov	QWORD PTR [rax], rdi
	mov	rdi, r14
	mov	QWORD PTR 8[rax], r15
	call	free@PLT
	jmp	.L4
	.cfi_endproc
.LFE5:
	.size	baseline_build, .-baseline_build
	.p2align 4
	.globl	baseline_total
	.type	baseline_total, @function
baseline_total:
.LFB6:
	.cfi_startproc
	xor	edx, edx
	test	rdi, rdi
	je	.L36
	.p2align 5
	.p2align 4
	.p2align 3
.L38:
	mov	eax, DWORD PTR [rdi]
	mov	ecx, DWORD PTR 4[rdi]
	mov	rdi, QWORD PTR 104[rdi]
	imul	rax, rcx
	add	rdx, rax
	test	rdi, rdi
	jne	.L38
.L36:
	mov	rax, rdx
	ret
	.cfi_endproc
.LFE6:
	.size	baseline_total, .-baseline_total
	.p2align 4
	.globl	baseline_free
	.type	baseline_free, @function
baseline_free:
.LFB7:
	.cfi_startproc
	push	rbp
	.cfi_def_cfa_offset 16
	.cfi_offset 6, -16
	mov	rbp, rdi
	push	rbx
	.cfi_def_cfa_offset 24
	.cfi_offset 3, -24
	sub	rsp, 8
	.cfi_def_cfa_offset 32
	mov	rbx, QWORD PTR [rdi]
	test	rbx, rbx
	je	.L42
	.p2align 4
	.p2align 3
.L43:
	mov	rdi, rbx
	mov	rbx, QWORD PTR 104[rbx]
	call	free@PLT
	test	rbx, rbx
	jne	.L43
.L42:
	mov	QWORD PTR 0[rbp], 0
	mov	QWORD PTR 8[rbp], 0
	add	rsp, 8
	.cfi_def_cfa_offset 24
	pop	rbx
	.cfi_def_cfa_offset 16
	pop	rbp
	.cfi_def_cfa_offset 8
	ret
	.cfi_endproc
.LFE7:
	.size	baseline_free, .-baseline_free
	.ident	"GCC: (Debian 14.2.0-19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
