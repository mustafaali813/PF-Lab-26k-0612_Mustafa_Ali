#include <stdio.h>

struct FinancialDetails {
    float income, expenses, loanPayment;
};

struct CreditProfile {
    int score;
    float requestedAmount;
};

struct Applicant {
    int id;
    char name[50];
    struct FinancialDetails financial;
    struct CreditProfile credit;
    float dti;
    int eligible;
};

int main() {
    struct Applicant a[20];
    int n, highest = -1;
    float totalLoan = 0;

    printf("Enter number of applicants: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("Enter ID, Name, Income, Expenses, Loan Payment, Score, Requested Account: ");
        scanf("%d %49s %f %f %f %d %f",
              &a[i].id, a[i].name,
              &a[i].financial.income,
              &a[i].financial.expenses,
              &a[i].financial.loanPayment,
              &a[i].credit.score,
              &a[i].credit.requestedAmount);

        a[i].dti = (a[i].financial.expenses
                   + a[i].financial.loanPayment)
                   / a[i].financial.income * 100;

        a[i].eligible =
            a[i].financial.income >= 50000 &&
            a[i].dti <= 40 &&
            a[i].credit.score >= 650;

        if (a[i].eligible) {
            totalLoan += a[i].credit.requestedAmount;

            if (highest == -1 ||
                a[i].credit.score > a[highest].credit.score)
                highest = i;
        }
    }

    for (int i = 0; i < n; i++)
        printf("ID: %d DTI: %.2f%% Score: %d Status: %s\n",
               a[i].id, a[i].dti, a[i].credit.score,
               a[i].eligible ? "ELIGIBLE" : "REJECTED");

    if (highest == -1)
        printf("NO ELIGIBLE APPLICANTS\n");
    else
        printf("Total Eligible Loan Amount: Rs. %.2f\n"
               "Highest Credit Score Applicant: %d\n",
               totalLoan, a[highest].id);

    return 0;
}