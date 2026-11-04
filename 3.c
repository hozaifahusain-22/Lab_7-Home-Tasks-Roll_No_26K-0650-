#include <stdio.h>

int main()
{
    int sales[4][5];
    int salesmanTotal[4];
    int productTotal[5];
    float finalAmount[4];
    int i, j;
    int bestProduct = 0;

    for (i = 0; i < 4; i++)
    {
        for (j = 0; j < 5; j++)
        {
            printf("Enter sales of salesman %d for product %d: ", i + 1, j + 1);
            scanf("%d", &sales[i][j]);
        }
    }

    for (i = 0; i < 4; i++)
    {
        salesmanTotal[i] = 0;
        for (j = 0; j < 5; j++)
        {
            salesmanTotal[i] = salesmanTotal[i] + sales[i][j];
        }
    }

    for (j = 0; j < 5; j++)
    {
        productTotal[j] = 0;
        for (i = 0; i < 4; i++)
        {
            productTotal[j] = productTotal[j] + sales[i][j];
        }
    }

    for (j = 1; j < 5; j++)
    {
        if (productTotal[j] > productTotal[bestProduct])
        {
            bestProduct = j;
        }
    }

    for (i = 0; i < 4; i++)
    {
        if (salesmanTotal[i] > 10000)
        {
            finalAmount[i] = salesmanTotal[i] + salesmanTotal[i] * 0.10;
        }
        else
        {
            finalAmount[i] = salesmanTotal[i];
        }
    }

    printf("\n----- FINAL SUMMARY -----\n");

    printf("\nTotal sales per salesman:\n");
    for (i = 0; i < 4; i++)
    {
        printf("Salesman %d: Rs. %d\n", i + 1, salesmanTotal[i]);
    }

    printf("\nTotal sales per product:\n");
    for (j = 0; j < 5; j++)
    {
        printf("Product %d: Rs. %d\n", j + 1, productTotal[j]);
    }

    printf("\nMost expensive product: Product %d (Rs. %d)\n", bestProduct + 1, productTotal[bestProduct]);

    printf("\nFinal amount after bonus:\n");
    for (i = 0; i < 4; i++)
    {
        if (salesmanTotal[i] > 10000)
        {
            printf("Salesman %d: Rs. %.2f (Bonus applied)\n", i + 1, finalAmount[i]);
        }
        else
        {
            printf("Salesman %d: Rs. %.2f (No bonus)\n", i + 1, finalAmount[i]);
        }
    }

}