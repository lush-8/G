#version 330 core

in vec4 frontColor;
out vec4 fragColor;

in vec2 vtexCoord ;

uniform float n = 8 ;

void main()
{
    int celdaX = int(floor(vtexCoord.x*n)) ;
    int celdaY = int(floor(vtexCoord.y*n)) ;

    if ((celdaX + celdaY)%2 == 0) fragColor = vec4(0.8, 0.8, 0.8, 0) ;
    else fragColor = vec4(0) ;
}