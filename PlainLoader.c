#include "SphereLoader.h"
#include <stdlib.h>
#include <math.h>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

float *Plane(int row, int col, float size)
{
    int point;

    float x;
    float y = 0;
    float z;

    float *plane = malloc(sizeof(float) * row * col * FLOATPERVERTEX);

    float spaceAmountCol = 2.0f * size / (col - 1);
    float spaceAmountRow = 2.0f * size / (row - 1);

    for(int i = 0; i < row; i++)
    {
        z = size - (i * spaceAmountRow);

        for(int j = 0; j < col; j++)
        {
            point = i * col + j;
            x = -size + (j * spaceAmountCol);

            plane[point * FLOATPERVERTEX + 0] = x;
            plane[point * FLOATPERVERTEX + 1] = y;
            plane[point * FLOATPERVERTEX + 2] = z;

            plane[point * FLOATPERVERTEX + 3] = 0.0f;
            plane[point * FLOATPERVERTEX + 4] = 1.0f;
            plane[point * FLOATPERVERTEX + 5] = 0.0f;
        }
    }
    return plane;
}

unsigned int *Plane_Indices(int row, int col)
{
    int a;
    int indexCount = (col - 1) * (row - 1) * 6;
    unsigned int *planeIndices = malloc(sizeof(unsigned int) * indexCount);
    int counter = 0;

    for(int i = 0; i < row - 1; i++)
    {
        for (int j = 0; j < col - 1; j++)

        {
            a = i * col + j;
            planeIndices[counter] = a;
            counter++;
            planeIndices[counter] = a + 1;
            counter++;
            planeIndices[counter] = a + col;
            counter++;
            planeIndices[counter] = a + 1;
            counter++;
            planeIndices[counter] = a + col + 1;
            counter++;
            planeIndices[counter] = a + col;
            counter++;
        }
    }

    return planeIndices;
}
