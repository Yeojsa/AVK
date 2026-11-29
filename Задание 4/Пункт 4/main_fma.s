	.file	"main.c"
	.intel_syntax noprefix
	.text
	.p2align 4
	.globl	"calc"
	.def	"calc";	.scl	2;	.type	32;	.endef
	.seh_proc	"calc"
"calc":
	.seh_endprologue
	vfmadd132ss	xmm0, xmm2, xmm1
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
	sub	rsp, 88
	.seh_stackalloc	88
	vmovaps	XMMWORD PTR 64[rsp], xmm6
	.seh_savexmm	xmm6, 64
	.seh_endprologue
	vxorps	xmm6, xmm6, xmm6
	call	"__main"
	mov	DWORD PTR 52[rsp], 0x3f800001
	lea	rcx, .LC3[rip]
	mov	DWORD PTR 56[rsp], 0x3f7ffffe
	mov	DWORD PTR 60[rsp], 0xbf800000
	vmovss	xmm2, DWORD PTR 60[rsp]
	vmovss	xmm1, DWORD PTR 56[rsp]
	vmovss	xmm0, DWORD PTR 52[rsp]
	call	"calc"
	vcvtss2sd	xmm1, xmm6, DWORD PTR 52[rsp]
	vmovq	rdx, xmm1
	vmovss	DWORD PTR 44[rsp], xmm0
	vzeroupper
	call	"printf"
	lea	rcx, .LC4[rip]
	vcvtss2sd	xmm1, xmm6, DWORD PTR 56[rsp]
	vmovq	rdx, xmm1
	call	"printf"
	lea	rcx, .LC5[rip]
	vcvtss2sd	xmm6, xmm6, DWORD PTR 60[rsp]
	vmovq	rdx, xmm6
	vmovapd	xmm1, xmm6
	call	"printf"
	mov	r8d, DWORD PTR 44[rsp]
	lea	rcx, .LC6[rip]
	vmovd	xmm3, r8d
	vcvtss2sd	xmm1, xmm3, xmm3
	vmovq	rdx, xmm1
	call	"printf"
	nop
	vmovaps	xmm6, XMMWORD PTR 64[rsp]
	xor	eax, eax
	add	rsp, 88
	ret
	.seh_endproc
	.def	"__main";	.scl	2;	.type	32;	.endef
	.ident	"GCC: (MinGW-W64 x86_64-ucrt-posix-seh, built by Brecht Sanders, r3) 16.2.0"
	.def	"printf";	.scl	2;	.type	32;	.endef
