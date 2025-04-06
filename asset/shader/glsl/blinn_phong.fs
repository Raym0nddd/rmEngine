#version 450 core
out vec4 FragColor;

// 输入参数
in VS_OUT {
    vec3 fragPos;
    vec3 normal;
    vec2 uv;
    vec3 tangent;
    vec3 bitangent;
} fs_in;

// 光照参数
struct PointLight {
    vec3 position;
    vec3 color;
    vec3 intensity;
};
uniform int pointLightCount;
uniform PointLight pointLights[5];

struct DirLight {
    vec3 direction;
    vec3 color;
    vec3 intensity;
};
uniform int dirLightCount;
uniform DirLight dirLights[5];

// 相机位置
uniform vec3 viewPos;

// 材质参数
uniform sampler2D texture_diffuse0;
uniform bool use_diffuse = false;
uniform sampler2D texture_normal0;
uniform bool use_normal = false;
uniform sampler2D texture_specular0;
uniform bool use_specular = false;
uniform sampler2D texture_height0;
uniform bool use_height = false;
// TODO：以后可以添加更多的贴图

// 默认的颜色参数
uniform vec3 base_color = vec3(0.3, 0.1, 0.5);

// 环境光
vec3 calculateAmbient() {
    if(use_diffuse)
    {
        vec3 ambientColor = texture(texture_diffuse0, fs_in.uv).rgb;
        return 0.05 * ambientColor;
    }
    else
    {
        return 0.05 * base_color;
    }
}
// 漫反射
vec3 calculateDiffuse(vec3 normal) {
    vec3 diffuse = vec3(0.0);
    
    // 点光源
    for(int i = 0; i < pointLightCount; i++) {
        vec3 lightDir = normalize(pointLights[i].position - fs_in.fragPos);
        float diff = max(0.0, dot(normal, lightDir));
        diffuse += diff * pointLights[i].color * pointLights[i].intensity;
    }

    // 方向光
    for(int i = 0; i < dirLightCount; i++) {
        vec3 lightDir = normalize(-dirLights[i].direction);
        float diff = max(0.0, dot(normal, lightDir));
        diffuse += diff * dirLights[i].color * dirLights[i].intensity;
    }

    if(use_diffuse)
    {
        vec3 diffuseColor = texture(texture_diffuse0, fs_in.uv).rgb;
        diffuse *= diffuseColor;
    }
    else
    {
        diffuse *= base_color;
    }
    return diffuse;
}
// 高光
vec3 calculateSpecular(vec3 normal, vec3 viewDir) {
    vec3 specular = vec3(0.0);
    vec3 halfwayDir;

    // 点光源
    for(int i = 0; i < pointLightCount; i++) {
        vec3 lightDir = normalize(pointLights[i].position - fs_in.fragPos);
        halfwayDir = normalize(lightDir + viewDir);
        // shiness值暂时取32
        float spec = pow(max(0.0, dot(halfwayDir, normal)), 32.0);
        specular += spec * pointLights[i].color * pointLights[i].intensity;
    }

    // 方向光
    for(int i = 0; i < dirLightCount; i++) {
        vec3 lightDir = normalize(-dirLights[i].direction);
        halfwayDir = normalize(lightDir + viewDir);
        float spec = pow(max(0.0, dot(halfwayDir, normal)), 32.0);
        specular += spec * dirLights[i].color * dirLights[i].intensity;
    }

    if(use_specular)
    {
        float specularIntensity = texture(texture_specular0, fs_in.uv).r;
        specular *= specularIntensity;
    }

    return specular;
}

void main()
{
    vec4 baseColor = vec4(base_color, 1.0);
    if(use_diffuse)
    {
        baseColor = texture(texture_diffuse0, fs_in.uv);
    }

    vec3 normal = fs_in.normal;
    if(use_normal)
    {
        normal = texture(texture_normal0, fs_in.uv).rgb;
        normal = normalize(normal * 2.0 - 1.0);
    }

    vec3 viewDir = normalize(viewPos - fs_in.fragPos);
    vec3 ambient = calculateAmbient();
    vec3 diffuse = calculateDiffuse(normal);
    vec3 specular = calculateSpecular(normal, viewDir);

    FragColor = vec4(ambient + diffuse + specular, 1.0);
    // TODO: 目前先采取clamp，后续可以改为HDR
    FragColor = clamp(FragColor, 0.0, 1.0);
}