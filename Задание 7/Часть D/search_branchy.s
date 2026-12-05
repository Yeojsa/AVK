	.file	"search_branchy.c"
	.text
	.p2align 4
	.globl	lb_branchy
	.type	lb_branchy, @function
lb_branchy:
.LFB0:
	.cfi_startproc
	endbr64
	movl	%edx, %ecx
	xorl	%edx, %edx
	jmp	.L3
	.p2align 5
	.p2align 4,,10
	.p2align 3
.L4:
	movq	%rsi, %rax
	subq	%rdx, %rax
	shrq	%rax
	addq	%rdx, %rax
	cmpl	%ecx, (%rdi,%rax,4)
	jl	.L7
	movq	%rax, %rsi
.L3:
	cmpq	%rsi, %rdx
	jb	.L4
	movq	%rdx, %rax
	ret
	.p2align 4,,10
	.p2align 3
.L7:
	leaq	1(%rax), %rdx
	jmp	.L3
	.cfi_endproc
.LFE0:
	.size	lb_branchy, .-lb_branchy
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
