#include <stdio.h>

int main()
{
    int grid[3][3];
    int valid = 1;              
    int i, j, k, l;

    
    printf("Enter the Sudoku box values (1-9, or 0 for an empty cell):\n");
    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 3; j++)
        {
            printf("Row %d, Column %d: ", i + 1, j + 1);
            scanf("%d", &grid[i][j]);
        }
    }

    
    printf("\nSudoku box:\n");
    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 3; j++)
        {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }


    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 3; j++)
        {
            if (grid[i][j] != 0 && (grid[i][j] < 1 || grid[i][j] > 9))
            {
                valid = 0;
                printf("Invalid number %d at Row %d, Column %d\n",
                       grid[i][j], i + 1, j + 1);
            }
        }
    }

    
    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 3; j++)
        {
            if (grid[i][j] == 0)
                continue;

            for (k = 0; k < 3; k++)
            {
                for (l = 0; l < 3; l++)
                {
                    
                    if ((k > i || (k == i && l > j)) && grid[k][l] == grid[i][j])
                    {
                        valid = 0;
                        printf("Duplicate %d found at (%d,%d) and (%d,%d)\n",
                               grid[i][j], i + 1, j + 1, k + 1, l + 1);
                    }
                }
            }
        }
    }

    if (valid)
        printf("\nValid Grid\n");
    else
        printf("\nInvalid Grid\n");

}