
#include <stdio.h>
#include <string.h>

// ==========================================
// 1. STRUCTURE DEFINITION
// ==========================================

// Structure stores all details of one bank account.
struct Account
{
    int accNo;          // Stores account number
    char name[50];      // Stores customer name
    float balance;     // Stores account balance
};

// ==========================================
// 2. FUNCTION DECLARATIONS
// ==========================================

// These are function prototypes.
// They inform the compiler about functions
// that are defined later in the program.

void createAccount();
void deposit();
void withdraw();
void checkBalance();
void searchAccount();
void displayAccounts();
void transactionHistory();

// This function accepts 4 arguments to save
// transaction details in a text file.
void saveTransaction(int, char[], float, float);


// ==========================================
// 3. MAIN FUNCTION
// ==========================================

int main()
{
    int choice;  // Stores the menu choice entered by the user

    // Infinite loop: menu keeps appearing until user exits.
    while(1)
    {
        printf("\n===== BANK MANAGEMENT SYSTEM =====\n");

        printf("1. Create Account\n");
        printf("2. Deposit Money\n");
        printf("3. Withdraw Money\n");
        printf("4. Check Balance\n");
        printf("5. Search Account\n");
        printf("6. Display All Accounts\n");
        printf("7. Transaction History\n");
        printf("8. Exit\n");

        printf("\nEnter your choice: ");

        // Takes the user's choice as input.
        scanf("%d", &choice);

        // Switch executes a function based on user's choice.
        switch(choice)
        {
            case 1:
                createAccount();
                break;

            case 2:
                deposit();
                break;

            case 3:
                withdraw();
                break;

            case 4:
                checkBalance();
                break;

            case 5:
                searchAccount();
                break;

            case 6:
                displayAccounts();
                break;

            case 7:
                transactionHistory();
                break;

            case 8:
                printf("Thank you for using our bank!\n");

                // Terminates the main function and program.
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}


// ==========================================
// 4. CREATE A NEW ACCOUNT
// ==========================================

void createAccount()
{
    // 'a' stores the new account details.
    // 'temp' temporarily stores existing account details.
    struct Account a, temp;

    FILE *fp;       // File pointer
    int found = 0;  // Flag: 0 means account not found.

    // Opens file in append and read binary mode.
    // Creates the file if it does not exist.
    fp = fopen("accounts.dat", "ab+");

    // Checks whether file opened successfully.
    if(fp == NULL)
    {
        printf("File cannot be opened!\n");
        return;
    }

    // Takes account number from user.
    printf("Enter account number: ");
    scanf("%d", &a.accNo);

    // Moves file pointer to beginning.
    rewind(fp);

    // Reads existing accounts one by one.
    // fread returns 1 when one complete record is read.
    while(fread(&temp, sizeof(temp), 1, fp) == 1)
    {
        // Checks whether account number already exists.
        if(temp.accNo == a.accNo)
        {
            found = 1;
            break;
        }
    }

    // If duplicate account number is found.
    if(found)
    {
        printf("Account number already exists!\n");
        fclose(fp);
        return;
    }

    // Takes customer name including spaces.
    // Reads maximum 49 characters.
    printf("Enter customer name: ");
    scanf(" %49[^\n]", a.name);

    // Takes initial account balance.
    printf("Enter initial balance: ");
    scanf("%f", &a.balance);

    // Negative balance is not allowed.
    if(a.balance < 0)
    {
        printf("Invalid initial balance!\n");
        fclose(fp);
        return;
    }

    // Writes the complete structure into binary file.
    fwrite(&a, sizeof(a), 1, fp);

    // Closes the file.
    fclose(fp);

    printf("\nAccount created successfully!\n");

    // Saves the account opening transaction.
    saveTransaction(a.accNo, "Opening",
                    a.balance, a.balance);
}


// ==========================================
// 5. DEPOSIT MONEY
// ==========================================

void deposit()
{
    struct Account a;
    FILE *fp;

    int no, found = 0;
    float amount;

    // Opens existing account file for reading and writing.
    fp = fopen("accounts.dat", "rb+");

    if(fp == NULL)
    {
        printf("No accounts found!\n");
        return;
    }

    // Takes account number.
    printf("Enter account number: ");
    scanf("%d", &no);

    // Searches through all account records.
    while(fread(&a, sizeof(a), 1, fp) == 1)
    {
        if(a.accNo == no)
        {
            found = 1;

            printf("Enter deposit amount: ");
            scanf("%f", &amount);

            // Deposit amount must be positive.
            if(amount <= 0)
            {
                printf("Invalid amount!\n");
                break;
            }

            // Adds deposit amount to existing balance.
            a.balance = a.balance + amount;

            // Moves file pointer backwards by one structure.
            // This takes us to the beginning of the record
            // that was just read.
            fseek(fp, -(long)sizeof(a), SEEK_CUR);

            // Overwrites the old record with updated balance.
            fwrite(&a, sizeof(a), 1, fp);

            printf("Deposit successful!\n");
            printf("New balance: %.2f\n", a.balance);

            // Records the deposit transaction.
            saveTransaction(no, "Deposit",
                            amount, a.balance);

            break;
        }
    }

    // If account number was not found.
    if(!found)
    {
        printf("Account not found!\n");
    }

    fclose(fp);
}


// ==========================================
// 6. WITHDRAW MONEY
// ==========================================

void withdraw()
{
    struct Account a;
    FILE *fp;

    int no, found = 0;
    float amount;

    // Opens account file in read and write binary mode.
    fp = fopen("accounts.dat", "rb+");

    if(fp == NULL)
    {
        printf("No accounts found!\n");
        return;
    }

    printf("Enter account number: ");
    scanf("%d", &no);

    // Searches for the required account.
    while(fread(&a, sizeof(a), 1, fp) == 1)
    {
        if(a.accNo == no)
        {
            found = 1;

            printf("Enter withdrawal amount: ");
            scanf("%f", &amount);

            // Checks whether withdrawal amount is valid.
            if(amount <= 0)
            {
                printf("Invalid amount!\n");
            }

            // Checks whether sufficient balance is available.
            else if(amount > a.balance)
            {
                printf("Insufficient balance!\n");
            }

            else
            {
                // Subtracts withdrawal amount from balance.
                a.balance = a.balance - amount;

                // Moves pointer back to the current record.
                fseek(fp, -(long)sizeof(a), SEEK_CUR);

                // Updates the account record.
                fwrite(&a, sizeof(a), 1, fp);

                printf("Withdrawal successful!\n");
                printf("Remaining balance: %.2f\n", a.balance);

                // Saves withdrawal transaction details.
                saveTransaction(no, "Withdrawal",
                                amount, a.balance);
            }

            break;
        }
    }

    if(!found)
    {
        printf("Account not found!\n");
    }

    fclose(fp);
}


// ==========================================
// 7. CHECK ACCOUNT BALANCE
// ==========================================

void checkBalance()
{
    struct Account a;
    FILE *fp;

    int no, found = 0;

    // Opens account file in read-only binary mode.
    fp = fopen("accounts.dat", "rb");

    if(fp == NULL)
    {
        printf("No accounts found!\n");
        return;
    }

    printf("Enter account number: ");
    scanf("%d", &no);

    // Reads account records one by one.
    while(fread(&a, sizeof(a), 1, fp) == 1)
    {
        // Compares entered number with stored account number.
        if(a.accNo == no)
        {
            found = 1;

            printf("\nAccount Number: %d\n", a.accNo);
            printf("Customer Name: %s\n", a.name);
            printf("Balance: %.2f\n", a.balance);

            break;
        }
    }

    if(!found)
    {
        printf("Account not found!\n");
    }

    fclose(fp);
}


// ==========================================
// 8. SEARCH ACCOUNT
// ==========================================

void searchAccount()
{
    // Reuses the checkBalance function.
    // It already searches for an account and displays details.
    checkBalance();
}


// ==========================================
// 9. DISPLAY ALL ACCOUNTS
// ==========================================

void displayAccounts()
{
    struct Account a;
    FILE *fp;

    // Opens account file in read-only binary mode.
    fp = fopen("accounts.dat", "rb");

    if(fp == NULL)
    {
        printf("No accounts found!\n");
        return;
    }

    printf("\n===== ALL BANK ACCOUNTS =====\n");

    // Reads and displays every account in the file.
    while(fread(&a, sizeof(a), 1, fp) == 1)
    {
        printf("\nAccount Number: %d\n", a.accNo);
        printf("Customer Name: %s\n", a.name);
        printf("Balance: %.2f\n", a.balance);
    }

    fclose(fp);
}


// ==========================================
// 10. SAVE TRANSACTION DETAILS
// ==========================================

void saveTransaction(int no, char type[],
                     float amount, float balance)
{
    FILE *fp;

    // Opens transaction file in append mode.
    // New transactions are added without deleting old ones.
    fp = fopen("transactions.txt", "a");

    if(fp == NULL)
    {
        printf("Transaction file error!\n");
        return;
    }

    // Writes transaction details in text format.
    // %d    = Account number
    // %s    = Transaction type
    // %.2f  = Transaction amount
    // %.2f  = Remaining balance
    fprintf(fp, "%d %s %.2f %.2f\n",
            no, type, amount, balance);

    fclose(fp);
}


// ==========================================
// 11. DISPLAY TRANSACTION HISTORY
// ==========================================

void transactionHistory()
{
    FILE *fp;

    int no, acc;
    char type[20];

    float amount, balance;

    int found = 0;

    // Opens transaction file in read mode.
    fp = fopen("transactions.txt", "r");

    if(fp == NULL)
    {
        printf("No transaction history found!\n");
        return;
    }

    printf("Enter account number: ");
    scanf("%d", &no);

    printf("\n===== TRANSACTION HISTORY =====\n");

    // Reads each transaction from the text file.
    // fscanf returns 4 when all four values are read.
    while(fscanf(fp, "%d %19s %f %f",
                 &acc, type, &amount, &balance) == 4)
    {
        // Checks whether transaction belongs to entered account.
        if(acc == no)
        {
            found = 1;

            printf("\nTransaction: %s\n", type);
            printf("Amount: %.2f\n", amount);
            printf("Balance: %.2f\n", balance);
        }
    }

    // If no transaction exists for the account.
    if(!found)
    {
        printf("No transactions found!\n");
    }

    fclose(fp);
}
