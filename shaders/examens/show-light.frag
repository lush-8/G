#version 330 core

in vec2 gtexCoord;
in vec4 gfrontColor;

out vec4 fragColor;

uniform sampler2D colorMap ;

void main() 
{
    if (gtexCoord.s >= 0.0 && gtexCoord.t >= 0.0) {
        vec4 texColor = texture(colorMap, gtexCoord) ;
        fragColor = texColor*texColor.a ;

        if (texColor.a < 0.1) discard ;
    } 
    else {
        fragColor = gfrontColor ;
    }
}