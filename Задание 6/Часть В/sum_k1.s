.L3:
        vaddss  (%rdi), %xmm0, %xmm0
        addq    $8, %rdi
        vaddss  -4(%rdi), %xmm0, %xmm0
        cmpq    %rax, %rdi
        jne     .L3
