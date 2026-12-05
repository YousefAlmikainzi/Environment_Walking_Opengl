#include "SphereLoader.h"
#include <stdlib.h>
#include <math.h>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

float *Plane(int row, int col)
{
    int point;

    float x;
    float y;
    float z;

    float *plane = malloc(sizeof(float) * row * col * 6);

    for(int i = 0; i < row; i++)
    {
        for(int j = 0; j < col; j++)
        {
            point = i * col + j;

        }
    }
    return plane;
}

unsigned int *Plane_Indices(int row, int col)
{
    return 0;
}
