	.file	"sum_branchy.c"
	.text
	.p2align 4
	.globl	sum_if
	.type	sum_if, @function
sum_if:
.LFB0:
	.cfi_startproc
	endbr64
	movl	%edx, %ecx
	testq	%rsi, %rsi
	je	.L5
	leaq	(%rdi,%rsi,4), %rsi
	xorl	%edx, %edx
	.p2align 5
	.p2align 4
	.p2align 3
.L4:
	movslq	(%rdi), %rax
	cmpl	%ecx, %eax
	jge	.L3
	addq	%rax, %rdx
.L3:
	addq	$4, %rdi
	cmpq	%rsi, %rdi
	jne	.L4
	movq	%rdx, %rax
	ret
	.p2align 4,,10
	.p2align 3
.L5:
	xorl	%edx, %edx
	movq	%rdx, %rax
	ret
	.cfi_endproc
.LFE0:
	.size	sum_if, .-sum_if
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
