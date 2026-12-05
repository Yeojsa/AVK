	.file	"funcs_if.c"
	.text
	.p2align 4
	.globl	absdiff_if
	.type	absdiff_if, @function
absdiff_if:
.LFB0:
	.cfi_startproc
	endbr64
	movq	%rdi, %r8
	movq	%rsi, %r9
	movq	%rdx, %rdi
	testq	%rdx, %rdx
	je	.L6
	xorl	%eax, %eax
	xorl	%esi, %esi
	jmp	.L5
	.p2align 5
	.p2align 4,,10
	.p2align 3
.L9:
	subl	%edx, %ecx
	addq	$1, %rax
	movslq	%ecx, %rcx
	addq	%rcx, %rsi
	cmpq	%rax, %rdi
	je	.L1
.L5:
	movl	(%r8,%rax,4), %ecx
	movl	(%r9,%rax,4), %edx
	cmpl	%edx, %ecx
	jg	.L9
	subl	%ecx, %edx
	addq	$1, %rax
	movslq	%edx, %rdx
	addq	%rdx, %rsi
	cmpq	%rax, %rdi
	jne	.L5
.L1:
	movq	%rsi, %rax
	ret
	.p2align 4,,10
	.p2align 3
.L6:
	xorl	%esi, %esi
	movq	%rsi, %rax
	ret
	.cfi_endproc
.LFE0:
	.size	absdiff_if, .-absdiff_if
	.p2align 4
	.globl	relu_if
	.type	relu_if, @function
relu_if:
.LFB1:
	.cfi_startproc
	endbr64
	testq	%rdx, %rdx
	je	.L14
	leaq	(%rdi,%rdx,4), %rsi
	xorl	%edx, %edx
	.p2align 5
	.p2align 4
	.p2align 3
.L13:
	movslq	(%rdi), %rax
	movq	%rax, %rcx
	addq	%rdx, %rax
	testl	%ecx, %ecx
	cmovns	%rax, %rdx
	addq	$4, %rdi
	cmpq	%rsi, %rdi
	jne	.L13
	movq	%rdx, %rax
	ret
	.p2align 4,,10
	.p2align 3
.L14:
	xorl	%edx, %edx
	movq	%rdx, %rax
	ret
	.cfi_endproc
.LFE1:
	.size	relu_if, .-relu_if
	.p2align 4
	.globl	max_if
	.type	max_if, @function
max_if:
.LFB2:
	.cfi_startproc
	endbr64
	movq	%rdi, %r10
	movq	%rsi, %r11
	movq	%rdx, %r9
	testq	%rdx, %rdx
	je	.L21
	xorl	%edx, %edx
	xorl	%eax, %eax
	.p2align 6
	.p2align 4
	.p2align 3
.L20:
	movslq	(%r10,%rdx,4), %rcx
	movslq	(%r11,%rdx,4), %r8
	movq	%rcx, %rdi
	addq	%rax, %rcx
	addq	%r8, %rax
	cmpl	%r8d, %edi
	cmovg	%rcx, %rax
	addq	$1, %rdx
	cmpq	%rdx, %r9
	jne	.L20
	ret
	.p2align 4,,10
	.p2align 3
.L21:
	xorl	%eax, %eax
	ret
	.cfi_endproc
.LFE2:
	.size	max_if, .-max_if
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
