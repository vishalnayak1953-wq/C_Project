#include <stdio.h>
#include <math.h>
#include <stdlib.h>

float calculateEMI(float principal, float rate, int months)
{
    return (principal * rate * pow(1 + rate, months)) /
           (pow(1 + rate, months) - 1);
}

void displayBreakup(float principal, float emi, float rate, int months)
{
    float balance = principal;

    printf("\nMonth\tEMI\t\tInterest\tPrincipal\tBalance\n");

    for (int i = 1; i <= months; i++)
    {
        float interest = balance * rate;
        float principalPaid = emi - interest;
        balance -= principalPaid;

        if (balance < 0)
            balance = 0;

        printf("%d\t%.2f\t%.2f\t\t%.2f\t\t%.2f\n",
               i, emi, interest, principalPaid, balance);
    }
}

void loanCalculator()
{
    float principal, annualRate, monthlyRate, emi;
    float totalPayment, interest;
    int years, months, choice;

    printf("\nEnter Loan Amount: ");
    scanf("%f", &principal);

    printf("Enter Annual Interest Rate (%%): ");
    scanf("%f", &annualRate);

    printf("Enter Loan Tenure (years): ");
    scanf("%d", &years);

    if (principal <= 0 || annualRate <= 0 || years <= 0)
    {
        printf("\nInvalid input! Values must be positive.\n");
        return;
    }

    monthlyRate = annualRate / (12 * 100);
    months = years * 12;

    emi = calculateEMI(principal, monthlyRate, months);
    totalPayment = emi * months;
    interest = totalPayment - principal;

    printf("\n----- Loan Summary -----\n");
    printf("Monthly EMI           : %.2f\n", emi);
    printf("Total Interest Payable: %.2f\n", interest);
    printf("Total Amount Payable  : %.2f\n", totalPayment);

    printf("\nDo you want EMI breakup? (1 = Yes, 0 = No): ");
    scanf("%d", &choice);

    if (choice == 1)
        displayBreakup(principal, emi, monthlyRate, months);
}

int main()
{
    int choice;

    while (1)
    {
        printf("\n===== LOAN EMI CALCULATOR =====\n");
        printf("1. Calculate EMI\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            loanCalculator();
            break;
        case 0:
            printf("\nThank you for using the EMI Calculator!\n");
            exit(0);
        default:
            printf("\nInvalid choice! Try again.\n");
        }
    }

    return 0;
}
