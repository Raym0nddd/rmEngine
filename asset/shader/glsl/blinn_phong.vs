#version 450 core
layout(location = 0) in vec3 pos;
layout(location = 1) in vec3 normal;
layout(location = 2) in vec2 uv;
layout(location = 3) in vec3 tangent;
layout(location = 4) in vec3 bitangent;

// 接口块
out VS_OUT {
    vec3 fragPos;
    vec3 normal;
    vec2 uv;
    vec3 tangent;
    vec3 bitangent;
} vs_out;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    vs_out.fragPos = vec3(model * vec4(pos, 1.0));
    // 法线矩阵：model矩阵的3*3子矩阵的逆转置矩阵
    mat3 normalMatrix = transpose(inverse(mat3(model)));
    vs_out.normal = normalMatrix * normal;
    vs_out.uv = uv;
    vs_out.tangent = normalMatrix * tangent;
    vs_out.bitangent = normalMatrix * bitangent;
    gl_Position = projection * view * model * vec4(pos, 1.0);
}