# Functions on length-prefixed (Pascal-style) strings.

.extern printf                # External function: printf

.section .rodata              # Read-only data section
    print_invalid1: .string "invalid input!\n"        # Error message for invalid input
    print_invalid2: .string "cannot concatenate strings!\n" # Error message for string concatenation failure
    print_s: .string "string: %s\n"                  # Format for printing a string

.section .text                # Code section

    .globl pstrlen            # Global declaration for pstrlen function
    .type pstrlen, @function  # Specify type as function
pstrlen:
    pushq %rbp                # Save base pointer on the stack
    movq %rsp, %rbp           # Update base pointer to current stack pointer

    movb (%rdi), %al          # Load the first byte of the string (length) into %al
    movzb %al, %rax           # Zero-extend %al into %rax to store the length

    movq %rbp, %rsp           # Restore the stack pointer
    popq %rbp                 # Restore the base pointer
    ret                       # Return from the function

.globl swapCase               # Global declaration for swapCase function
.type swapCase, @function     # Specify type as function
swapCase:
    pushq %rbp                # Save base pointer on the stack
    movq %rsp, %rbp           # Update base pointer to current stack pointer

    inc %rdi                  # Move pointer past the length byte of the string
    movq %rdi, %rcx           # Save pointer for later use

    loop:
        movb (%rdi), %al      # Load the current character into %al
        cmp $0, %al           # Check for null terminator
        je return1            # If null terminator, exit loop

        check_lower:
        cmpb $'a', %al        # Compare if character is >= 'a'
        jl check_upper        # If less, jump to check_upper
        cmpb $'z', %al        # Compare if character is <= 'z'
        jg skip               # If greater, skip
        andb $0xDF, %al       # Convert to uppercase
        movb %al, (%rdi)      # Store converted character back
        jmp skip              # Skip to next character

        check_upper:
        cmpb $'A', %al        # Compare if character is >= 'A'
        jl skip               # If less, skip
        cmpb $'Z', %al        # Compare if character is <= 'Z'
        jg skip               # If greater, skip
        orb $0x20, %al        # Convert to lowercase
        movb %al, (%rdi)      # Store converted character back

        skip:
        inc %rdi              # Move to the next character
        jmp loop              # Repeat the loop

    return1:
    movq %rcx, %rax           # Store the modified string pointer in %rax
    movq %rbp, %rsp           # Restore the stack pointer
    popq %rbp                 # Restore the base pointer
    ret                       # Return from the function

.globl pstrijcpy              # Global declaration for pstrijcpy function
.type pstrijcpy, @function    # Specify type as function
pstrijcpy:
    pushq %rbp                # Save base pointer on the stack
    movq %rsp, %rbp           # Update base pointer to current stack pointer
    pushq %rbx                # Save callee-saved register
    subq $8, %rsp             # Keep 16-byte alignment

    movq %rdi, %rax           # Save pointer to str1 in %rax
    movq %rax, %r9            # Backup str1 pointer in %r9

    movb (%rdi), %al          # Load length of str1 into %al
    movb (%rsi), %bl          # Load length of str2 into %bl

    cmpb %dl, %cl             # Compare j with i
    jb invalid1               # If j < i, jump to error

    cmpb $0, %dl              # Check if i < 0
    jb invalid1               # If i < 0, jump to error

    cmpb %al, %cl             # Compare j with length of str1
    jae invalid1              # If j >= length of str1, jump to error

    cmpb %bl, %cl             # Compare j with length of str2
    jae invalid1              # If j >= length of str2, jump to error

    add %rdx, %rsi            # Advance str2 pointer by i
    add %rdx, %rdi            # Advance str1 pointer by i

    copy_loop:
        inc %rsi              # Increment str2 pointer to skip length byte
        inc %rdi              # Increment str1 pointer

        movb (%rsi), %al      # Load byte from str2 into %al
        movb %al, (%rdi)      # Copy byte to str1
        incb %dl              # Increment i

        cmpb %dl, %cl         # Check if i <= j
        jl return2            # If i > j, return
        jmp copy_loop         # Otherwise, repeat loop

    invalid1:
        mov $print_invalid1, %rdi # Load error message address
        xor %rax, %rax        # Clear %rax for printf
        call printf           # Print error message

    return2:
        movq -8(%rbp), %rbx   # Restore callee-saved register
        movq %r9, %rax        # Restore original str1 pointer to %rax
        movq %rbp, %rsp       # Restore the stack pointer
        popq %rbp             # Restore the base pointer
        ret                   # Return from the function

.globl pstrcat               # Global declaration for pstrcat function
.type pstrcat, @function     # Specify type as function
pstrcat:
    pushq %rbp               # Save base pointer on the stack
    movq %rsp, %rbp          # Update base pointer to current stack pointer
    pushq %rbx               # Save callee-saved registers
    pushq %r12

    pushq %rdi               # Save destination pointer
    pushq %rsi               # Save source pointer

    movq %rdi, %r12          # Backup destination pointer
    movq $0, %rax            # Clear %rax

    xor %al, %al             # Clear %al
    xor %bl, %bl             # Clear %bl

    movb (%rdi), %al         # Load length of destination string into %al
    movzbl %al, %ecx         # Zero-extend to %ecx
    movb (%rsi), %bl         # Load length of source string into %bl
    movzbl %bl, %edx         # Zero-extend to %edx
    addl %edx, %ecx          # Add lengths
    cmp $254, %ecx           # Check if combined length exceeds 254

    ja invalid2              # If it does, jump to error

    movq %rdi, %rax          # Copy destination pointer to %rax
    movl %edx, %r9d          # Copy source length to %r9d
    movl %ecx, %r8d          # Copy total length to %r8d
    xor %r9, %r9             # Clear %r9
    movb (%rdi), %r9b        # Load destination length into %r9b
    movb %r8b, (%rdi)        # Update destination length
    addq %r9, %rdi           # Advance destination pointer to end of string

    incq %rdi                # Increment to skip length byte
    incq %rsi                # Increment to skip length byte

    append_loop:
        cmp $0, %bl          # Check if source length is zero
        je terminate         # If yes, finish appending

        movb (%rsi), %al     # Load byte from source string into %al
        movb %al, (%rdi)     # Append byte to destination string

        dec %bl              # Decrement source length
        inc %rdi             # Advance destination pointer
        inc %rsi             # Advance source pointer
        jmp append_loop      # Repeat appending

    terminate:
        movb $0, (%rdi)      # Null-terminate the result
        jmp return3

    invalid2:
        mov $print_invalid2, %rdi # Load error message address
        xor %rax, %rax       # Clear %rax for printf
        call printf          # Print error message

    return3:
        movq -8(%rbp), %rbx  # Restore callee-saved registers
        movq -16(%rbp), %r12
        movq %r12, %rax      # Restore original destination pointer to %rax
        movq %rbp, %rsp      # Restore the stack pointer
        popq %rbp            # Restore the base pointer
        ret                  # Return from the function
