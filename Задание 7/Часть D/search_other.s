	.file	"search_other.c"
	.text
	.p2align 4
	.globl	lb_branchless
	.type	lb_branchless, @function
lb_branchless:
.LFB0:
	.cfi_startproc
	endbr64
	movl	%edx, %r8d
	xorl	%eax, %eax
	testq	%rsi, %rsi
	je	.L1
	xorl	%edx, %edx
	cmpq	$1, %rsi
	je	.L3
	.p2align 5
	.p2align 4
	.p2align 3
.L5:
	movq	%rsi, %rax
	shrq	%rax
	leaq	(%rax,%rdx), %rcx
	cmpl	%r8d, (%rdi,%rcx,4)
	cmovl	%rcx, %rdx
	subq	%rax, %rsi
	cmpq	$1, %rsi
	ja	.L5
	leaq	(%rdi,%rdx,4), %rdi
.L3:
	xorl	%eax, %eax
	cmpl	%r8d, (%rdi)
	setl	%al
	addq	%rdx, %rax
.L1:
	ret
	.cfi_endproc
.LFE0:
	.size	lb_branchless, .-lb_branchless
	.p2align 4
	.globl	lb_prefetch
	.type	lb_prefetch, @function
lb_prefetch:
.LFB1:
	.cfi_startproc
	endbr64
	movq	%rsi, %r8
	movl	%edx, %r10d
	xorl	%eax, %eax
	testq	%rsi, %rsi
	je	.L12
	cmpq	$1, %rsi
	je	.L20
	movq	%rsi, %rcx
	xorl	%esi, %esi
	.p2align 4
	.p2align 3
.L18:
	movq	%rcx, %rax
	shrq	%rax
	subq	%rax, %rcx
	addq	%rsi, %rax
	movq	%rcx, %rdx
	shrq	%rdx
	leaq	(%rdx,%rsi), %r9
	addq	%rax, %rdx
	cmpq	%r8, %r9
	jnb	.L15
	prefetcht2	(%rdi,%r9,4)
.L15:
	cmpq	%r8, %rdx
	jnb	.L16
	prefetcht2	(%rdi,%rdx,4)
.L16:
	cmpl	%r10d, (%rdi,%rax,4)
	cmovl	%rax, %rsi
	cmpq	$1, %rcx
	ja	.L18
	leaq	(%rdi,%rsi,4), %rdi
.L14:
	xorl	%eax, %eax
	cmpl	%r10d, (%rdi)
	setl	%al
	addq	%rsi, %rax
.L12:
	ret
	.p2align 4,,10
	.p2align 3
.L20:
	xorl	%esi, %esi
	jmp	.L14
	.cfi_endproc
.LFE1:
	.size	lb_prefetch, .-lb_prefetch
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
