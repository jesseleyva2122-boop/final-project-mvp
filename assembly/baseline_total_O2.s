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
