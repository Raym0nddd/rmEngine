#version 330 core
out vec4 FragColor;

in VS_OUT {
    vec3 FragPos;
    vec3 Normal;
    vec2 TexCoords;
} fs_in;

uniform sampler2D texture_diffuse0;
uniform sampler2D texture_specular0;

uniform vec3 lightPos;
uniform vec3 lightIntensity;
uniform vec3 viewPos;

// 第一版blinn-phone
void main()
{
    vec3 color = texture(texture_diffuse0, fs_in.TexCoords).rgb;
    // 环境光
    vec3 ambient = 0.5 * color;
    
    // 漫反射
    vec3 lightDir = normalize(lightPos - fs_in.FragPos);
    vec3 normal = normalize(fs_in.Normal);
    float diff = max(0.0, dot(normal, lightDir));
    vec3 diffuse = diff * color;
    
    // 高光
    vec3 viewDir = normalize(viewPos - fs_in.FragPos);
    vec3 halfwayDir = normalize(lightDir + viewDir);
    float spec = pow(max(0.0, dot(halfwayDir, normal)), 32.0);
    vec3 specular = spec * vec3(lightIntensity) * texture(texture_specular0, fs_in.TexCoords).rgb;

    FragColor = vec4((ambient + diffuse + specular), 1.0);
}