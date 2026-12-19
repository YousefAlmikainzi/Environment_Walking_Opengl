 #version 330

uniform vec3 uColor;
uniform vec3 cameraPosition;

in vec3 yColor;
in vec3 o_normal;
in vec3 worldPosition;

out vec4 finalColor;

float remap(float x, float a, float b, float c, float d)
{
    return mix(c, d, (x - a) / (b - a));
}

void main()
{
    vec3 normals = normalize(o_normal);
    vec3 color = pow(uColor, vec3(2.2));
    //lightning and ambient
    vec3 lightDir = normalize(vec3(0.5,0.5,-0.5));
    //float ambientFactor = .25;
    //vec3 ambient = uColor * ambientFactor;
    float diffFactor = max(dot(normals, lightDir), 0.0);

    //specular
    vec3 viewDir = normalize(cameraPosition - worldPosition);
    vec3 halfVec = normalize(viewDir + lightDir);
    float NdotH = pow(max(dot(normals, halfVec), 0.0), 1024.0);
    vec3 specular = NdotH * vec3(1,1,1);

    //hemi
    vec3 skyColor = pow(vec3(0.1, 0.3, 1.0), vec3(2.2));
    vec3 groundColor = pow(vec3(0.65, 0.50, 0.38), vec3(2.2));
    float hemiMix = remap(normals.y, -1, 1, 0, 1);
    vec3 hemi = mix(groundColor, skyColor, hemiMix);
    vec3 hemiWColor = hemi * color;

    //Fresnel
    float fresnel = pow(1 - max(dot(normals, viewDir), 0), 4);
    vec3 fresnelFinal = vec3(fresnel) * skyColor;

    float cutOff = .7;
    vec3 diffuseColor = color * diffFactor;
    vec3 result = pow((diffuseColor * cutOff) + (hemiWColor * (1 - cutOff)) + specular + fresnelFinal, vec3(1.0 / 2.2));
    finalColor = vec4(result, 1.0);
}
