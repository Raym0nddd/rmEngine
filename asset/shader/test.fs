#version 450
out vec4 FragColor;

// 输入参数
in VS_OUT {
    vec3 fragPos;
    vec3 normal;
    vec2 uv;
    vec3 tangent;
    vec3 bitangent;
} fs_in;

uniform sampler2D texture_diffuse0;
uniform sampler2D texture_specular0;

struct DirLight {
    vec3 direction;
    vec3 color;
    vec3 intensity;
};
uniform int dirLightCount;
uniform DirLight dirLights[5];

uniform vec3 viewPos;

void main()
{
    vec4 base_color = texture(texture_diffuse0, fs_in.uv);
    // 环境光（默认白光，且不考虑多个颜色光的情况）
    vec3 ambient = 0.05 * base_color.rgb;

    // 漫反射
    vec3 diffuse = vec3(0.0);
    for(int i = 0; i < dirLightCount; i++) {
        vec3 lightDir = normalize(-dirLights[i].direction);
        float diff = max(0.0, dot(fs_in.normal, lightDir));
        diffuse += diff * dirLights[i].color * dirLights[i].intensity;
    }
    diffuse *= base_color.rgb;

    // 镜面反射
    float specular_intensity = texture(texture_specular0, fs_in.uv).r;
    vec3 viewDir = normalize(fs_in.fragPos - viewPos);
    vec3 specular = vec3(0.0);
    for(int i = 0; i < dirLightCount; i++) {
        vec3 lightDir = normalize(-dirLights[i].direction);
        vec3 halfwayDir = normalize(lightDir + viewDir);
        // shininess = 32.0; // 高光的强度，越大越亮
        float spec = pow(max(dot(fs_in.normal, halfwayDir), 0.0), 32.0);
        specular += spec * dirLights[i].color * specular_intensity;
    }

    // 计算最终颜色
    vec3 finalColor = ambient + diffuse + specular;
    FragColor = vec4(finalColor, 1.0);
    // FragColor = base_color;
}