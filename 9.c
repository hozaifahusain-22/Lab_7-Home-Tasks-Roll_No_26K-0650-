#include <stdio.h>
#include <stdlib.h>

struct Gate {
    int gateID, entries, exits, isOpen;
};

int main() {
    struct Gate *g, t;
    int n = 2, cap, ch, id, p, i, j, k, total = 0, inside = 0;

    g = malloc(n * sizeof(struct Gate));
    for (i = 0; i < n; i++) {
        g[i] = (struct Gate){i + 1, 0, 0, 1};
    }
    printf("Max capacity: ");
    scanf("%d", &cap);

    while (1) {
        printf("\n1.Add 2.Entry 3.Exit 4.Close 5.Report 6.Quit: ");
        if (scanf("%d", &ch) != 1 || ch == 6) {
            break;
        }
        if (ch == 1) {
            g = realloc(g, (n + 1) * sizeof(struct Gate));
            g[n] = (struct Gate){n + 1, 0, 0, 1};
            n++;
        } else if (ch >= 2 && ch <= 4) {
            printf("Gate: ");
            scanf("%d", &id);
            k = -1;
            for (i = 0; i < n; i++) {
                if (g[i].gateID == id) {
                    k = i;
                }
            }
            if (k == -1) {
                printf("No such gate\n");
            } else if (ch == 4) {
                g[k].isOpen = 0;
            } else {
                printf("People: ");
                scanf("%d", &p);
                if (ch == 2 && g[k].isOpen && inside + p <= cap) {
                    g[k].entries += p;
                    total += p;
                    inside += p;
                } else if (ch == 3 && p <= inside) {
                    g[k].exits += p;
                    inside -= p;
                } else {
                    printf("Rejected\n");
                }
                if (inside >= cap * 0.9) {
                    printf("Warning: 90%% full\n");
                }
            }
        } else if (ch == 5) {
            for (i = 0; i < n; i++) {
                for (j = i + 1; j < n; j++) {
                    if (g[j].entries > g[i].entries) {
                        t = g[i];
                        g[i] = g[j];
                        g[j] = t;
                    }
                }
            }
            for (i = 0; i < n; i++) {
                printf("Gate %d: in %d, out %d, open %d, %.1f%%\n", g[i].gateID, g[i].entries, g[i].exits, g[i].isOpen, total ? g[i].entries * 100.0 / total : 0);
            }
            printf("Total: %d, Inside: %d\n", total, inside);
            if (total > 0) {
                printf("Highest: Gate %d\n", g[0].gateID);
            }
        }
    }
    free(g);
}