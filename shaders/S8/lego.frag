#version 330 core

in vec4 gfrontColor ;
in vec3 gNormal ;
in vec2 gTexCoord ;

out vec4 fragColor ;

uniform sampler2D lego ; 

void main()
{
    float L = normalize(gNormal).z ; 
    vec4 C = gfrontColor ; 

    if (gTexCoord.x >= 0.0) {
        C *= texture(lego, gTexCoord) ;
    }
    fragColor = C*L ;
}