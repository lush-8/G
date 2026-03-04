#version 330 core

in vec4 frontColor;
out vec4 fragColor;

in float ndc_x ;

uniform float time ;

void main()
{
    if ((ndc_x + 1)/2 <= time/2) fragColor = vec4(0, 0, 1, 1) ;
    else discard ;
}