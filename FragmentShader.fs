#version 330

uniform vec3 uColor;
uniform vec3 cameraPosition;

in vec3 yColor;
in vec3 o_normal;
in vec3 worldPosition;

out vec4 finalColor;


void main()
{
    vec3 lightDir = normalize(vec3(0.5,0.5,-0.5));
    vec3 normals = normalize(o_normal);

    float ambientFactor = .25;
    vec3 ambient = uColor * ambientFactor;

    float diffFactor = max(dot(normals, lightDir), 0.0)  * (1.0 - ambientFactor);

    //specular
    vec3 viewDir = normalize(cameraPosition - worldPosition);
    vec3 halfVec = normalize(viewDir + lightDir);
    float NdotH = pow(max(dot(normals, halfVec), 0.0), 1024.0);
    vec3 specular = NdotH * vec3(1,1,1);

    vec3 result = uColor * diffFactor + ambient + specular;
    finalColor = vec4(result, 1.0);
}
