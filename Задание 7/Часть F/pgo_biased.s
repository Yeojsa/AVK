	.file	"pgo.c"
	.text
	.section	.rodata.str1.1,"aMS",@progbits,1
.LC0:
	.string	"biased"
.LC1:
	.string	"random"
.LC2:
	.string	"train"
.LC4:
	.string	"%s,filter_sum,%.4f\n"
.LC5:
	.string	"%s,dispatch,%.4f\n"
	.section	.text.unlikely,"ax",@progbits
.LCOLDB6:
	.section	.text.startup,"ax",@progbits
.LHOTB6:
	.p2align 4
	.globl	main
	.type	main, @function
main:
.LFB36:
	.cfi_startproc
	endbr64
	pushq	%r15
	.cfi_def_cfa_offset 16
	.cfi_offset 15, -16
	pushq	%r14
	.cfi_def_cfa_offset 24
	.cfi_offset 14, -24
	pushq	%r13
	.cfi_def_cfa_offset 32
	.cfi_offset 13, -32
	pushq	%r12
	.cfi_def_cfa_offset 40
	.cfi_offset 12, -40
	pushq	%rbp
	.cfi_def_cfa_offset 48
	.cfi_offset 6, -48
	pushq	%rbx
	.cfi_def_cfa_offset 56
	.cfi_offset 3, -56
	subq	$152, %rsp
	.cfi_def_cfa_offset 208
	movq	%fs:40, %rax
	movq	%rax, 136(%rsp)
	xorl	%eax, %eax
	cmpl	$1, %edi
	jle	.L2
	movl	%edi, %ebp
	movq	8(%rsi), %rdi
	movq	%rsi, %rbx
	leaq	.LC0(%rip), %rsi
	call	strcmp@PLT
	movl	%eax, %r14d
	cmpl	$2, %ebp
	je	.L21
	movq	16(%rbx), %rdi
	leaq	.LC2(%rip), %rsi
	xorl	%r13d, %r13d
	call	strcmp@PLT
	testl	%eax, %eax
	sete	%r13b
.L3:
	movl	$4000000, %edi
	xorl	%r12d, %r12d
	call	malloc@PLT
	movl	$1000000, %edi
	movq	%rax, %rbx
	call	malloc@PLT
	movl	$42, %edi
	movq	%rax, %rbp
	call	srand@PLT
	testl	%r14d, %r14d
	je	.L8
	jmp	.L19
	.p2align 4,,10
	.p2align 3
.L34:
	movb	$0, 0(%rbp,%r12)
	addq	$1, %r12
	cmpq	$1000000, %r12
	je	.L9
.L8:
	call	rand@PLT
	movslq	%eax, %rdx
	movl	%eax, %ecx
	imulq	$1374389535, %rdx, %rdx
	sarl	$31, %ecx
	sarq	$37, %rdx
	subl	%ecx, %edx
	imull	$100, %edx, %edx
	subl	%edx, %eax
	movl	%eax, (%rbx,%r12,4)
	call	rand@PLT
	movslq	%eax, %rdx
	movl	%eax, %ecx
	imulq	$1374389535, %rdx, %rdx
	sarl	$31, %ecx
	sarq	$37, %rdx
	subl	%ecx, %edx
	imull	$100, %edx, %edx
	subl	%edx, %eax
	cmpl	$94, %eax
	jle	.L34
	call	rand@PLT
	movslq	%eax, %rdx
	movl	%eax, %ecx
	imulq	$-1840700269, %rdx, %rdx
	sarl	$31, %ecx
	shrq	$32, %rdx
	addl	%eax, %edx
	sarl	$2, %edx
	subl	%ecx, %edx
	leal	0(,%rdx,8), %ecx
	subl	%edx, %ecx
	subl	%ecx, %eax
	addl	$1, %eax
	movb	%al, 0(%rbp,%r12)
	addq	$1, %r12
	cmpq	$1000000, %r12
	jne	.L8
.L9:
	movl	$2, %r12d
	movl	$1, %r15d
.L6:
	testl	%r13d, %r13d
	je	.L10
	movl	$5, %r13d
.L11:
	movl	%r12d, %edx
	movl	$1000000, %esi
	movq	%rbx, %rdi
	call	filter_sum
	movl	$1000000, %esi
	movq	%rbp, %rdi
	movq	%rax, %rdx
	movq	sink(%rip), %rax
	addq	%rdx, %rax
	movq	%rax, sink(%rip)
	call	dispatch
	movq	sink(%rip), %rdx
	movl	%eax, %eax
	addq	%rdx, %rax
	movq	%rax, sink(%rip)
	subl	$1, %r13d
	jne	.L11
	movq	%rbx, %rdi
	call	free@PLT
	movq	%rbp, %rdi
	call	free@PLT
.L12:
	movq	136(%rsp), %rax
	subq	%fs:40, %rax
	jne	.L35
	addq	$152, %rsp
	.cfi_remember_state
	.cfi_def_cfa_offset 56
	xorl	%eax, %eax
	popq	%rbx
	.cfi_def_cfa_offset 48
	popq	%rbp
	.cfi_def_cfa_offset 40
	popq	%r12
	.cfi_def_cfa_offset 32
	popq	%r13
	.cfi_def_cfa_offset 24
	popq	%r14
	.cfi_def_cfa_offset 16
	popq	%r15
	.cfi_def_cfa_offset 8
	ret
.L35:
	.cfi_restore_state
	call	__stack_chk_fail@PLT
	.cfi_endproc
	.section	.text.unlikely
	.cfi_startproc
	.type	main.cold, @function
main.cold:
.LFSB36:
.L10:
	.cfi_def_cfa_offset 208
	.cfi_offset 3, -56
	.cfi_offset 6, -48
	.cfi_offset 12, -40
	.cfi_offset 13, -32
	.cfi_offset 14, -24
	.cfi_offset 15, -16
	movl	%r12d, %edx
	movl	$1000000, %esi
	leaq	16(%rsp), %r14
	movq	%rbx, %rdi
	call	filter_sum
	movl	$1000000, %esi
	movq	%rbp, %rdi
	movq	%rax, %r13
	call	dispatch
	movq	sink(%rip), %rdx
	movl	%eax, %eax
	addq	%r13, %rax
	xorl	%r13d, %r13d
	addq	%rdx, %rax
	movq	%rax, sink(%rip)
	leaq	80(%rsp), %rax
	movq	%rax, (%rsp)
.L17:
	call	now_ns
	movl	%r12d, %edx
	movl	$1000000, %esi
	movq	%rbx, %rdi
	movq	%rax, 8(%rsp)
	call	filter_sum
	movq	%rax, %rdx
	movq	sink(%rip), %rax
	addq	%rdx, %rax
	movq	%rax, sink(%rip)
	call	now_ns
	subq	8(%rsp), %rax
	js	.L13
	pxor	%xmm0, %xmm0
	cvtsi2sdq	%rax, %xmm0
.L14:
	divsd	.LC3(%rip), %xmm0
	movsd	%xmm0, (%r14,%r13)
	call	now_ns
	movl	$1000000, %esi
	movq	%rbp, %rdi
	movq	%rax, 8(%rsp)
	call	dispatch
	movq	sink(%rip), %rdx
	movl	%eax, %eax
	addq	%rdx, %rax
	movq	%rax, sink(%rip)
	call	now_ns
	subq	8(%rsp), %rax
	js	.L15
	pxor	%xmm0, %xmm0
	cvtsi2sdq	%rax, %xmm0
.L16:
	movq	(%rsp), %rax
	divsd	.LC3(%rip), %xmm0
	movsd	%xmm0, (%rax,%r13)
	addq	$8, %r13
	cmpq	$56, %r13
	jne	.L17
	testl	%r15d, %r15d
	je	.L23
	leaq	.LC0(%rip), %r12
.L18:
	leaq	cmp_double(%rip), %rcx
	movq	%r14, %rdi
	movl	$8, %edx
	movl	$7, %esi
	call	qsort@PLT
	movsd	40(%rsp), %xmm0
	movq	%r12, %rdx
	leaq	.LC4(%rip), %rsi
	movl	$2, %edi
	movl	$1, %eax
	call	__printf_chk@PLT
	movq	(%rsp), %rdi
	movl	$8, %edx
	leaq	cmp_double(%rip), %rcx
	movl	$7, %esi
	call	qsort@PLT
	movsd	104(%rsp), %xmm0
	movq	%r12, %rdx
	leaq	.LC5(%rip), %rsi
	movl	$2, %edi
	movl	$1, %eax
	call	__printf_chk@PLT
	movq	%rbx, %rdi
	call	free@PLT
	movq	%rbp, %rdi
	call	free@PLT
	jmp	.L12
.L2:
	movl	$4000000, %edi
	xorl	%r13d, %r13d
	call	malloc@PLT
	movl	$1000000, %edi
	movq	%rax, %rbx
	call	malloc@PLT
	movl	$42, %edi
	movq	%rax, %rbp
	call	srand@PLT
.L19:
	xorl	%r12d, %r12d
	movl	$100, %r14d
.L5:
	call	rand@PLT
	cltd
	idivl	%r14d
	movl	%edx, (%rbx,%r12,4)
	call	rand@PLT
	andl	$7, %eax
	movb	%al, 0(%rbp,%r12)
	addq	$1, %r12
	cmpq	$1000000, %r12
	jne	.L5
	movl	$50, %r12d
	xorl	%r15d, %r15d
	jmp	.L6
.L21:
	xorl	%r13d, %r13d
	jmp	.L3
.L13:
	movq	%rax, %rdx
	andl	$1, %eax
	pxor	%xmm0, %xmm0
	shrq	%rdx
	orq	%rax, %rdx
	cvtsi2sdq	%rdx, %xmm0
	addsd	%xmm0, %xmm0
	jmp	.L14
.L15:
	movq	%rax, %rdx
	andl	$1, %eax
	pxor	%xmm0, %xmm0
	shrq	%rdx
	orq	%rax, %rdx
	cvtsi2sdq	%rdx, %xmm0
	addsd	%xmm0, %xmm0
	jmp	.L16
.L23:
	leaq	.LC1(%rip), %r12
	jmp	.L18
	.cfi_endproc
.LFE36:
	.section	.text.startup
	.size	main, .-main
	.section	.text.unlikely
	.size	main.cold, .-main.cold
.LCOLDE6:
	.section	.text.startup
.LHOTE6:
	.section	.text.unlikely
.LCOLDB7:
	.section	.text.hot,"ax",@progbits
.LHOTB7:
	.p2align 4
	.globl	filter_sum
	.type	filter_sum, @function
filter_sum:
.LFB33:
	.cfi_startproc
	endbr64
	movl	%edx, %r8d
	testq	%rsi, %rsi
	je	.L45
	leaq	-1(%rsi), %rax
	cmpq	$2, %rax
	jbe	.L46
	movd	%edx, %xmm7
	movq	%rsi, %rdx
	pxor	%xmm2, %xmm2
	movq	%rdi, %rax
	shrq	$2, %rdx
	pshufd	$0, %xmm7, %xmm7
	salq	$4, %rdx
	addq	%rdi, %rdx
	.p2align 4
	.p2align 3
.L39:
	movdqu	(%rax), %xmm0
	movdqa	%xmm7, %xmm1
	addq	$16, %rax
	pcmpgtd	%xmm0, %xmm1
	movdqa	%xmm0, %xmm4
	movdqa	%xmm0, %xmm3
	psrad	$31, %xmm4
	punpckldq	%xmm4, %xmm3
	punpckhdq	%xmm4, %xmm0
	movdqa	%xmm1, %xmm5
	movdqa	%xmm1, %xmm6
	psrad	$31, %xmm5
	punpckldq	%xmm5, %xmm6
	punpckhdq	%xmm5, %xmm1
	pand	%xmm6, %xmm3
	pand	%xmm1, %xmm0
	paddq	%xmm3, %xmm2
	paddq	%xmm0, %xmm2
	cmpq	%rax, %rdx
	jne	.L39
	movdqa	%xmm2, %xmm0
	psrldq	$8, %xmm0
	paddq	%xmm0, %xmm2
	movq	%xmm2, %rax
	testb	$3, %sil
	je	.L36
	movq	%rsi, %rdx
	andq	$-4, %rdx
.L43:
	movslq	(%rdi,%rdx,4), %rcx
	cmpl	%ecx, %r8d
	jg	.L42
.L44:
	addq	$1, %rdx
	cmpq	%rsi, %rdx
	jb	.L43
	ret
.L36:
	ret
.L46:
	xorl	%edx, %edx
	xorl	%eax, %eax
	jmp	.L43
.L42:
	addq	%rcx, %rax
	jmp	.L44
	.cfi_endproc
	.section	.text.unlikely
	.cfi_startproc
	.type	filter_sum.cold, @function
filter_sum.cold:
.LFSB33:
.L45:
	xorl	%eax, %eax
	ret
	.cfi_endproc
.LFE33:
	.section	.text.hot
	.size	filter_sum, .-filter_sum
	.section	.text.unlikely
	.size	filter_sum.cold, .-filter_sum.cold
.LCOLDE7:
	.section	.text.hot
.LHOTE7:
	.section	.text.unlikely
.LCOLDB8:
	.section	.text.hot
.LHOTB8:
	.p2align 4
	.globl	dispatch
	.type	dispatch, @function
dispatch:
.LFB34:
	.cfi_startproc
	endbr64
	testq	%rsi, %rsi
	je	.L66
	movq	%rdi, %rax
	movl	$1, %ecx
	leaq	(%rdi,%rsi), %rdi
	leaq	.L56(%rip), %rsi
	.p2align 4
	.p2align 3
.L63:
	cmpb	$6, (%rax)
	ja	.L54
	movzbl	(%rax), %edx
	movslq	(%rsi,%rdx,4), %rdx
	addq	%rsi, %rdx
	notrack jmp	*%rdx
	.section	.rodata
	.align 4
	.align 4
.L56:
	.long	.L62-.L56
	.long	.L61-.L56
	.long	.L60-.L56
	.long	.L59-.L56
	.long	.L58-.L56
	.long	.L57-.L56
	.long	.L55-.L56
	.section	.text.hot
	.p2align 4,,10
	.p2align 3
.L62:
	addq	$1, %rax
	leal	1(%rcx,%rcx,2), %ecx
	cmpq	%rax, %rdi
	jne	.L63
.L52:
	movl	%ecx, %eax
	ret
	.p2align 4,,10
	.p2align 3
.L55:
	movl	$-12, %edx
	subl	%ecx, %edx
	movl	%edx, %ecx
	.p2align 4
	.p2align 3
.L64:
	addq	$1, %rax
	cmpq	%rax, %rdi
	jne	.L63
	jmp	.L52
	.p2align 4,,10
	.p2align 3
.L61:
	xorl	$1515870810, %ecx
	jmp	.L64
	.p2align 4,,10
	.p2align 3
.L60:
	leal	-7(,%rcx,4), %ecx
	jmp	.L64
	.p2align 4,,10
	.p2align 3
.L58:
	movl	%ecx, %edx
	shrl	%edx
	xorl	%edx, %ecx
	jmp	.L64
	.p2align 4,,10
	.p2align 3
.L59:
	addl	$13, %ecx
	jmp	.L64
	.p2align 4,,10
	.p2align 3
.L57:
	leal	-3(%rcx,%rcx,4), %ecx
	jmp	.L64
.L54:
	leal	0(,%rcx,8), %edx
	subl	%ecx, %edx
	movl	%edx, %ecx
	xorl	$19, %ecx
	jmp	.L64
	.cfi_endproc
	.section	.text.unlikely
	.cfi_startproc
	.type	dispatch.cold, @function
dispatch.cold:
.LFSB34:
.L66:
	movl	$1, %ecx
	jmp	.L52
	.cfi_endproc
.LFE34:
	.section	.text.hot
	.size	dispatch, .-dispatch
	.section	.text.unlikely
	.size	dispatch.cold, .-dispatch.cold
.LCOLDE8:
	.section	.text.hot
.LHOTE8:
	.section	.text.unlikely
	.type	cmp_double, @function
cmp_double:
.LFB11:
	.cfi_startproc
	endbr64
	movsd	(%rdi), %xmm0
	movsd	(%rsi), %xmm1
	xorl	%eax, %eax
	comisd	%xmm1, %xmm0
	seta	%al
	xorl	%edx, %edx
	comisd	%xmm0, %xmm1
	seta	%dl
	subl	%edx, %eax
	ret
	.cfi_endproc
.LFE11:
	.size	cmp_double, .-cmp_double
	.type	now_ns, @function
now_ns:
.LFB10:
	.cfi_startproc
	subq	$40, %rsp
	.cfi_def_cfa_offset 48
	movl	$1, %edi
	movq	%fs:40, %rsi
	movq	%rsi, 24(%rsp)
	leaq	8(%rsp), %rsi
	call	clock_gettime@PLT
	imulq	$1000000000, 8(%rsp), %rax
	addq	16(%rsp), %rax
	movq	24(%rsp), %rdx
	subq	%fs:40, %rdx
	je	.L71
	call	__stack_chk_fail@PLT
.L71:
	addq	$40, %rsp
	.cfi_def_cfa_offset 8
	ret
	.cfi_endproc
.LFE10:
	.size	now_ns, .-now_ns
	.local	sink
	.comm	sink,8,8
	.section	.rodata.cst8,"aM",@progbits,8
	.align 8
.LC3:
	.long	0
	.long	1093567616
	.ident	"GCC: (Ubuntu 15.2.0-16ubuntu1) 15.2.0"
	.section	.note.GNU-stack,"",@progbits
	.section	.note.gnu.property,"a"
	.align 8
	.long	1f - 0f
	.long	4f - 1f
	.long	5
0:
	.string	"GNU"
1:
	.align 8
	.long	0xc0000002
	.long	3f - 2f
2:
	.long	0x3
3:
	.align 8
4:
