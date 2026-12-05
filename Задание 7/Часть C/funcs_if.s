	.file	"funcs_if.c"
	.text
	.p2align 4
	.globl	count_lower_cmp
	.type	count_lower_cmp, @function
count_lower_cmp:
.LFB0:
	.cfi_startproc
	endbr64
	testq	%rsi, %rsi
	je	.L5
	addq	%rdi, %rsi
	xorl	%edx, %edx
	.p2align 5
	.p2align 4
	.p2align 3
.L4:
	movzbl	(%rdi), %eax
	subl	$97, %eax
	cmpb	$25, %al
	ja	.L3
	addq	$1, %rdx
.L3:
	addq	$1, %rdi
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
	.size	count_lower_cmp, .-count_lower_cmp
	.p2align 4
	.globl	process_orders_if
	.type	process_orders_if, @function
process_orders_if:
.LFB1:
	.cfi_startproc
	endbr64
	testq	%rsi, %rsi
	je	.L13
	leaq	(%rsi,%rsi,2), %rax
	xorl	%edx, %edx
	leaq	(%rdi,%rax,4), %rsi
	jmp	.L12
	.p2align 5
	.p2align 4,,10
	.p2align 3
.L15:
	addq	$12, %rdi
	addq	%rax, %rdx
	cmpq	%rdi, %rsi
	je	.L8
.L12:
	movslq	8(%rdi), %rcx
	movslq	4(%rdi), %rax
	imulq	%rcx, %rax
	movl	(%rdi), %ecx
	testl	%ecx, %ecx
	je	.L15
	addq	$12, %rdi
	subq	%rax, %rdx
	cmpq	%rdi, %rsi
	jne	.L12
.L8:
	movq	%rdx, %rax
	ret
	.p2align 4,,10
	.p2align 3
.L13:
	xorl	%edx, %edx
	movq	%rdx, %rax
	ret
	.cfi_endproc
.LFE1:
	.size	process_orders_if, .-process_orders_if
	.p2align 4
	.globl	cond_inc_if
	.type	cond_inc_if, @function
cond_inc_if:
.LFB2:
	.cfi_startproc
	endbr64
	movq	%rsi, %r8
	movq	%rdx, %rsi
	testq	%rdx, %rdx
	je	.L20
	xorl	%eax, %eax
	xorl	%ecx, %ecx
	.p2align 5
	.p2align 4
	.p2align 3
.L19:
	movl	(%rdi,%rax,4), %edx
	cmpb	$0, (%r8,%rax)
	je	.L18
	addl	$1, %edx
.L18:
	movslq	%edx, %rdx
	addq	$1, %rax
	addq	%rdx, %rcx
	cmpq	%rax, %rsi
	jne	.L19
	movq	%rcx, %rax
	ret
	.p2align 4,,10
	.p2align 3
.L20:
	xorl	%ecx, %ecx
	movq	%rcx, %rax
	ret
	.cfi_endproc
.LFE2:
	.size	cond_inc_if, .-cond_inc_if
	.p2align 4
	.globl	cond_zero_if
	.type	cond_zero_if, @function
cond_zero_if:
.LFB3:
	.cfi_startproc
	endbr64
	movq	%rdi, %r8
	testq	%rdx, %rdx
	je	.L26
	xorl	%eax, %eax
	xorl	%ecx, %ecx
	.p2align 5
	.p2align 4
	.p2align 3
.L25:
	cmpb	$0, (%rsi,%rax)
	jne	.L24
	movslq	(%r8,%rax,4), %rdi
	addq	%rdi, %rcx
.L24:
	addq	$1, %rax
	cmpq	%rax, %rdx
	jne	.L25
	movq	%rcx, %rax
	ret
	.p2align 4,,10
	.p2align 3
.L26:
	xorl	%ecx, %ecx
	movq	%rcx, %rax
	ret
	.cfi_endproc
.LFE3:
	.size	cond_zero_if, .-cond_zero_if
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
