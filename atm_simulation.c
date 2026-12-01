/* ATM Simulation (Functions, Loops, Conditionals) */

#include <stdio.h>


void clear_input_buffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

/* Displays the available ATM operations on each loop iteration. */
void display_menu(void) {
    printf("\n=== ATM Menu ===\n");
    printf("1. Check Balance\n");
    printf("2. Deposit Money\n");
    printf("3. Withdraw Money\n");
    printf("4. Exit\n");
}

/* Prints the current balance without modifying account state. */
void check_balance(double balance) {
    printf("Current balance: $%.2f\n", balance);
}

/*
 * Validates and processes a deposit.
 * Rejects non-positive amounts early by returning the original balance unchanged;
 * otherwise adds the amount and reports the updated balance.
 */
double deposit(double balance, double amount) {
    if (amount <= 0) {
        printf("Invalid amount. Please enter an amount greater than $0.00.\n");
        return balance;
    }

    balance += amount;
    printf("Successfully deposited $%.2f.\n", amount);
    printf("Updated balance: $%.2f\n", balance);
    return balance;
}

/*
 * Validates and processes a withdrawal.
 * Enforces two guardrails before modifying balance:
 *   1. Amount must be positive (> 0).
 *   2. Amount cannot exceed available funds (prevents negative balance).
 */
double withdraw(double balance, double amount) {
    if (amount <= 0) {
        printf("Invalid amount. Please enter an amount greater than $0.00.\n");
        return balance;
    }

    if (amount > balance) {
        printf("Insufficient funds. Withdrawal exceeds available balance.\n");
        printf("Available balance: $%.2f\n", balance);
        return balance;
    }

    balance -= amount;
    printf("Successfully withdrew $%.2f.\n", amount);
    printf("Updated balance: $%.2f\n", balance);
    return balance;
}

int main(void) {
    /* Demonstration account starts with a fixed initial balance. */
    double balance = 1000.00;
    int choice = 0;
    double amount = 0.0;

    printf("Welcome to the ATM Simulation!\n");
    printf("Starting demonstration account balance: $%.2f\n", balance);

    /* Main transaction loop: repeats until the user explicitly chooses Exit (4). */
    while (1) {
        display_menu();
        printf("Select an option (1-4): ");

        /* Guard against non-numeric menu input before branching. */
        if (scanf("%d", &choice) != 1) {
            clear_input_buffer();
            printf("Invalid input. Please enter a number between 1 and 4.\n");
            continue;
        }

        /* Route the user's choice to the corresponding banking operation. */
        if (choice == 1) {
            check_balance(balance);
        } else if (choice == 2) {
            printf("Enter deposit amount: $");
            /* Only update balance if scanf successfully parses a number. */
            if (scanf("%lf", &amount) != 1) {
                clear_input_buffer();
                printf("Invalid input. Please enter a valid numeric amount.\n");
            } else {
                balance = deposit(balance, amount);
            }
        } else if (choice == 3) {
            printf("Enter withdrawal amount: $");
            /* Only update balance if scanf successfully parses a number. */
            if (scanf("%lf", &amount) != 1) {
                clear_input_buffer();
                printf("Invalid input. Please enter a valid numeric amount.\n");
            } else {
                balance = withdraw(balance, amount);
            }
        } else if (choice == 4) {
            printf("Thank you for using the ATM. Goodbye!\n");
            break;
        } else {
            printf("Invalid option. Please choose 1, 2, 3, or 4.\n");
        }
    }

    return 0;
}