	.file	"funcs_other.c"
	.text
	.p2align 4
	.globl	init_lut
	.type	init_lut, @function
init_lut:
.LFB0:
	.cfi_startproc
	endbr64
	leaq	256+lower_lut(%rip), %rsi
	movl	$-97, %ecx
	leaq	-256(%rsi), %rax
	subl	%eax, %ecx
	.p2align 5
	.p2align 4
	.p2align 3
.L2:
	leal	(%rcx,%rax), %edx
	cmpl	$25, %edx
	setbe	(%rax)
	addq	$1, %rax
	cmpq	%rsi, %rax
	jne	.L2
	ret
	.cfi_endproc
.LFE0:
	.size	init_lut, .-init_lut
	.p2align 4
	.globl	count_lower_cmp_o2
	.type	count_lower_cmp_o2, @function
count_lower_cmp_o2:
.LFB1:
	.cfi_startproc
	endbr64
	testq	%rsi, %rsi
	je	.L8
	addq	%rdi, %rsi
	xorl	%edx, %edx
	.p2align 5
	.p2align 4
	.p2align 3
.L7:
	movzbl	(%rdi), %eax
	subl	$97, %eax
	cmpb	$25, %al
	setbe	%al
	addq	$1, %rdi
	movzbl	%al, %eax
	addq	%rax, %rdx
	cmpq	%rdi, %rsi
	jne	.L7
	movq	%rdx, %rax
	ret
	.p2align 4,,10
	.p2align 3
.L8:
	xorl	%edx, %edx
	movq	%rdx, %rax
	ret
	.cfi_endproc
.LFE1:
	.size	count_lower_cmp_o2, .-count_lower_cmp_o2
	.p2align 4
	.globl	count_lower_lut
	.type	count_lower_lut, @function
count_lower_lut:
.LFB2:
	.cfi_startproc
	endbr64
	testq	%rsi, %rsi
	je	.L13
	addq	%rdi, %rsi
	xorl	%eax, %eax
	leaq	lower_lut(%rip), %rcx
	.p2align 5
	.p2align 4
	.p2align 3
.L12:
	movzbl	(%rdi), %edx
	addq	$1, %rdi
	movzbl	(%rcx,%rdx), %edx
	addq	%rdx, %rax
	cmpq	%rdi, %rsi
	jne	.L12
	ret
	.p2align 4,,10
	.p2align 3
.L13:
	xorl	%eax, %eax
	ret
	.cfi_endproc
.LFE2:
	.size	count_lower_lut, .-count_lower_lut
	.p2align 4
	.globl	process_orders_split
	.type	process_orders_split, @function
process_orders_split:
.LFB3:
	.cfi_startproc
	endbr64
	testq	%rsi, %rsi
	je	.L23
	leaq	(%rsi,%rsi,2), %rsi
	movq	%rdi, %rax
	leaq	(%rdi,%rsi,4), %r9
	xorl	%edi, %edi
	xorl	%esi, %esi
	jmp	.L19
	.p2align 6
	.p2align 4,,10
	.p2align 3
.L32:
	movq	(%rax), %r10
	leaq	(%rsi,%rsi,2), %r8
	addq	$12, %rax
	addq	$1, %rsi
	movq	%r10, (%rdx,%r8,4)
	movl	-4(%rax), %r10d
	movl	%r10d, 8(%rdx,%r8,4)
	cmpq	%r9, %rax
	je	.L31
.L19:
	movl	(%rax), %r8d
	testl	%r8d, %r8d
	je	.L32
	movq	(%rax), %r10
	leaq	(%rdi,%rdi,2), %r8
	addq	$12, %rax
	addq	$1, %rdi
	movq	%r10, (%rcx,%r8,4)
	movl	-4(%rax), %r10d
	movl	%r10d, 8(%rcx,%r8,4)
	cmpq	%r9, %rax
	jne	.L19
.L31:
	testq	%rsi, %rsi
	je	.L24
	leaq	4(%rdx), %rax
	leaq	(%rsi,%rsi,2), %rdx
	leaq	(%rax,%rdx,4), %r9
	xorl	%edx, %edx
	.p2align 5
	.p2align 4
	.p2align 3
.L21:
	movslq	(%rax), %rsi
	movslq	4(%rax), %r8
	addq	$12, %rax
	imulq	%r8, %rsi
	addq	%rsi, %rdx
	cmpq	%rax, %r9
	jne	.L21
.L20:
	testq	%rdi, %rdi
	je	.L15
	leaq	4(%rcx), %rax
	leaq	(%rdi,%rdi,2), %rcx
	leaq	(%rax,%rcx,4), %rdi
	.p2align 5
	.p2align 4
	.p2align 3
.L22:
	movslq	(%rax), %rcx
	movslq	4(%rax), %rsi
	addq	$12, %rax
	imulq	%rsi, %rcx
	subq	%rcx, %rdx
	cmpq	%rax, %rdi
	jne	.L22
.L15:
	movq	%rdx, %rax
	ret
	.p2align 4,,10
	.p2align 3
.L23:
	xorl	%edx, %edx
	movq	%rdx, %rax
	ret
.L24:
	xorl	%edx, %edx
	jmp	.L20
	.cfi_endproc
.LFE3:
	.size	process_orders_split, .-process_orders_split
	.p2align 4
	.globl	cond_inc_arith
	.type	cond_inc_arith, @function
cond_inc_arith:
.LFB4:
	.cfi_startproc
	endbr64
	movq	%rsi, %r8
	movq	%rdx, %rsi
	testq	%rdx, %rdx
	je	.L36
	xorl	%edx, %edx
	xorl	%ecx, %ecx
	.p2align 5
	.p2align 4
	.p2align 3
.L35:
	xorl	%eax, %eax
	cmpb	$0, (%r8,%rdx)
	setne	%al
	addl	(%rdi,%rdx,4), %eax
	addq	$1, %rdx
	cltq
	addq	%rax, %rcx
	cmpq	%rdx, %rsi
	jne	.L35
	movq	%rcx, %rax
	ret
	.p2align 4,,10
	.p2align 3
.L36:
	xorl	%ecx, %ecx
	movq	%rcx, %rax
	ret
	.cfi_endproc
.LFE4:
	.size	cond_inc_arith, .-cond_inc_arith
	.p2align 4
	.globl	cond_zero_arith
	.type	cond_zero_arith, @function
cond_zero_arith:
.LFB5:
	.cfi_startproc
	endbr64
	movq	%rsi, %r8
	movq	%rdx, %rsi
	testq	%rdx, %rdx
	je	.L41
	xorl	%eax, %eax
	xorl	%ecx, %ecx
	xorl	%r9d, %r9d
	.p2align 5
	.p2align 4
	.p2align 3
.L40:
	cmpb	$0, (%r8,%rax)
	movl	%r9d, %edx
	cmove	(%rdi,%rax,4), %edx
	addq	$1, %rax
	movslq	%edx, %rdx
	addq	%rdx, %rcx
	cmpq	%rax, %rsi
	jne	.L40
	movq	%rcx, %rax
	ret
	.p2align 4,,10
	.p2align 3
.L41:
	xorl	%ecx, %ecx
	movq	%rcx, %rax
	ret
	.cfi_endproc
.LFE5:
	.size	cond_zero_arith, .-cond_zero_arith
	.p2align 4
	.globl	cond_zero_cmov
	.type	cond_zero_cmov, @function
cond_zero_cmov:
.LFB6:
	.cfi_startproc
	endbr64
	movq	%rdi, %r8
	testq	%rdx, %rdx
	je	.L47
	xorl	%eax, %eax
	xorl	%ecx, %ecx
	.p2align 5
	.p2align 4
	.p2align 3
.L46:
	cmpb	$0, (%rsi,%rax)
	jne	.L45
	movslq	(%r8,%rax,4), %rdi
	addq	%rdi, %rcx
.L45:
	addq	$1, %rax
	cmpq	%rax, %rdx
	jne	.L46
	movq	%rcx, %rax
	ret
	.p2align 4,,10
	.p2align 3
.L47:
	xorl	%ecx, %ecx
	movq	%rcx, %rax
	ret
	.cfi_endproc
.LFE6:
	.size	cond_zero_cmov, .-cond_zero_cmov
	.local	lower_lut
	.comm	lower_lut,256,32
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
