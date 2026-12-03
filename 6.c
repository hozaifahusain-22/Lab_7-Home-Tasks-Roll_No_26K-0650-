#include <stdio.h>
#include <stdlib.h>

struct Reading {
    int hour;
    int minute;
    float temperature;
};

int main() {
    struct Reading *r, x;
    int n = 0, ch, i, d;
    int h, l, max, min, count, longest;
    float high, low, sum, diff;
    r = malloc(sizeof(struct Reading));
    printf("High and low limit: ");
    scanf("%f %f", &high, &low);
    while (1) {
        printf("\n1.Add 2.Delete 3.Report 4.Exit: ");
        if (scanf("%d", &ch) != 1 || ch == 4) {
            break;
        }
        if (ch == 1) {
            printf("Hour minute temp: ");
            scanf("%d %d %f", &x.hour, &x.minute, &x.temperature);
            if (x.hour < 0 || x.hour > 23 || x.minute < 0 || x.minute > 59) {
                printf("Invalid time\n");
            } else if (n > 0 && x.hour * 60 + x.minute < r[n-1].hour * 60 + r[n-1].minute) {
                printf("Earlier time\n");
            } else {
                r = realloc(r, (n + 1) * sizeof(struct Reading));
                r[n] = x;
                n++;
            }
        } else if (ch == 2) {
            printf("Reading number: ");
            scanf("%d", &d);
            if (d >= 1 && d <= n) {
                for (i = d - 1; i < n - 1; i++) {
                    r[i] = r[i+1];
                }
                n--;
                r = realloc(r, (n + 1) * sizeof(struct Reading));
            }
        } else if (ch == 3 && n > 0) {
            h = l = max = min = count = longest = 0;
            sum = 0;
            for (i = 0; i < n; i++) {
                printf("%d) %02d:%02d %.1f\n", i+1, r[i].hour, r[i].minute, r[i].temperature);
                sum += r[i].temperature;
                if (r[i].temperature > r[max].temperature) {
                    max = i;
                }
                if (r[i].temperature < r[min].temperature) {
                    min = i;
                }
                if (r[i].temperature > high) {
                    h++;
                    count++;
                } else {
                    count = 0;
                }
                if (count > longest) {
                    longest = count;
                }
                if (r[i].temperature < low) {
                    l++;
                }
                if (i > 0) {
                    diff = r[i].temperature - r[i-1].temperature;
                    if (diff > 5 || diff < -5) {
                        printf("Sudden change!\n");
                    }
                }
            }
            printf("Highest: %.1f at %02d:%02d\n", r[max].temperature, r[max].hour, r[max].minute);
            printf("Lowest: %.1f at %02d:%02d\n", r[min].temperature, r[min].hour, r[min].minute);
            printf("High alerts: %d, Low alerts: %d\n", h, l);
            printf("Average: %.1f\n", sum / n);
            printf("Range: %.1f\n", r[max].temperature - r[min].temperature);
            printf("Longest alert: %d readings\n", longest);
        }
    }
    free(r);
  
}