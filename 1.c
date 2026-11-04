#include <stdio.h>

int main()
{
    int memberId[5] = {1, 2, 3, 4, 5};
    char memberName[5][20] = {"Ali", "Sara", "Ahmed", "Fatima", "Usman"};

    int bookId[5] = {101, 102, 103, 104, 105};
    char bookTitle[5][30] = {"C Programming", "Database Systems", "Data Structures", "Islamiat", "Calculus"};

    int loanMember[6] = {1, 2, 1, 3, 1, 4};
    int loanBook[6] = {101, 102, 103, 104, 105, 101};
    char issueDate[6][12] = {"01-10-2026", "03-10-2026", "05-10-2026", "07-10-2026", "10-10-2026", "12-10-2026"};
    char returnDate[6][12] = {"10-10-2026", "12-10-2026", "15-10-2026", "17-10-2026", "20-10-2026", "22-10-2026"};

    int id, i, j;
    int found = 0;

    printf("Enter member ID: ");
    scanf("%d", &id);

    for (i = 0; i < 5; i++)
    {
        if (memberId[i] == id)
        {
            printf("\nBooks issued to %s:\n", memberName[i]);
        }
    }

    for (i = 0; i < 6; i++)
    {
        if (loanMember[i] == id)
        {
            for (j = 0; j < 5; j++)
            {
                if (bookId[j] == loanBook[i])
                {
                    printf("Title: %s | Issued: %s | Returned: %s\n",
                           bookTitle[j], issueDate[i], returnDate[i]);
                    found = 1;
                }
            }
        }
    }

    if (found == 0)
    {
        printf("No books found for this member.\n");
    }

}