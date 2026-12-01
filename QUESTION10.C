
#include <stdio.h>

int main() {
    float currentBalance = 1000.0;
    float transactions[5] = {0}, amount;

    int transactionCount = 0, choice;

    while(1) {
        printf("\n1.Balance 2.Deposit 3.Withdraw 4.Last 5 Txns 5.Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if(choice == 5)
            break;

        switch(choice) {

            case 1:
                printf("Current Balance: $%.2f\n", currentBalance);
                break;

            case 2:
                printf("Enter deposit amount: ");
                scanf("%f", &amount);

                currentBalance += amount;
                transactions[transactionCount++ % 5] = amount;

                printf("Deposit successful!\n");
                break;

            case 3:
                printf("Enter withdrawal amount: ");
                scanf("%f", &amount);

                if(amount > currentBalance)
                    printf("Insufficient balance!\n");
                else {
                    currentBalance -= amount;
                    transactions[transactionCount++ % 5] = -amount;

                    printf("Withdrawal successful!\n");
                }
                break;

            case 4:
                printf("Last Transactions:\n");

                int startIndex = (transactionCount > 5) ? transactionCount - 5 : 0;

                for(int i = startIndex; i < transactionCount; i++) {
                    float transactionAmount = transactions[i % 5];

                    printf(transactionAmount > 0 ?
                           "Deposit: +$%.2f\n" :
                           "Withdrawal: -$%.2f\n",
                           transactionAmount > 0 ? transactionAmount : -transactionAmount);
                }

                if(transactionCount == 0)
                    printf("No transactions performed.\n");

                break;
        }
    }

    return 0;
}
