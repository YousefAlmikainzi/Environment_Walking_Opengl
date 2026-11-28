#version 330

layout(location = 0) in vec3 vertexPosition;
layout(location = 2) in vec3 vertexNormal;

uniform mat4 model;
uniform mat4 projection;
uniform mat4 view;

out vec3 o_normal;
out vec3 worldPosition;

void main()
{
    o_normal = normalize(vertexNormal);
    worldPosition = vec3(model * vec4(vertexPosition, 1.0));
    gl_Position = projection * view * model * vec4(vertexPosition, 1.0);
}
