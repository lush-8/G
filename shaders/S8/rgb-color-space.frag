#version 330 core

in vec4 gfrontColor;
out vec4 fragColor;

in vec2 gtexCoord ;

const vec4 BLACK = vec4(0, 0, 0, 1) ;

uniform int mode ;

void main()
{
    if (mode >= 2) {
        float s = gtexCoord.s ;
        float t = gtexCoord.t ;

        if (s >= 0.05 && s <= 0.95 && t >= 0.05 && t <= 0.95) {
            fragColor = gfrontColor ;
        }
        else fragColor = BLACK ;
    }
    else fragColor = gfrontColor ;
}