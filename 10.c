#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

struct Date {
    int month, year;
};

struct Medicine {
    char medicineName[40];
    int quantityAvailable;
    float unitPrice;
    int reorderLevel;
    struct Date expiry;
};

struct Medicine *m = NULL, x;
int n = 0;

int find() {
    int i;
    printf("Name: ");
    scanf(" %39[^\n]", x.medicineName);
    for (i = 0; x.medicineName[i]; i++) {
        x.medicineName[i] = tolower(x.medicineName[i]);
    }
    for (i = 0; i < n; i++) {
        if (strcmp(m[i].medicineName, x.medicineName) == 0) {
            return i;
        }
    }
    return -1;
}

void show(struct Medicine a) {
    printf("%s qty:%d price:%.2f reorder:%d exp:%d/%d\n", a.medicineName, a.quantityAvailable, a.unitPrice, a.reorderLevel, a.expiry.month, a.expiry.year);
}

void add() {
    if (find() != -1) {
        printf("Duplicate\n");
    } else {
        printf("Qty price reorder month year: ");
        scanf("%d %f %d %d %d", &x.quantityAvailable, &x.unitPrice, &x.reorderLevel, &x.expiry.month, &x.expiry.year);
        m = realloc(m, (n + 1) * sizeof(x));
        m[n++] = x;
    }
}

void change(int ch) {
    int i, q, k = find();
    if (k == -1) {
        printf("Not found\n");
    } else if (ch == 2) {
        for (i = k; i < n - 1; i++) {
            m[i] = m[i + 1];
        }
        n--;
        m = realloc(m, (n + 1) * sizeof(x));
    } else if (ch == 5) {
        show(m[k]);
    } else {
        printf("Quantity: ");
        scanf("%d", &q);
        if (ch == 4) {
            m[k].quantityAvailable += q;
        } else if (q <= m[k].quantityAvailable) {
            m[k].quantityAvailable -= q;
            printf("Bill: %.2f\n", q * m[k].unitPrice);
        } else {
            printf("Not enough stock\n");
        }
    }
}

void report() {
    int i, mon, yr, left, high = 0;
    float v, max = 0, total = 0;
    printf("Current month year: ");
    scanf("%d %d", &mon, &yr);
    for (i = 0; i < n; i++) {
        v = m[i].quantityAvailable * m[i].unitPrice;
        total += v;
        if (v > max) {
            max = v;
            high = i;
        }
        if (m[i].quantityAvailable < m[i].reorderLevel) {
            printf("Low stock: %s\n", m[i].medicineName);
        }
        left = (m[i].expiry.year - yr) * 12 + m[i].expiry.month - mon;
        if (left < 0) {
            printf("Expired: %s\n", m[i].medicineName);
        } else if (left <= 3) {
            printf("Expiring soon: %s\n", m[i].medicineName);
        }
    }
    printf("Total value: %.2f\n", total);
    if (n > 0) {
        printf("Highest: ");
        show(m[high]);
    }
}

int main() {
    int ch, i;
    while (1) {
        printf("\n1.Add 2.Remove 3.Sell 4.Restock 5.Search 6.Report 7.Exit: ");
        if (scanf("%d", &ch) != 1 || ch == 7) {
            break;
        }
        if (ch == 1) {
            add();
        } else if (ch >= 2 && ch <= 5) {
            change(ch);
        } else if (ch == 6) {
            report();
        }
    }
    for (i = 0; i < n; i++) {
        show(m[i]);
    }
    free(m);
}