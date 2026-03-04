#version 330 core

layout (location = 0) in vec3 vertex;

uniform mat4 projectionViewMatrix ;
uniform mat4 modelMatrix ;

void main() 
{
    gl_Position = projectionViewMatrix*modelMatrix*vec4(vertex, 1.0) ;
}