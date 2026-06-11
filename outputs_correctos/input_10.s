.data
print_fmt: .string "%ld \n"

.text

.globl main
main:
 pushq %rbp
 movq %rsp, %rbp
 subq $64, %rsp
 movq $1, %rax
 movq %rax, -8(%rbp)
 movq $0, %rax
 movq %rax, -56(%rbp)
while_0:
 movq -8(%rbp), %rax
 pushq %rax
 movq $3, %rax
 movq %rax, %rcx
 popq %rax
 cmpq %rcx, %rax
 movq $0, %rax
 setle %al
 movzbq %al, %rax
 cmpq $0, %rax
 je endwhile_0
 movq -8(%rbp), %rax
 movq %rax, %r10
 movq $1, %rax
 cmpq %rax, %r10
 je case_1_1
 movq $2, %rax
 cmpq %rax, %r10
 je case_1_2
 movq $3, %rax
 cmpq %rax, %r10
 je case_1_3
 jmp default_1
case_1_1:
 movq $36, %rax
 movq %rax, -16(%rbp)
 movq $15, %rax
 movq %rax, -24(%rbp)
while_2:
 movq -24(%rbp), %rax
 pushq %rax
 movq $0, %rax
 movq %rax, %rcx
 popq %rax
 cmpq %rcx, %rax
 movq $0, %rax
 setne %al
 movzbq %al, %rax
 cmpq $0, %rax
 je endwhile_2
 movq -24(%rbp), %rax
 movq %rax, -32(%rbp)
 movq -16(%rbp), %rax
 pushq %rax
 movq -16(%rbp), %rax
 pushq %rax
 movq -24(%rbp), %rax
 movq %rax, %rcx
 popq %rax
 cqto
 idivq %rcx
 pushq %rax
 movq -24(%rbp), %rax
 movq %rax, %rcx
 popq %rax
 imulq %rcx, %rax
 movq %rax, %rcx
 popq %rax
 subq %rcx, %rax
 movq %rax, -24(%rbp)
 movq -32(%rbp), %rax
 movq %rax, -16(%rbp)
 jmp while_2
endwhile_2:
 movq -16(%rbp), %rax
 movq %rax, %rsi
 leaq print_fmt(%rip), %rdi
 movq $0, %rax
 call printf@PLT
 movq -56(%rbp), %rax
 pushq %rax
 movq -16(%rbp), %rax
 movq %rax, %rcx
 popq %rax
 addq %rcx, %rax
 movq %rax, -56(%rbp)
 jmp endswitch_1
 jmp endswitch_1
case_1_2:
 movq $5, %rax
 movq %rax, -48(%rbp)
 movq $1, %rax
 movq %rax, -40(%rbp)
while_3:
 movq -48(%rbp), %rax
 pushq %rax
 movq $1, %rax
 movq %rax, %rcx
 popq %rax
 cmpq %rcx, %rax
 movq $0, %rax
 setg %al
 movzbq %al, %rax
 cmpq $0, %rax
 je endwhile_3
 movq -40(%rbp), %rax
 pushq %rax
 movq -48(%rbp), %rax
 movq %rax, %rcx
 popq %rax
 imulq %rcx, %rax
 movq %rax, -40(%rbp)
 movq -48(%rbp), %rax
 pushq %rax
 movq $1, %rax
 movq %rax, %rcx
 popq %rax
 subq %rcx, %rax
 movq %rax, -48(%rbp)
 jmp while_3
endwhile_3:
 movq -40(%rbp), %rax
 movq %rax, %rsi
 leaq print_fmt(%rip), %rdi
 movq $0, %rax
 call printf@PLT
 movq -56(%rbp), %rax
 pushq %rax
 movq -40(%rbp), %rax
 movq %rax, %rcx
 popq %rax
 addq %rcx, %rax
 movq %rax, -56(%rbp)
 jmp endswitch_1
 jmp endswitch_1
case_1_3:
 movq $4, %rax
 movq %rax, -64(%rbp)
dowhile_4:
 movq -56(%rbp), %rax
 pushq %rax
 movq -64(%rbp), %rax
 pushq %rax
 movq $10, %rax
 movq %rax, %rcx
 popq %rax
 imulq %rcx, %rax
 movq %rax, %rcx
 popq %rax
 addq %rcx, %rax
 movq %rax, -56(%rbp)
 movq -64(%rbp), %rax
 pushq %rax
 movq $1, %rax
 movq %rax, %rcx
 popq %rax
 subq %rcx, %rax
 movq %rax, -64(%rbp)
 movq -64(%rbp), %rax
 pushq %rax
 movq $0, %rax
 movq %rax, %rcx
 popq %rax
 cmpq %rcx, %rax
 movq $0, %rax
 setg %al
 movzbq %al, %rax
 cmpq $0, %rax
 jne dowhile_4
endwhile_4:
 jmp endswitch_1
 jmp endswitch_1
default_1:
 movq $0, %rax
 movq %rax, %rsi
 leaq print_fmt(%rip), %rdi
 movq $0, %rax
 call printf@PLT
endswitch_1:
 movq -8(%rbp), %rax
 pushq %rax
 movq $1, %rax
 movq %rax, %rcx
 popq %rax
 addq %rcx, %rax
 movq %rax, -8(%rbp)
 jmp while_0
endwhile_0:
 movq -56(%rbp), %rax
 movq %rax, %rsi
 leaq print_fmt(%rip), %rdi
 movq $0, %rax
 call printf@PLT
 movq $0, %rax
 jmp .end_main
.end_main:
 leave
 ret

.section .note.GNU-stack,"",@progbits
