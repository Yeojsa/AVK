	.file	"main.c"
	.intel_syntax noprefix
	.text
	.p2align 4
	.globl	"calc"
	.def	"calc";	.scl	2;	.type	32;	.endef
	.seh_proc	"calc"
"calc":
	.seh_endprologue
	mulss	xmm0, xmm1
	addss	xmm0, xmm2
	ret
	.seh_endproc
	.section .rdata,"dr"
.LC3:
	.ascii "a = %.9g\12\0"
.LC4:
	.ascii "b = %.9g\12\0"
.LC5:
	.ascii "c = %.9g\12\0"
.LC6:
	.ascii "r = %.9g (hex = 0x%08x)\12\0"
	.section	.text.startup,"x"
	.p2align 4
	.globl	"main"
	.def	"main";	.scl	2;	.type	32;	.endef
	.seh_proc	"main"
"main":
	sub	rsp, 72
	.seh_stackalloc	72
	.seh_endprologue
	call	"__main"
	mov	DWORD PTR 52[rsp], 0x3f800001
	lea	rcx, .LC3[rip]
	mov	DWORD PTR 56[rsp], 0x3f7ffffe
	mov	DWORD PTR 60[rsp], 0xbf800000
	movss	xmm2, DWORD PTR 60[rsp]
	movss	xmm1, DWORD PTR 56[rsp]
	movss	xmm0, DWORD PTR 52[rsp]
	call	"calc"
	pxor	xmm1, xmm1
	cvtss2sd	xmm1, DWORD PTR 52[rsp]
	movq	rdx, xmm1
	movss	DWORD PTR 44[rsp], xmm0
	call	"printf"
	pxor	xmm1, xmm1
	lea	rcx, .LC4[rip]
	cvtss2sd	xmm1, DWORD PTR 56[rsp]
	movq	rdx, xmm1
	call	"printf"
	pxor	xmm1, xmm1
	lea	rcx, .LC5[rip]
	cvtss2sd	xmm1, DWORD PTR 60[rsp]
	movq	rdx, xmm1
	call	"printf"
	mov	r8d, DWORD PTR 44[rsp]
	pxor	xmm1, xmm1
	lea	rcx, .LC6[rip]
	movd	xmm3, r8d
	cvtss2sd	xmm1, xmm3
	movq	rdx, xmm1
	call	"printf"
	xor	eax, eax
	add	rsp, 72
	ret
	.seh_endproc
	.def	"__main";	.scl	2;	.type	32;	.endef
	.ident	"GCC: (MinGW-W64 x86_64-ucrt-posix-seh, built by Brecht Sanders, r3) 16.2.0"
	.def	"printf";	.scl	2;	.type	32;	.endef
