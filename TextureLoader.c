#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#include "TextureLoader.h"
#include <glad/glad.h>
#include <stdio.h>

unsigned int LoadCubemap()
{
    unsigned int skyboxID; glGenTextures(1, &skyboxID);
    glBindTexture(GL_TEXTURE_CUBE_MAP, skyboxID);
    char path[32];
    for(int i = 0; i < 6; i++)
    {
        snprintf(path, sizeof(path), "Skybox/%d.png", i);
        printf("%s", path);
    }
}
