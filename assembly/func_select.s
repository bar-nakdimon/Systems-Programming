# Jump selector that dispatches to the pstring functions.

.extern pstrlen              # External function declaration for pstrlen
.extern swapCase             # External function declaration for swapCase
.extern pstrijcpy            # External function declaration for pstrijcpy
.extern pstrcat              # External function declaration for pstrcat
.extern printf               # External function declaration for printf

.section .rodata             # Read-only data section
    print_invalid:           .string "invalid option!\n"    
    print_pstrlen:           .string "first pstring length: %d, second pstring length: %d\n"
    print_swapCase:          .string "length: %d, string: %s\n"
    print_pstrijcpy:         .string "length: %d, string: %s\n"
    print_pstrcat:           .string "length: %d, string: %s\n"
    input_format:            .string "%hhu %hhu"    

.section .text                # Code section

    .globl run_func           # Declare the run_func symbol globally
    .type run_func, @function  # Declare run_func as a function
run_func:
    pushq %rbp                # Save the base pointer value
    movq %rsp, %rbp           # Set the stack pointer to the base pointer
    pushq %r12                # Save callee-saved registers
    pushq %r13
    pushq %r14
    subq $8, %rsp             # Keep 16-byte alignment
    
    # Save the values of registers %rdx and %rsi to the stack
    push %rdx
    push %rsi
    
    cmp $31,%rdi              # Compare the value in %rdi with 31
    je pstrlen_choice         # Jump to pstrlen_choice if equal (31)
    cmp $33,%rdi              # Compare the value in %rdi with 33
    je swapCase_choice        # Jump to swapCase_choice if equal (33)
    cmp $34,%rdi              # Compare the value in %rdi with 34
    je pstrijcpy_choice       # Jump to pstrijcpy_choice if equal (34)
    cmp $37,%rdi              # Compare the value in %rdi with 37
    je pstrcat_choice         # Jump to pstrcat_choice if equal (37)

    invalid_choice:           # Label for invalid choice handling
        mov $print_invalid, %rdi   # Load the address of the print_invalid string into %rdi
        xor %rax, %rax              # Clear %rax (required for printf)
        call printf                # Call printf to print the invalid message
        jmp return                 # Jump to return label to exit the function

    pstrlen_choice:            # Label for pstrlen choice
        mov %rsi, %rdi           # Move the value of %rsi (first string) into %rdi
        call pstrlen             # Call the pstrlen function (length of first string)
        mov %rax, %rsi           # Move the result (length) from %rax to %rsi

        mov %rdx, %rdi           # Move the value of %rdx (second string) into %rdi
        call pstrlen             # Call the pstrlen function (length of second string)
        mov %rax, %rdx           # Move the result (length) from %rax to %rdx

        mov $print_pstrlen, %rdi  # Load the address of the print_pstrlen string into %rdi    
        xor %rax, %rax            # Clear %rax (required for printf)
        call printf               # Call printf to print the lengths of the two strings
        jmp return                # Jump to return label to exit the function

    swapCase_choice:
        # Pop pointers for the strings (pstr1 and pstr2)
        popq %r10             # Pop pstr1 pointer into %r10
        popq %r12             # Pop pstr2 pointer into %r12

        # Call swapCase for pstr1
        movq %r10, %rdi       # Load pstr1 address into %rdi (first argument for swapCase)
        xor %rax, %rax        # Clear %rax (return value register)
        call swapCase         # Call swapCase function to swap case of pstr1
        movq %rax, %r8        # Store the result (swapped pstr1) in %r8

        # Get the length of the swapped pstr1
        movq %r10, %rdi       # Load pstr1 address into %rdi for pstrlen
        xor %rax, %rax        # Clear %rax (return value register)
        call pstrlen          # Call pstrlen to get the length of the swapped pstr1
        movq %rax, %r9        # Store the length of pstr1 in %r9

        # Print swapped pstr1 string and its length
        movq $print_swapCase, %rdi  # Load string format for printf
        movq %r9, %rsi            # Load length of pstr1 into %rsi
        movq %r8, %rdx            # Load swapped pstr1 into %rdx
        xor %rax, %rax            # Clear %rax for printf
        call printf               # Print swapped pstr1 and its length

        # Call swapCase for pstr2
        movq %r12, %rdi          # Load pstr2 address into %rdi (first argument for swapCase)
        xor %rax, %rax           # Clear %rax (return value register)
        call swapCase            # Call swapCase function to swap case of pstr2
        movq %rax, %r8           # Store the result (swapped pstr2) in %r8

        # Get the length of the swapped pstr2
        movq %r12, %rdi          # Load pstr2 address into %rdi for pstrlen
        xor %rax, %rax           # Clear %rax (return value register)
        call pstrlen             # Call pstrlen to get the length of the swapped pstr2
        movq %rax, %r9           # Store the length of pstr2 in %r9

        # Print swapped pstr2 string and its length
        movq $print_swapCase, %rdi  # Load string format for printf
        movq %r9, %rsi             # Load length of pstr2 into %rsi
        movq %r8, %rdx             # Load swapped pstr2 into %rdx
        xor %rax, %rax             # Clear %rax for printf
        call printf                # Print swapped pstr2 and its length

        jmp return                # Jump to return point

    pstrijcpy_choice:
    # Allocate space on the stack for two unsigned integers (i and j)
    subq $16, %rsp            # Reserve 16 bytes on the stack (2 * 8 bytes for i and j)

    # Align the stack to a 16-byte boundary (to ensure proper alignment for scanf)
    andq $-16, %rsp           # Align stack pointer to 16-byte boundary

    # Set up addresses for the scanf function
    lea (%rsp), %rsi          # Load address of i (first integer) into %rsi
    lea 8(%rsp), %rdx         # Load address of j (second integer) into %rdx

    # Call scanf to read two unsigned integers (i and j)
    movq $input_format, %rdi  # Load input format string into %rdi
    xor %rax, %rax            # Clear %rax (indicates no floating-point arguments)
    call scanf                # Call scanf to read the input

    # Load the scanned values (i and j) into registers
    movzbq (%rsp), %rdx       # Load value of i from the stack into %rdx
    movzbq 8(%rsp), %rcx      # Load value of j from the stack into %rcx

    # Clean up the stack after scanning the values
    addq $16, %rsp            # Restore stack pointer after scanning

    # Call pstrijcpy function with the correct arguments (pstr1 and pstr2)
    popq %rdi                 # Pop pstr1 address into %rdi (first argument for pstrijcpy)
    popq %rsi                 # Pop pstr2 address into %rsi (second argument for pstrijcpy)
    movq %rsi, %r12           # Save pstr2 address in %r12 for later use
    xor %rax, %rax            # Clear %rax (return value register)
    call pstrijcpy            # Call pstrijcpy function
    movq %rax, %r8            # Store result (modified pstr1) in %r8

    # Print updated pstr1 string after pstrijcpy
    movq %r8, %rdi            # Load updated pstr1 into %rdi (argument for printf)
    xor %rax, %rax            # Clear %rax for correct printf format
    call pstrlen              # Get the length of the updated pstr1
    movq %rax, %rsi           # Store length in %rsi for printf

    # Print updated pstr1 string and its length
    movq $print_pstrijcpy, %rdi # Load format string for printf
    movq %r8, %rdx            # Load updated pstr1 into %rdx
    incq %rdx                 # Increment pointer for null terminator
    xor %rax, %rax            # Clear %rax for printf
    call printf               # Print updated pstr1 and its length

    # Print updated pstr2 string after pstrijcpy
    movq %r12, %rdi           # Load pstr2 into %rdi (argument for printf)
    xor %rax, %rax            # Clear %rax for correct printf format
    call pstrlen              # Get the length of pstr2
    movq %rax, %rsi           # Store length in %rsi for printf

    # Print updated pstr2 string and its length
    movq $print_pstrijcpy, %rdi # Load format string for printf
    incq %r12                 # Increment pstr2 address for null terminator
    movq %r12, %rdx           # Load updated pstr2 into %rdx
    xor %rax, %rax            # Clear %rax for printf
    call printf               # Print updated pstr2 and its length

    jmp return                  # Jump to return point


    pstrcat_choice:
    
    # Pop pointers for pstr1 and pstr2
    popq %rdi            # First argument for pstrcat (pstr1)
    popq %rsi            # Second argument for pstrcat (pstr2)

    # Save pointers to registers for later use
    movq %rsi, %r14      # Save pstr2 pointer in %r14
    movq %rdi, %r12      # Save pstr1 pointer in %r12

    xor %rax, %rax       # Clear %rax (return value register)
    call pstrcat         # Call pstrcat function to concatenate pstr1 and pstr2
    movq %rax, %r8       # Store concatenated string in %r8 (return value of pstrcat)

    # Get the length of the concatenated string
    movq %r8, %rdi       # Load concatenated string into %rdi for pstrlen
    xor %rax, %rax       # Clear %rax (return value register)
    call pstrlen         # Call pstrlen to get the length of the concatenated string
    movq %rax, %r13      # Store the length of concatenated string in %r13

    # Print the concatenated string and its length
    movq $print_pstrcat, %rdi  # Load format string for printf
    movq %r13, %rsi            # Load length of concatenated string into %rsi
    movq %r8, %rdx             # Load concatenated string into %rdx
    incq %rdx                  # Increment pointer for null terminator
    xor %rax, %rax             # Clear %rax for printf
    call printf                # Print concatenated string and its length

    # Print the length of the original pstr2 (after concatenation)
    movq %r14, %rdi            # Load pstr2 address into %rdi for pstrlen
    xor %rax, %rax             # Clear %rax (return value register)
    call pstrlen               # Get the length of pstr2
    movq %rax, %rsi            # Store length in %rsi for printf

    # Print updated pstr2 (after concatenation)
    movq $print_pstrcat, %rdi  # Load format string for printf
    incq %r14                  # Increment pstr2 pointer for null terminator
    movq %r14, %rdx            # Load updated pstr2 into %rdx
    xor %rax, %rax             # Clear %rax for printf
    call printf                # Print updated pstr2 and its length

    jmp return         # Jump to the common exit


    return:
        movq -8(%rbp), %r12  # Restore callee-saved registers
        movq -16(%rbp), %r13
        movq -24(%rbp), %r14
        movq %rbp, %rsp      # Restore the stack pointer
        popq %rbp            # Restore the base pointer
        ret                  # Return from the function
