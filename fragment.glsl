#version 330 core

out vec4 FragColor;

in vec3 Normal;
in vec3 FragPos;

uniform vec3 lightPos;

void main()
{
    vec3 color = vec3(0.2, 0.6, 1.0);   // blue cube
    vec3 lightColor = vec3(1.0, 1.0, 1.0);

    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(lightPos - FragPos);

    float diff = max(dot(norm,lightDir),0.0);

    // beautiful glowing highlight
    float glow = pow(diff, 3.0);

    vec3 result = (0.1 + diff + glow) * color;
    FragColor = vec4(result,1.0);
}
