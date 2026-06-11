.data
print_fmt: .string "%ld \n"

.text

.globl main
main:
 pushq %rbp
 movq %rsp, %rbp
 subq $32, %rsp
 movq $1, %rax
 movq %rax, -8(%rbp)
 movq $0, %rax
 movq %rax, -24(%rbp)
dowhile_0:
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
 movq $1, %rax
 movq %rax, -16(%rbp)
while_2:
 movq -16(%rbp), %rax
 pushq %rax
 movq $3, %rax
 movq %rax, %rcx
 popq %rax
 cmpq %rcx, %rax
 movq $0, %rax
 setle %al
 movzbq %al, %rax
 cmpq $0, %rax
 je endwhile_2
 movq -24(%rbp), %rax
 pushq %rax
 movq -16(%rbp), %rax
 pushq %rax
 movq $5, %rax
 movq %rax, %rcx
 popq %rax
 imulq %rcx, %rax
 movq %rax, %rcx
 popq %rax
 addq %rcx, %rax
 movq %rax, -24(%rbp)
 movq -16(%rbp), %rax
 pushq %rax
 movq $1, %rax
 movq %rax, %rcx
 popq %rax
 addq %rcx, %rax
 movq %rax, -16(%rbp)
 jmp while_2
endwhile_2:
 jmp endswitch_1
 jmp endswitch_1
case_1_2:
 movq -24(%rbp), %rax
 pushq %rax
 movq $20, %rax
 movq %rax, %rcx
 popq %rax
 addq %rcx, %rax
 movq %rax, -24(%rbp)
 jmp endswitch_1
 jmp endswitch_1
case_1_3:
 movq -24(%rbp), %rax
 pushq %rax
 movq $30, %rax
 movq %rax, %rcx
 popq %rax
 addq %rcx, %rax
 movq %rax, -24(%rbp)
 jmp endswitch_1
 jmp endswitch_1
default_1:
 movq -24(%rbp), %rax
 pushq %rax
 movq $99, %rax
 movq %rax, %rcx
 popq %rax
 addq %rcx, %rax
 movq %rax, -24(%rbp)
endswitch_1:
 movq -8(%rbp), %rax
 pushq %rax
 movq $1, %rax
 movq %rax, %rcx
 popq %rax
 addq %rcx, %rax
 movq %rax, -8(%rbp)
 movq -8(%rbp), %rax
 pushq %rax
 movq $4, %rax
 movq %rax, %rcx
 popq %rax
 cmpq %rcx, %rax
 movq $0, %rax
 setle %al
 movzbq %al, %rax
 cmpq $0, %rax
 jne dowhile_0
endwhile_0:
 movq -24(%rbp), %rax
 movq %rax, %rsi
 leaq print_fmt(%rip), %rdi
 movq $0, %rax
 call printf@PLT
 movq -24(%rbp), %rax
 movq %rax, -32(%rbp)
while_3:
 movq -32(%rbp), %rax
 pushq %rax
 movq $50, %rax
 movq %rax, %rcx
 popq %rax
 cmpq %rcx, %rax
 movq $0, %rax
 setg %al
 movzbq %al, %rax
 cmpq $0, %rax
 je endwhile_3
 movq -32(%rbp), %rax
 pushq %rax
 movq $100, %rax
 movq %rax, %rcx
 popq %rax
 cmpq %rcx, %rax
 movq $0, %rax
 setg %al
 movzbq %al, %rax
 cmpq $0, %rax
 je else_4
 movq -32(%rbp), %rax
 pushq %rax
 movq $2, %rax
 movq %rax, %rcx
 popq %rax
 cqto
 idivq %rcx
 movq %rax, -32(%rbp)
 movq -32(%rbp), %rax
 movq %rax, %rsi
 leaq print_fmt(%rip), %rdi
 movq $0, %rax
 call printf@PLT
 jmp endif_4
else_4:
 movq -32(%rbp), %rax
 pushq %rax
 movq $15, %rax
 movq %rax, %rcx
 popq %rax
 subq %rcx, %rax
 movq %rax, -32(%rbp)
 movq -32(%rbp), %rax
 movq %rax, %rsi
 leaq print_fmt(%rip), %rdi
 movq $0, %rax
 call printf@PLT
endif_4:
 jmp while_3
endwhile_3:
 movq $0, %rax
 jmp .end_main
.end_main:
 leave
 ret

.section .note.GNU-stack,"",@progbits
