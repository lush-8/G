#version 330 core

in vec4 frontColor;
out vec4 fragColor;

uniform int n ;

void main()
{
    int line = int(gl_FragCoord.y - 0.5) ;

    if (line%n != 0) discard ;
    fragColor = frontColor;
}