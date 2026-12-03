#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int day, month, year;
} Date;

typedef struct {
    char bookTitle[60];
    char memberID[10];
    Date checkoutTime;
    int returnDueDays;
    Date dueDate;
} Checkout;

void nextDay(Date *d) {
    int m[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if ((d->year % 4 == 0 && d->year % 100 != 0) || d->year % 400 == 0) {
        m[1] = 29;
    }
    d->day++;
    if (d->day > m[d->month - 1]) {
        d->day = 1;
        d->month++;
    }
    if (d->month > 12) {
        d->month = 1;
        d->year++;
    }
}

void calculateDueDate(Checkout *c) {
    int i;
    c->dueDate = c->checkoutTime;
    for (i = 0; i < c->returnDueDays; i++) {
        nextDay(&c->dueDate);
    }
}

int count(Checkout *c, int n, char *id) {
    int i, total = 0;
    for (i = 0; i < n; i++) {
        if (strcmp(c[i].memberID, id) == 0) {
            total++;
        }
    }
    return total;
}

int number(Date d) {
    return d.year * 10000 + d.month * 100 + d.day;
}

int main() {
    Checkout *c = malloc(sizeof(Checkout)), x;
    Date t, d;
    int n = 0, ch, i, num, late;
    while (1) {
        printf("\n1.Checkout 2.Return 3.Overdue 4.Count 5.Table 6.Exit: ");
        if (scanf("%d", &ch) != 1 || ch == 6) {
            break;
        }
        if (ch == 1) {
            printf("Member ID: ");
            scanf("%9s", x.memberID);
            if (count(c, n, x.memberID) >= 3) {
                printf("Error: 3 books limit\n");
            } else {
                printf("Title: ");
                scanf(" %59[^\n]", x.bookTitle);
                printf("Date (d m y) and return days: ");
                scanf("%d %d %d %d", &x.checkoutTime.day, &x.checkoutTime.month, &x.checkoutTime.year, &x.returnDueDays);
                calculateDueDate(&x);
                c = realloc(c, (n + 1) * sizeof(Checkout));
                c[n] = x;
                n++;
            }
        } else if (ch == 2) {
            printf("Record number: ");
            scanf("%d", &num);
            if (num >= 1 && num <= n) {
                for (i = num - 1; i < n - 1; i++) {
                    c[i] = c[i + 1];
                }
                n--;
                c = realloc(c, (n + 1) * sizeof(Checkout));
            }
        } else if (ch == 3) {
            printf("Today (d m y): ");
            scanf("%d %d %d", &t.day, &t.month, &t.year);
            for (i = 0; i < n; i++) {
                d = c[i].dueDate;
                for (late = 0; number(d) < number(t); late++) {
                    nextDay(&d);
                }
                if (late > 0) {
                    printf("%s: fine Rs. %d\n", c[i].bookTitle, late * 20);
                }
            }
        } else if (ch == 4) {
            for (i = 0; i < n; i++) {
                if (count(c, i, c[i].memberID) == 0) {
                    printf("%s: %d books\n", c[i].memberID, count(c, n, c[i].memberID));
                }
            }
        } else if (ch == 5) {
            printf("No\tMember\tDue Date\tTitle\n");
            for (i = 0; i < n; i++) {
                printf("%d\t%s\t%d/%d/%d\t%s\n", i + 1, c[i].memberID, c[i].dueDate.day, c[i].dueDate.month, c[i].dueDate.year, c[i].bookTitle);
            }
        }
    }
    free(c);

}