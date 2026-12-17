# Number guessing game in x86-64 assembly (AT&T syntax).

# Declare external libraries
.extern printf
.extern scanf
.extern srand 
.extern rand

.section .data
.align 4  
    # Initialize all variables
    user_string:    .space 255,0x0  
    seed:           .long 0         # The seed for the random
    N:              .long 10        # The range limit 
    M:              .long 5         # The number of attempts 
    random_number:  .long 0         # The generated random number
    victories:      .long 0         # Count the number of rounds won
    is_easy:        .long 0         # Easy mode flag
    guess:          .long 0         # Store the user's guess


.section .rodata
    # Print formats
    format_seed:      .string "Enter configuration seed: "
    format_scanf_s:   .string "%255s"
    format_scanf_d:   .string "%d"
    format_scanf_yn:  .string "%3s"
    format_easy:      .string "Would you like to play in easy mode? (y/n) "
    format_guess:     .string "What is your guess? "
    format_above:     .string "Your guess was above the actual number ...\n"
    format_below:     .string "Your guess was below the actual number ...\n"
    format_incorrect: .string "Incorrect. "
    format_double:    .string "Double or nothing! Would you like to continue to another round? (y/n) "
    format_won:       .string "Congratz! You won %d rounds!\n"
    format_lost:      .string "\nGame over, you lost :(. The correct answer was %d"


.section .text
    # Declare the main
    .globl main
    .type main, @function 

main:
    # Set up 
    pushq %rbp                  
    movq %rsp, %rbp             

    # Print the user to enter a seed
    movl $format_seed, %edi     # Load the address of the format_seed into %edi
    xorq %rax, %rax             # Clear %rax 
    call printf                 # Call printf to display

    # Read the seed number from the user
    movl $format_scanf_d, %edi  # Load the format scanf(%d) into %edi
    leal seed(%rip), %esi       # Load the address of seed into %esi
    xorq %rax, %rax             # Clear %rax
    call scanf                  # Call scanf to read the value into seed

    # Set the seed for the random number generator
    movl seed(%rip), %edi       # Load the seed value into %edi 
    call srand                  # Call srand to initialize the random number generator

    # Generate a random number within the range [1, N]
    call rand                   
    movl N(%rip), %ecx          # Load the value of N into %ecx
    xorl %edx, %edx             # Clear %edx 
    divl %ecx                   # Divide %eax by N
    movl %edx, random_number(%rip) # Store rand() % N in random_number
    incl random_number          # Increment to make the range [1, N]

    # Ask the user if they want to play in easy mode
    movq $format_easy, %rdi     # Load the address of format_easy into %rdi
    xorq %rax, %rax             # Clear %rax
    call printf                 # Call printf to display 

    # Read the user's response
    movq $format_scanf_yn, %rdi # Bounded format: is_easy holds 4 bytes
    leaq is_easy(%rip), %rsi    # Load the address of is_easy into %rsi
    xorq %rax, %rax             # Clear %rax
    call scanf                  # Call scanf to read into is_easy

game:
    # Print the user to guess the number
    movq $format_guess, %rdi    # Load the address of format_guess into %rdi
    xorq %rax, %rax             # Clear %rax
    call printf                 # Call printf to display 

    # Read the user's guess
    movq $format_scanf_d, %rdi  # Load the format string for integer input ("%d") into %rdi
    leaq guess(%rip), %rsi      # Load the address of `guess` into %rsi
    xorq %rax, %rax             # Clear %rax
    call scanf                  # Call scanf to read the guess into guess

    # Compare the guess with the random number
    movl guess(%rip), %eax      # Load the value of guess into %eax
    cmp random_number, %eax     # Compare random_number with `guess`
    jne incorrect_guess              # If not equal, jump to incorrect_guess

correct:
    incl victories              # Increment the victories count
    jmp double_or_nothing       # Jump to double_or_nothing section

incorrect_guess:
    decl M                      # Decrement the number of remaining attempts
    movq $format_incorrect, %rdi # Load the incorrect message into %rdi
    xorq %rax, %rax             # Clear %rax
    call printf                 # Display the incorrect message

next_round:
    cmpl $0, M(%rip)           # Compare M with 0
    je lost_game               # If no attempts are left, jump to lost_game

    cmpl $'y', is_easy         # Compare is_easy with 'y' 
    je easy_mode               # If is_easy is 'y', jump to easy_mode
    jmp game                   # Otherwise, jump back to game to continue 

easy_mode:
    movl guess(%rip), %eax      # Load the user's guess into %eax
    cmp %eax, random_number(%rip) # Compare random_number with the user's guess
    jg print_below              # If random_number > `guess`, jump to `print_below`

print_above:
    movq $format_above, %rdi    # Load the above message into %rdi
    xorq %rax, %rax             # Clear %rax
    call printf                 # Print the above message
    jmp game                    # Jump back to game to continue

print_below:
    movq $format_below, %rdi    # Load the below message into %rdi
    xorq %rax, %rax             # Clear %rax
    call printf                 # Print the below message
    jmp game                    # Jump back to game to continue

double_or_nothing:
    movq $format_double, %rdi   # Load the "double or nothing" into %rdi
    xorq %rax, %rax             # Clear %rax
    call printf                 # Display the "double or nothing" message

    movq $format_scanf_s, %rdi  # Load the scanf format(%s) into %rdi
    leaq user_string(%rip), %rsi # Load the address of user_string into %rsi
    xorq %rax, %rax             # Clear %rax
    call scanf                  # Read the user's response into user_string

    cmpl $'y', user_string      # Compare the user's response with 'y' 
    je continue_game_double     # If yes, jump to continue_game_double

    movq $format_won, %rdi      # Load the format_won into %rdi
    movl victories(%rip), %esi  # Load the victories count into %esi 
    xorq %rax, %rax             # Clear %rax
    call printf                 # Display the message
    jmp end_game                # Jump to end_game

continue_game_double:
    movl $5, M                  # Reset the number of attempts M to 5
    shll $1, N                  # Double the range N
    shll $1, seed               # Double the seed value

    # Seed the random number generator
    movl seed(%rip), %edi       # Load the updated seed value into %edi
    call srand                  # Call srand with the new seed

    # Generate a new random number within the doubled range [1, N]
    call rand                   
    movl N(%rip), %ecx          
    xorl %edx, %edx             
    divl %ecx                   
    movl %edx, random_number(%rip) 
    incl random_number          
    jmp game                   

lost_game:
    movq $format_lost, %rdi     # Load the format_lost into %rdi
    movl random_number(%rip), %esi # Load the correct answer into %esi 
    xorq %rax, %rax             # Clear %rax
    call printf                 # Display the message

end_game:
    # Restore 
    movq %rbp, %rsp             
    popq %rbp                   
    ret                         # Return from main
