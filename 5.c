#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

struct Seat {
    char *studentName;
    char rollNumber[15];
    char seatNumber[12];
    int hallNumber;
};

struct Seat *s;
int n = 0, cap;

int isValidRoll(const char *roll) {
    int i, len = strlen(roll);
    for (i = 0; i < len; i++) {
        if (!isalnum(roll[i])) {
            return 0;
        }
    }
    return len >= 6 && len <= 12;
}

int find(char *roll) {
    int i;
    for (i = 0; i < n; i++) {
        if (strcmp(s[i].rollNumber, roll) == 0) {
            return i;
        }
    }
    return -1;
}

void makeSeats() {
    int i, j;
    struct Seat t;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) {
            if (strcmp(s[j].rollNumber, s[j + 1].rollNumber) > 0) {
                t = s[j];
                s[j] = s[j + 1];
                s[j + 1] = t;
            }
        }
    }
    for (i = 0; i < n; i++) {
        s[i].hallNumber = i / cap + 1;
        sprintf(s[i].seatNumber, "H%d-S%02d", s[i].hallNumber, i % cap + 1);
    }
}

void display() {
    int i;
    for (i = 0; i < n; i++) {
        if (i % cap == 0) {
            printf("Hall %d\n", s[i].hallNumber);
        }
        printf("%s %s %s\n", s[i].seatNumber, s[i].rollNumber, s[i].studentName);
    }
}

int main() {
    int ch, i, p;
    char name[50], roll[50];
    s = malloc(sizeof(struct Seat));
    printf("Hall capacity: ");
    if (scanf("%d", &cap) != 1 || cap <= 0) {
        free(s);
        return 1;
    }
    while (1) {
        printf("1.Add 2.Remove 3.Search 4.Display 5.Exit: ");
        if (scanf("%d", &ch) != 1 || ch == 5) {
            break;
        }
        if (ch == 4) {
            display();
        } else if (ch >= 1 && ch <= 3) {
            printf("Roll number: ");
            scanf("%49s", roll);
            for (i = 0; roll[i] != '\0'; i++) {
                roll[i] = toupper(roll[i]);
            }
            p = find(roll);
            if (ch == 1) {
                if (!isValidRoll(roll) || p != -1) {
                    printf("Invalid or duplicate\n");
                } else {
                    printf("Name: ");
                    scanf(" %49[^\n]", name);
                    s = realloc(s, (n + 1) * sizeof(struct Seat));
                    s[n].studentName = malloc(strlen(name) + 1);
                    strcpy(s[n].studentName, name);
                    strcpy(s[n].rollNumber, roll);
                    n++;
                    makeSeats();
                }
            } else if (p == -1) {
                printf("Not found\n");
            } else if (ch == 2) {
                free(s[p].studentName);
                for (i = p; i < n - 1; i++) {
                    s[i] = s[i + 1];
                }
                n--;
                s = realloc(s, (n + 1) * sizeof(struct Seat));
                makeSeats();
            } else {
                printf("%s: %s\n", s[p].studentName, s[p].seatNumber);
            }
        }
    }
    display();
    for (i = 0; i < n; i++) {
        free(s[i].studentName);
    }
    free(s);
}