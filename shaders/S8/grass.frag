#version 330 core

in vec3 gNormal ;
in vec3 gPos ;
in vec2 gTexCoord ;

out vec4 fragColor ;

uniform sampler2D grass_side ;
uniform sampler2D grass_top ;

void main()
{
    if (gNormal.z == 0) { 
        vec4 color = texture(grass_side, gTexCoord) ;

        if (color.a < 0.1) discard ;
        fragColor = color ;
    }
    else fragColor = texture(grass_top, 4.0*gPos.xy) ;
}