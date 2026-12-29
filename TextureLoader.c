#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#include "TextureLoader.h"
#include <glad/glad.h>
#include <stdio.h>

unsigned int LoadCubemap()
{
    unsigned int skyboxID;
    glGenTextures(1, &skyboxID);
    glBindTexture(GL_TEXTURE_CUBE_MAP, skyboxID);

    char path[32];
    int width, height, channels;

    for(int i = 0; i < 6; i++)
    {
        snprintf(path, sizeof(path), "Skybox/%d.png", i);

        unsigned char *face = stbi_load(path, &width, &height, &channels, 0);

        if(face != NULL)
        {
            glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_SRGB8, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, face);
            printf("%d, %d, %d\n", width, height, channels);
        }

        stbi_image_free(face);
    }

    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    return skyboxID;
}
