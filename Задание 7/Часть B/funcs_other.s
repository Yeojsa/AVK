	.file	"funcs_other.c"
	.text
	.p2align 4
	.globl	absdiff_ternary
	.type	absdiff_ternary, @function
absdiff_ternary:
.LFB0:
	.cfi_startproc
	endbr64
	movq	%rdi, %r10
	movq	%rsi, %r11
	movq	%rdx, %r9
	testq	%rdx, %rdx
	je	.L6
	xorl	%edx, %edx
	xorl	%edi, %edi
	.p2align 6
	.p2align 4
	.p2align 3
.L5:
	movl	(%r10,%rdx,4), %esi
	movl	(%r11,%rdx,4), %ecx
	movl	%esi, %r8d
	movl	%ecx, %eax
	subl	%ecx, %r8d
	subl	%esi, %eax
	cmpl	%ecx, %esi
	cmovg	%r8d, %eax
	addq	$1, %rdx
	cltq
	addq	%rax, %rdi
	cmpq	%rdx, %r9
	jne	.L5
	movq	%rdi, %rax
	ret
	.p2align 4,,10
	.p2align 3
.L6:
	xorl	%edi, %edi
	movq	%rdi, %rax
	ret
	.cfi_endproc
.LFE0:
	.size	absdiff_ternary, .-absdiff_ternary
	.p2align 4
	.globl	relu_ternary
	.type	relu_ternary, @function
relu_ternary:
.LFB1:
	.cfi_startproc
	endbr64
	testq	%rdx, %rdx
	je	.L12
	leaq	(%rdi,%rdx,4), %rsi
	xorl	%edx, %edx
	.p2align 5
	.p2align 4
	.p2align 3
.L11:
	movslq	(%rdi), %rax
	xorl	%ecx, %ecx
	testl	%eax, %eax
	cmovs	%rcx, %rax
	addq	$4, %rdi
	addq	%rax, %rdx
	cmpq	%rdi, %rsi
	jne	.L11
	movq	%rdx, %rax
	ret
	.p2align 4,,10
	.p2align 3
.L12:
	xorl	%edx, %edx
	movq	%rdx, %rax
	ret
	.cfi_endproc
.LFE1:
	.size	relu_ternary, .-relu_ternary
	.p2align 4
	.globl	max_ternary
	.type	max_ternary, @function
max_ternary:
.LFB2:
	.cfi_startproc
	endbr64
	movq	%rdi, %r8
	movq	%rsi, %r9
	movq	%rdx, %rdi
	testq	%rdx, %rdx
	je	.L17
	xorl	%edx, %edx
	xorl	%esi, %esi
	.p2align 5
	.p2align 4
	.p2align 3
.L16:
	movslq	(%r9,%rdx,4), %rax
	movslq	(%r8,%rdx,4), %rcx
	cmpl	%ecx, %eax
	cmovl	%rcx, %rax
	addq	$1, %rdx
	addq	%rax, %rsi
	cmpq	%rdx, %rdi
	jne	.L16
	movq	%rsi, %rax
	ret
	.p2align 4,,10
	.p2align 3
.L17:
	xorl	%esi, %esi
	movq	%rsi, %rax
	ret
	.cfi_endproc
.LFE2:
	.size	max_ternary, .-max_ternary
	.p2align 4
	.globl	absdiff_mask
	.type	absdiff_mask, @function
absdiff_mask:
.LFB3:
	.cfi_startproc
	endbr64
	movq	%rdi, %r8
	movq	%rsi, %r9
	movq	%rdx, %rdi
	testq	%rdx, %rdx
	je	.L22
	xorl	%edx, %edx
	xorl	%esi, %esi
	.p2align 5
	.p2align 4
	.p2align 3
.L21:
	movl	(%r8,%rdx,4), %eax
	subl	(%r9,%rdx,4), %eax
	addq	$1, %rdx
	movl	%eax, %ecx
	sarl	$31, %ecx
	xorl	%ecx, %eax
	subl	%ecx, %eax
	cltq
	addq	%rax, %rsi
	cmpq	%rdx, %rdi
	jne	.L21
	movq	%rsi, %rax
	ret
	.p2align 4,,10
	.p2align 3
.L22:
	xorl	%esi, %esi
	movq	%rsi, %rax
	ret
	.cfi_endproc
.LFE3:
	.size	absdiff_mask, .-absdiff_mask
	.p2align 4
	.globl	relu_mask
	.type	relu_mask, @function
relu_mask:
.LFB4:
	.cfi_startproc
	endbr64
	testq	%rdx, %rdx
	je	.L27
	leaq	(%rdi,%rdx,4), %rsi
	xorl	%ecx, %ecx
	.p2align 5
	.p2align 4
	.p2align 3
.L26:
	movl	(%rdi), %edx
	addq	$4, %rdi
	movl	%edx, %eax
	sarl	$31, %eax
	notl	%eax
	andl	%edx, %eax
	cltq
	addq	%rax, %rcx
	cmpq	%rdi, %rsi
	jne	.L26
	movq	%rcx, %rax
	ret
	.p2align 4,,10
	.p2align 3
.L27:
	xorl	%ecx, %ecx
	movq	%rcx, %rax
	ret
	.cfi_endproc
.LFE4:
	.size	relu_mask, .-relu_mask
	.p2align 4
	.globl	max_mask
	.type	max_mask, @function
max_mask:
.LFB5:
	.cfi_startproc
	endbr64
	movq	%rdi, %r9
	movq	%rsi, %r10
	movq	%rdx, %r8
	testq	%rdx, %rdx
	je	.L32
	xorl	%edx, %edx
	xorl	%edi, %edi
	.p2align 6
	.p2align 4
	.p2align 3
.L31:
	movl	(%r9,%rdx,4), %eax
	movl	%eax, %esi
	subl	(%r10,%rdx,4), %esi
	addq	$1, %rdx
	movl	%esi, %ecx
	sarl	$31, %ecx
	andl	%esi, %ecx
	subl	%ecx, %eax
	cltq
	addq	%rax, %rdi
	cmpq	%rdx, %r8
	jne	.L31
	movq	%rdi, %rax
	ret
	.p2align 4,,10
	.p2align 3
.L32:
	xorl	%edi, %edi
	movq	%rdi, %rax
	ret
	.cfi_endproc
.LFE5:
	.size	max_mask, .-max_mask
	.p2align 4
	.globl	add_branchy
	.type	add_branchy, @function
add_branchy:
.LFB6:
	.cfi_startproc
	endbr64
	testq	%rdi, %rdi
	je	.L34
	testl	%esi, %esi
	jle	.L34
	addl	%esi, (%rdi)
.L34:
	ret
	.cfi_endproc
.LFE6:
	.size	add_branchy, .-add_branchy
	.p2align 4
	.globl	add_goto
	.type	add_goto, @function
add_goto:
.LFB7:
	.cfi_startproc
	endbr64
	testl	%esi, %esi
	jle	.L42
	testq	%rdi, %rdi
	je	.L42
	addl	%esi, (%rdi)
.L43:
.L42:
	ret
	.cfi_endproc
.LFE7:
	.size	add_goto, .-add_goto
	.p2align 4
	.globl	add_branchless
	.type	add_branchless, @function
add_branchless:
.LFB8:
	.cfi_startproc
	endbr64
	testq	%rdi, %rdi
	je	.L44
	movl	%esi, %eax
	sarl	$31, %eax
	notl	%eax
	andl	%esi, %eax
	addl	%eax, (%rdi)
.L44:
	ret
	.cfi_endproc
.LFE8:
	.size	add_branchless, .-add_branchless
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
