#version 330 core

in vec3 vNormal;
out vec4 fragColor;

void main() 
{
    vec3 N = normalize(vNormal);
    
    vec3 color = (N + 1.0) / 2.0;
    
    fragColor = vec4(color, 1.0);
}