#include <stdlib.h>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <math.h>
#include <stdio.h>
#define PI 3.14159265358979323846
#include "TextureLoader.h"

//My #include
#include "ShaderLoader.h"
#include "SphereLoader.h"
#include "PlaneLoader.h"
#include "MyMath.h"

#define RESOLUTION_Y 800
#define RESOLUTION_X 800

const int row = 1000;
const int col = 1000;
const int rowWidth = col + 1;
int indexCount = col*(row - 1)*6;

const int planeRow = 100;
const int planeCol = 100;
const int planeIndexCount = (planeRow - 1) * (planeCol - 1) * 6;

void framebuffer(GLFWwindow* window, int width, int height);

int main()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    GLFWwindow *window = glfwCreateWindow(RESOLUTION_X, RESOLUTION_Y, "Environment_Scene", NULL, NULL);
    glfwMakeContextCurrent(window);
    gladLoadGLLoader((void*)glfwGetProcAddress);
    glEnable(GL_DEPTH_TEST);
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    glfwSetFramebufferSizeCallback(window, framebuffer);

    //loadShader reads both vertex and fragment now instead of size and file
    unsigned shaderLink = loadShader("VertexShader.vs", "FragmentShader.fs");

    float *sphere = Sphere(row, col);
    unsigned int *sphereIndices = Sphere_Indices(row, col);
    float *plane = Plane(planeRow, planeCol, 10.0f);
    unsigned int *planeIndices = Plane_Indices(planeRow, planeCol);

    unsigned VBO, VAO, EBO, planeVBO, planeVAO, planeEBO;;

    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);
    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER,sizeof(float) * row * rowWidth * FLOATPERVERTEX, sphere,GL_STATIC_DRAW);
    glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE, FLOATPERVERTEX * sizeof(float),(void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, FLOATPERVERTEX * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(2);
    glGenBuffers(1, &EBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(unsigned int) * indexCount, sphereIndices, GL_STATIC_DRAW);

    //plane
    glGenVertexArrays(1, &planeVAO);
    glBindVertexArray(planeVAO);
    glGenBuffers(1, &planeVBO);
    glBindBuffer(GL_ARRAY_BUFFER, planeVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * planeRow * planeCol * FLOATPERVERTEX, plane, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, FLOATPERVERTEX * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, FLOATPERVERTEX * sizeof(float), (void*)(3 * sizeof(float)));
    glGenBuffers(1, &planeEBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, planeEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(unsigned int) * planeIndexCount, planeIndices, GL_STATIC_DRAW);
    glEnableVertexAttribArray(2);

    free(sphere);
    free(sphereIndices);
    free(plane);
    free(planeIndices);

    int colorLoc = glGetUniformLocation(shaderLink, "uColor");
    int cameraLoc = glGetUniformLocation(shaderLink, "cameraPosition");

    int modelLoc = glGetUniformLocation(shaderLink, "model");
    int projectionLoc = glGetUniformLocation(shaderLink, "projection");
    int viewLoc = glGetUniformLocation(shaderLink, "view");

    mat4 model = Matrix_Identity();

    vec3 cameraPosition = {0,0,3};
    vec3 cameraTarget = {0.0f, 0.0f, 0.0f};
    double xpos, ypos;
    double preXpos = RESOLUTION_X / 2.0;
    double preYpos = RESOLUTION_Y / 2.0;
    double changeXpos, changeYpos;
    int cursorLock = 0;
    float theta = PI / 3.0f;
    float phi = 0.0f;

    unsigned int skyboxID = LoadCubemap();

    while(!glfwWindowShouldClose(window))
    {
        glfwGetCursorPos(window, &xpos, &ypos);
        changeXpos = xpos - preXpos;
        changeYpos = ypos - preYpos;
        preXpos = xpos;
        preYpos = ypos;
        if(glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS)
        {
            if(!cursorLock)
            {
                cursorLock = 1;
                glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
            }
        }
        else
        {
            cursorLock = 0;
            glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
        }

        if(cursorLock)
        {
            phi += (float)changeXpos * 0.0025f;
            theta -= (float)changeYpos * 0.0025f;
            if(theta < 0.1f)
            {
                theta = 0.1f;
            }
            if(theta > PI - 0.1f)
            {
                theta = PI - 0.1f;
            }
            printf("Position X: %f, Position Y: %f Change X: %f, Change Y: %f\n", xpos, ypos, changeXpos, changeYpos);
        }

        cameraPosition.x = 3.0f * sinf(theta) * cosf(phi) + cameraTarget.x;
        cameraPosition.y = 3.0f *cosf(theta) + cameraTarget.y;
        cameraPosition.z = 3.0f * sinf(phi) * sinf(theta) + cameraTarget.z;

        glClearColor(0.3f, 0.1f, 0.9f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glUseProgram(shaderLink);
        glUniform3f(cameraLoc, cameraPosition.x, cameraPosition.y, cameraPosition.z);

        mat4 projection = Matrix_Perspective(0.785f, (float)RESOLUTION_X/RESOLUTION_Y, .3f, 100);
        mat4 view = Look_At(cameraPosition, cameraTarget);
        model = Matrix_Identity();

        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, model.m);
        glUniformMatrix4fv(viewLoc, 1, GL_FALSE, view.m);
        glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, projection.m);

        //Sphere Generation
        glBindVertexArray(VAO);

        glUniform3f(colorLoc, 0.0f, 1.0f, 1.0f);

        glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, 0);

        model = Matrix_Translate(0.0f, -1.0f, 0.0f);
        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, model.m);

        //Plane Generation
        glBindVertexArray(planeVAO);

        glUniform3f(colorLoc, 0.2f, 0.7f, 0.2f);

        glDrawElements(GL_TRIANGLES, planeIndexCount, GL_UNSIGNED_INT, 0);
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    return 0;
}

void framebuffer(GLFWwindow* window, int width, int height)
{
    glViewport(0,0,width, height);
}
