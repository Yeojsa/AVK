	.file	"funcs_e.c"
	.text
	.p2align 4
	.type	op0, @function
op0:
.LFB0:
	.cfi_startproc
	endbr64
	leal	1(%rdi,%rdi,2), %eax
	ret
	.cfi_endproc
.LFE0:
	.size	op0, .-op0
	.p2align 4
	.type	op1, @function
op1:
.LFB1:
	.cfi_startproc
	endbr64
	movl	%edi, %eax
	xorl	$1515870810, %eax
	ret
	.cfi_endproc
.LFE1:
	.size	op1, .-op1
	.p2align 4
	.type	op2, @function
op2:
.LFB2:
	.cfi_startproc
	endbr64
	leal	-7(,%rdi,4), %eax
	ret
	.cfi_endproc
.LFE2:
	.size	op2, .-op2
	.p2align 4
	.type	op3, @function
op3:
.LFB3:
	.cfi_startproc
	endbr64
	leal	13(%rdi), %eax
	ret
	.cfi_endproc
.LFE3:
	.size	op3, .-op3
	.p2align 4
	.type	op4, @function
op4:
.LFB4:
	.cfi_startproc
	endbr64
	movl	%edi, %eax
	shrl	%eax
	xorl	%edi, %eax
	ret
	.cfi_endproc
.LFE4:
	.size	op4, .-op4
	.p2align 4
	.type	op5, @function
op5:
.LFB5:
	.cfi_startproc
	endbr64
	leal	-3(%rdi,%rdi,4), %eax
	ret
	.cfi_endproc
.LFE5:
	.size	op5, .-op5
	.p2align 4
	.type	op6, @function
op6:
.LFB6:
	.cfi_startproc
	endbr64
	movl	$-12, %eax
	subl	%edi, %eax
	ret
	.cfi_endproc
.LFE6:
	.size	op6, .-op6
	.p2align 4
	.type	op7, @function
op7:
.LFB7:
	.cfi_startproc
	endbr64
	leal	0(,%rdi,8), %eax
	subl	%edi, %eax
	xorl	$19, %eax
	ret
	.cfi_endproc
.LFE7:
	.size	op7, .-op7
	.section	.text.unlikely,"ax",@progbits
	.globl	rare_error_handler
	.type	rare_error_handler, @function
rare_error_handler:
.LFB9:
	.cfi_startproc
	endbr64
	movl	%edi, %eax
	xorl	$-559038737, %eax
	ret
	.cfi_endproc
.LFE9:
	.size	rare_error_handler, .-rare_error_handler
.LCOLDB0:
	.text
.LHOTB0:
	.p2align 4
	.globl	run_switch
	.type	run_switch, @function
run_switch:
.LFB10:
	.cfi_startproc
	endbr64
	testq	%rsi, %rsi
	je	.L25
	movq	%rdi, %rdx
	addq	%rdi, %rsi
	leaq	.L15(%rip), %rcx
	movl	$1, %edi
	.p2align 4
	.p2align 3
.L24:
	cmpb	$7, (%rdx)
	ja	.L13
	movzbl	(%rdx), %eax
	movslq	(%rcx,%rax,4), %rax
	addq	%rcx, %rax
	notrack jmp	*%rax
	.section	.rodata
	.align 4
	.align 4
.L15:
	.long	.L22-.L15
	.long	.L21-.L15
	.long	.L20-.L15
	.long	.L19-.L15
	.long	.L18-.L15
	.long	.L17-.L15
	.long	.L16-.L15
	.long	.L14-.L15
	.text
	.p2align 4,,10
	.p2align 3
.L16:
	movl	$-12, %eax
	subl	%edi, %eax
	movl	%eax, %edi
	.p2align 4
	.p2align 3
.L23:
	addq	$1, %rdx
	cmpq	%rsi, %rdx
	jne	.L24
	movl	%edi, %eax
	ret
	.p2align 4,,10
	.p2align 3
.L17:
	leal	-3(%rdi,%rdi,4), %edi
	jmp	.L23
	.p2align 4,,10
	.p2align 3
.L18:
	movl	%edi, %eax
	shrl	%eax
	xorl	%eax, %edi
	jmp	.L23
	.p2align 4,,10
	.p2align 3
.L19:
	addl	$13, %edi
	jmp	.L23
	.p2align 4,,10
	.p2align 3
.L20:
	leal	-7(,%rdi,4), %edi
	jmp	.L23
	.p2align 4,,10
	.p2align 3
.L21:
	xorl	$1515870810, %edi
	jmp	.L23
	.p2align 4,,10
	.p2align 3
.L22:
	leal	1(%rdi,%rdi,2), %edi
	jmp	.L23
	.p2align 4,,10
	.p2align 3
.L14:
	leal	0(,%rdi,8), %eax
	subl	%edi, %eax
	xorl	$19, %eax
	movl	%eax, %edi
	jmp	.L23
	.p2align 4,,10
	.p2align 3
.L25:
	movl	$1, %edi
	movl	%edi, %eax
	ret
	.cfi_endproc
	.section	.text.unlikely
	.cfi_startproc
	.type	run_switch.cold, @function
run_switch.cold:
.LFSB10:
.L13:
	call	rare_error_handler
	movl	%eax, %edi
	jmp	.L23
	.cfi_endproc
.LFE10:
	.text
	.size	run_switch, .-run_switch
	.section	.text.unlikely
	.size	run_switch.cold, .-run_switch.cold
.LCOLDE0:
	.text
.LHOTE0:
	.p2align 4
	.globl	run_fptr
	.type	run_fptr, @function
run_fptr:
.LFB11:
	.cfi_startproc
	endbr64
	testq	%rsi, %rsi
	je	.L30
	pushq	%r12
	.cfi_def_cfa_offset 16
	.cfi_offset 12, -16
	leaq	fn_table(%rip), %r12
	pushq	%rbp
	.cfi_def_cfa_offset 24
	.cfi_offset 6, -24
	leaq	(%rdi,%rsi), %rbp
	pushq	%rbx
	.cfi_def_cfa_offset 32
	.cfi_offset 3, -32
	movq	%rdi, %rbx
	movl	$1, %edi
	.p2align 4
	.p2align 3
.L29:
	movzbl	(%rbx), %eax
	addq	$1, %rbx
	call	*(%r12,%rax,8)
	movl	%eax, %edi
	cmpq	%rbp, %rbx
	jne	.L29
	popq	%rbx
	.cfi_def_cfa_offset 24
	popq	%rbp
	.cfi_def_cfa_offset 16
	popq	%r12
	.cfi_def_cfa_offset 8
	ret
	.p2align 4,,10
	.p2align 3
.L30:
	.cfi_restore 3
	.cfi_restore 6
	.cfi_restore 12
	movl	$1, %eax
	ret
	.cfi_endproc
.LFE11:
	.size	run_fptr, .-run_fptr
	.p2align 4
	.globl	run_direct_noinline
	.type	run_direct_noinline, @function
run_direct_noinline:
.LFB12:
	.cfi_startproc
	endbr64
	testq	%rsi, %rsi
	je	.L39
	xorl	%edx, %edx
	movl	$1, %edi
	.p2align 4
	.p2align 3
.L38:
	call	op0
	addq	$1, %rdx
	movl	%eax, %edi
	cmpq	%rdx, %rsi
	jne	.L38
	movl	%edi, %eax
	ret
	.p2align 4,,10
	.p2align 3
.L39:
	movl	$1, %edi
	movl	%edi, %eax
	ret
	.cfi_endproc
.LFE12:
	.size	run_direct_noinline, .-run_direct_noinline
	.p2align 4
	.globl	run_direct_inline
	.type	run_direct_inline, @function
run_direct_inline:
.LFB13:
	.cfi_startproc
	endbr64
	testq	%rsi, %rsi
	je	.L44
	xorl	%edx, %edx
	movl	$1, %eax
	.p2align 4
	.p2align 4
	.p2align 3
.L43:
	addq	$1, %rdx
	leal	1(%rax,%rax,2), %eax
	cmpq	%rdx, %rsi
	jne	.L43
	ret
	.p2align 4,,10
	.p2align 3
.L44:
	movl	$1, %eax
	ret
	.cfi_endproc
.LFE13:
	.size	run_direct_inline, .-run_direct_inline
	.section	.data.rel.ro.local,"aw"
	.align 32
	.type	fn_table, @object
	.size	fn_table, 64
fn_table:
	.quad	op0
	.quad	op1
	.quad	op2
	.quad	op3
	.quad	op4
	.quad	op5
	.quad	op6
	.quad	op7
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
