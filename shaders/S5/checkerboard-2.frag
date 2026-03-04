#version 330 core

in vec4 frontColor;
out vec4 fragColor;

in vec2 vtexCoord ;

uniform float n = 8.0 ;

void main()
{
    int ix = int(floor(vtexCoord.x*n)) ;
    int iy = int(floor(vtexCoord.y*n)) ;

    if ((ix + iy)%2 == 0) fragColor = vec4(0.8) ;
    else fragColor = vec4(0) ;
}