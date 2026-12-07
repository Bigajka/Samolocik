#version 330 core

in vec3 FragPos;
in vec3 Normal;
in vec3 ObjectColor;
in vec2 TexCoords;

out vec4 FragColor;

uniform vec3 viewPos;
uniform vec3 uColor;
uniform sampler2D uTexture;

void main()
{
    vec3 lightPos = vec3(0.0, 5.5, 0.0); // światło pod żyrandolem
    vec3 lightColor = vec3(1.0, 0.98, 0.94);

    // Ambient
    float ambientStrength = 0.42;
    vec3 ambient = ambientStrength * lightColor;

    // Diffuse
    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(lightPos - FragPos);
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = diff * lightColor;

    // Specular
    float specularStrength = 0.25;
    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 reflectDir = reflect(-lightDir, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32);
    vec3 specular = specularStrength * spec * lightColor;

    vec3 texColor = texture(uTexture, TexCoords).rgb;
    vec3 result = (ambient + diffuse + specular) * texColor * ObjectColor * uColor;
    FragColor = vec4(result, 1.0);
}
