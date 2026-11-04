#include <stdio.h>

int main()
{
    float temp[3][3][3];
    float layerSum[3];
    float layerAvg[3];
    int x, y, z;
    int hottestLayer = 0;
    float maxTemp;
    int maxX = 0, maxY = 0, maxZ = 0;

    for (x = 0; x < 3; x++)
    {
        for (y = 0; y < 3; y++)
        {
            for (z = 0; z < 3; z++)
            {
                printf("Enter temperature at (%d, %d, %d): ", x, y, z);
                scanf("%f", &temp[x][y][z]);
            }
        }
    }

    for (z = 0; z < 3; z++)
    {
        layerSum[z] = 0;
        for (x = 0; x < 3; x++)
        {
            for (y = 0; y < 3; y++)
            {
                layerSum[z] = layerSum[z] + temp[x][y][z];
            }
        }
        layerAvg[z] = layerSum[z] / 9;
    }

    for (z = 1; z < 3; z++)
    {
        if (layerAvg[z] > layerAvg[hottestLayer])
        {
            hottestLayer = z;
        }
    }

    maxTemp = temp[0][0][0];
    for (x = 0; x < 3; x++)
    {
        for (y = 0; y < 3; y++)
        {
            for (z = 0; z < 3; z++)
            {
                if (temp[x][y][z] > maxTemp)
                {
                    maxTemp = temp[x][y][z];
                    maxX = x;
                    maxY = y;
                    maxZ = z;
                }
            }
        }
    }

    printf("\nFINAL RESULTS\n");
    printf("\nAverage temperature of each layer:\n");
    for (z = 0; z < 3; z++)
    {
        printf("Layer %d: %.2f C\n", z + 1, layerAvg[z]);
    }

    printf("\nHottest layer: Layer %d (Average: %.2f C)\n", hottestLayer + 1, layerAvg[hottestLayer]);
    printf("\nMaximum temperature: %.2f C\n", maxTemp);
    printf("Found at coordinates (x, y, z) = (%d, %d, %d)\n", maxX, maxY, maxZ);
}