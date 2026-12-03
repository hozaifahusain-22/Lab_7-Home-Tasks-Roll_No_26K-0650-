#include <stdio.h>
#include <stdlib.h>

struct Rental {
    char customerName[50];
    char carType;
    int duration;
    char unit;
    float totalCost;
};

int main() {
    struct Rental *r = NULL, x;
    char name[50] = "";
    float rates[2][3] = {{500, 800, 1500}, {8000, 12000, 25000}};
    float rev[3] = {0}, rate, cost, dis, total = 0;
    int fleet[3] = {5, 3, 2};
    int n = 0, t, h, sum = 0, max = 0, i;

    while (1) {
        printf("\nName (0 to stop): ");
        if (scanf(" %49[^\n]", x.customerName) != 1 || x.customerName[0] == '0') {
            break;
        }
        printf("Type(E/S/L) Unit(H/D) Duration: ");
        if (scanf(" %c %c %d", &x.carType, &x.unit, &x.duration) != 3) {
            break;
        }
        if (x.carType == 'E') {
            t = 0;
        } else if (x.carType == 'S') {
            t = 1;
        } else if (x.carType == 'L') {
            t = 2;
        } else {
            t = -1;
        }
        if (t == -1 || (x.unit != 'H' && x.unit != 'D') || x.duration <= 0 || fleet[t] == 0) {
            printf("Invalid or no car\n");
        } else {
            if (x.unit == 'D') {
                h = x.duration * 24;
                rate = rates[1][t];
            } else {
                h = x.duration;
                rate = rates[0][t];
            }
            cost = x.duration * rate;
            if (h > 168) {
                dis = cost * 0.10;
            } else if (h > 72) {
                dis = cost * 0.05;
            } else {
                dis = 0;
            }
            x.totalCost = (cost - dis) * 1.16;
            r = realloc(r, (n + 1) * sizeof(struct Rental));
            *(r + n) = x;
            n++;
            fleet[t]--;
            rev[t] += x.totalCost;
            printf("Invoice: %s, %d hours, Rate %.0f, Discount %.0f, Tax %.0f, Total %.0f\n", x.customerName, h, rate, dis, (cost - dis) * 0.16, x.totalCost);
        }
    }

    for (i = 0; i < n; i++) {
        h = (r + i)->duration;
        if ((r + i)->unit == 'D') {
            h = h * 24;
        }
        sum += h;
        total += (r + i)->totalCost;
        printf("%s paid %.0f\n", (r + i)->customerName, (r + i)->totalCost);
        if (h > max) {
            max = h;
            sprintf(name, "%s", (r + i)->customerName);
        }
    }

    if (n > 0) {
        printf("Total hours: %d, Average: %.1f\n", sum, (float)sum / n);
        printf("Longest: %s, %d hours\n", name, max);
        printf("Revenue: %.0f (E %.0f, S %.0f, L %.0f)\n", total, rev[0], rev[1], rev[2]);
    }
    free(r);

}