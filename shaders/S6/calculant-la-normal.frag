#version 330 core

in vec4 frontColor;
out vec4 fragColor;

in vec4 vertexColor ;
in vec3 eyeSpacePos ;

void main()
{
    vec3 tangente_x = dFdx(eyeSpacePos) ;
    vec3 tangente_y = dFdy(eyeSpacePos) ;
    vec3 normal = normalize(cross(tangente_x, tangente_y)) ;
    fragColor = vertexColor*normal.z ;
}