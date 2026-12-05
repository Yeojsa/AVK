	.file	"pgo.c"
	.text
	.p2align 4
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
	.p2align 4
	.globl	filter_sum
	.type	filter_sum, @function
filter_sum:
.LFB33:
	.cfi_startproc
	endbr64
	movq	%rsi, %rax
	movl	%edx, %esi
	testq	%rax, %rax
	je	.L7
	leaq	(%rdi,%rax,4), %r8
	xorl	%edx, %edx
	.p2align 5
	.p2align 4
	.p2align 3
.L6:
	movslq	(%rdi), %rax
	movq	%rax, %rcx
	addq	%rdx, %rax
	cmpl	%esi, %ecx
	cmovl	%rax, %rdx
	addq	$4, %rdi
	cmpq	%r8, %rdi
	jne	.L6
	movq	%rdx, %rax
	ret
	.p2align 4,,10
	.p2align 3
.L7:
	xorl	%edx, %edx
	movq	%rdx, %rax
	ret
	.cfi_endproc
.LFE33:
	.size	filter_sum, .-filter_sum
	.p2align 4
	.globl	dispatch
	.type	dispatch, @function
dispatch:
.LFB34:
	.cfi_startproc
	endbr64
	testq	%rsi, %rsi
	je	.L22
	addq	%rdi, %rsi
	movl	$1, %edx
	leaq	.L13(%rip), %rcx
	.p2align 4
	.p2align 3
.L21:
	cmpb	$6, (%rdi)
	ja	.L11
	movzbl	(%rdi), %eax
	movslq	(%rcx,%rax,4), %rax
	addq	%rcx, %rax
	notrack jmp	*%rax
	.section	.rodata
	.align 4
	.align 4
.L13:
	.long	.L19-.L13
	.long	.L18-.L13
	.long	.L17-.L13
	.long	.L16-.L13
	.long	.L15-.L13
	.long	.L14-.L13
	.long	.L12-.L13
	.text
	.p2align 4,,10
	.p2align 3
.L14:
	leal	-3(%rdx,%rdx,4), %edx
	.p2align 4
	.p2align 3
.L20:
	addq	$1, %rdi
	cmpq	%rsi, %rdi
	jne	.L21
	movl	%edx, %eax
	ret
	.p2align 4,,10
	.p2align 3
.L15:
	movl	%edx, %eax
	shrl	%eax
	xorl	%eax, %edx
	jmp	.L20
	.p2align 4,,10
	.p2align 3
.L16:
	addl	$13, %edx
	jmp	.L20
	.p2align 4,,10
	.p2align 3
.L17:
	leal	-7(,%rdx,4), %edx
	jmp	.L20
	.p2align 4,,10
	.p2align 3
.L18:
	xorl	$1515870810, %edx
	jmp	.L20
	.p2align 4,,10
	.p2align 3
.L19:
	leal	1(%rdx,%rdx,2), %edx
	jmp	.L20
	.p2align 4,,10
	.p2align 3
.L12:
	movl	$-12, %eax
	subl	%edx, %eax
	movl	%eax, %edx
	jmp	.L20
.L11:
	leal	0(,%rdx,8), %eax
	subl	%edx, %eax
	xorl	$19, %eax
	movl	%eax, %edx
	jmp	.L20
	.p2align 4,,10
	.p2align 3
.L22:
	movl	$1, %edx
	movl	%edx, %eax
	ret
	.cfi_endproc
.LFE34:
	.size	dispatch, .-dispatch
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
	.section	.text.startup,"ax",@progbits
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
	subq	$200, %rsp
	.cfi_def_cfa_offset 256
	movq	%fs:40, %rax
	movq	%rax, 184(%rsp)
	xorl	%eax, %eax
	cmpl	$1, %edi
	jle	.L25
	movl	%edi, %ebx
	movq	8(%rsi), %rdi
	movq	%rsi, %rbp
	leaq	.LC0(%rip), %rsi
	call	strcmp@PLT
	movl	%eax, %r14d
	cmpl	$2, %ebx
	je	.L41
	movq	16(%rbp), %rdi
	leaq	.LC2(%rip), %rsi
	xorl	%ebx, %ebx
	call	strcmp@PLT
	testl	%eax, %eax
	sete	%bl
.L26:
	movl	$4000000, %edi
	call	malloc@PLT
	movl	$1000000, %edi
	movq	%rax, %r13
	call	malloc@PLT
	movl	$42, %edi
	movq	%rax, %r12
	call	srand@PLT
	testl	%r14d, %r14d
	jne	.L42
	movl	$2, 20(%rsp)
	movl	$1, %r15d
.L27:
	xorl	%ebp, %ebp
	jmp	.L30
	.p2align 4,,10
	.p2align 3
.L53:
	call	rand@PLT
	movslq	%eax, %rdx
	movl	%eax, %ecx
	imulq	$1374389535, %rdx, %rdx
	sarl	$31, %ecx
	sarq	$37, %rdx
	subl	%ecx, %edx
	imull	$100, %edx, %edx
	subl	%edx, %eax
	xorl	%edx, %edx
	cmpl	$94, %eax
	jg	.L51
.L29:
	movb	%dl, (%r12,%rbp)
	addq	$1, %rbp
	cmpq	$1000000, %rbp
	je	.L52
.L30:
	call	rand@PLT
	movslq	%eax, %rdx
	movl	%eax, %ecx
	imulq	$1374389535, %rdx, %rdx
	sarl	$31, %ecx
	sarq	$37, %rdx
	subl	%ecx, %edx
	imull	$100, %edx, %edx
	subl	%edx, %eax
	movl	%eax, 0(%r13,%rbp,4)
	testl	%r15d, %r15d
	jne	.L53
	call	rand@PLT
	movl	%eax, %edx
	andl	$7, %edx
	jmp	.L29
.L41:
	xorl	%ebx, %ebx
	jmp	.L26
	.p2align 4,,10
	.p2align 3
.L51:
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
	leal	1(%rax), %edx
	jmp	.L29
	.p2align 4,,10
	.p2align 3
.L52:
	testl	%ebx, %ebx
	jne	.L54
	movl	20(%rsp), %edx
	movl	$1000000, %esi
	movq	%r13, %rdi
	leaq	48(%rsp), %rbx
	call	filter_sum
	movl	$1000000, %esi
	movq	%r12, %rdi
	movq	%rax, %r8
	call	dispatch
	movq	sink(%rip), %rdx
	movl	%eax, %eax
	addq	%r8, %rax
	addq	%rdx, %rax
	movq	%rax, sink(%rip)
	leaq	64(%rsp), %rax
	movq	%rax, 32(%rsp)
	movq	%rax, %rbp
	leaq	128(%rsp), %rax
	movq	%rax, 40(%rsp)
	movq	%rax, %r14
	leaq	120(%rsp), %rax
	movq	%rax, 24(%rsp)
	jmp	.L38
	.p2align 4,,10
	.p2align 3
.L56:
	pxor	%xmm0, %xmm0
	cvtsi2sdq	%rax, %xmm0
.L35:
	divsd	.LC3(%rip), %xmm0
	movq	%rbx, %rsi
	movsd	%xmm0, 0(%rbp)
	movl	$1, %edi
	call	clock_gettime@PLT
	movq	56(%rsp), %rcx
	movl	$1000000, %esi
	movq	%r12, %rdi
	imulq	$1000000000, 48(%rsp), %rdx
	movq	%rcx, (%rsp)
	movq	%rdx, 8(%rsp)
	call	dispatch
	movq	sink(%rip), %rsi
	movl	$1, %edi
	movl	%eax, %eax
	addq	%rsi, %rax
	movq	%rbx, %rsi
	movq	%rax, sink(%rip)
	call	clock_gettime@PLT
	imulq	$1000000000, 48(%rsp), %rax
	subq	(%rsp), %rax
	addq	56(%rsp), %rax
	subq	8(%rsp), %rax
	js	.L36
	pxor	%xmm0, %xmm0
	cvtsi2sdq	%rax, %xmm0
.L37:
	divsd	.LC3(%rip), %xmm0
	addq	$8, %rbp
	movsd	%xmm0, (%r14)
	addq	$8, %r14
	cmpq	24(%rsp), %rbp
	je	.L55
.L38:
	movq	%rbx, %rsi
	movl	$1, %edi
	call	clock_gettime@PLT
	movq	56(%rsp), %r8
	movl	20(%rsp), %edx
	movq	%r13, %rdi
	imulq	$1000000000, 48(%rsp), %rcx
	movl	$1000000, %esi
	movq	%r8, (%rsp)
	movq	%rcx, 8(%rsp)
	call	filter_sum
	movq	%rbx, %rsi
	movl	$1, %edi
	movq	%rax, %rdx
	movq	sink(%rip), %rax
	addq	%rdx, %rax
	movq	%rax, sink(%rip)
	call	clock_gettime@PLT
	imulq	$1000000000, 48(%rsp), %rax
	subq	(%rsp), %rax
	addq	56(%rsp), %rax
	subq	8(%rsp), %rax
	jns	.L56
	movq	%rax, %rdx
	andl	$1, %eax
	pxor	%xmm0, %xmm0
	shrq	%rdx
	orq	%rax, %rdx
	cvtsi2sdq	%rdx, %xmm0
	addsd	%xmm0, %xmm0
	jmp	.L35
	.p2align 4,,10
	.p2align 3
.L36:
	movq	%rax, %rdx
	andl	$1, %eax
	pxor	%xmm0, %xmm0
	shrq	%rdx
	orq	%rax, %rdx
	cvtsi2sdq	%rdx, %xmm0
	addsd	%xmm0, %xmm0
	jmp	.L37
.L55:
	testl	%r15d, %r15d
	je	.L44
	leaq	.LC0(%rip), %rbx
.L39:
	movq	32(%rsp), %rdi
	movl	$8, %edx
	movl	$7, %esi
	leaq	cmp_double(%rip), %rcx
	call	qsort@PLT
	movsd	88(%rsp), %xmm0
	movq	%rbx, %rdx
	leaq	.LC4(%rip), %rsi
	movl	$2, %edi
	movl	$1, %eax
	call	__printf_chk@PLT
	movq	40(%rsp), %rdi
	movl	$8, %edx
	movl	$7, %esi
	leaq	cmp_double(%rip), %rcx
	call	qsort@PLT
	movq	%rbx, %rdx
	movl	$2, %edi
	movsd	152(%rsp), %xmm0
	leaq	.LC5(%rip), %rsi
	movl	$1, %eax
	call	__printf_chk@PLT
.L50:
	movq	%r13, %rdi
	call	free@PLT
	movq	%r12, %rdi
	call	free@PLT
	movq	184(%rsp), %rax
	subq	%fs:40, %rax
	jne	.L57
	addq	$200, %rsp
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
.L25:
	.cfi_restore_state
	movl	$4000000, %edi
	xorl	%ebx, %ebx
	xorl	%r15d, %r15d
	call	malloc@PLT
	movl	$1000000, %edi
	movq	%rax, %r13
	call	malloc@PLT
	movl	$42, %edi
	movq	%rax, %r12
	call	srand@PLT
	movl	$50, 20(%rsp)
	jmp	.L27
.L54:
	movl	$5, %r9d
.L32:
	movl	20(%rsp), %edx
	movl	$1000000, %esi
	movq	%r13, %rdi
	call	filter_sum
	movl	$1000000, %esi
	movq	%r12, %rdi
	movq	%rax, %rdx
	movq	sink(%rip), %rax
	addq	%rdx, %rax
	movq	%rax, sink(%rip)
	call	dispatch
	movq	sink(%rip), %rdx
	movl	%eax, %eax
	addq	%rdx, %rax
	movq	%rax, sink(%rip)
	subl	$1, %r9d
	jne	.L32
	jmp	.L50
.L44:
	leaq	.LC1(%rip), %rbx
	jmp	.L39
.L42:
	movl	$50, 20(%rsp)
	xorl	%r15d, %r15d
	jmp	.L27
.L57:
	call	__stack_chk_fail@PLT
	.cfi_endproc
.LFE36:
	.size	main, .-main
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
