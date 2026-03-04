#version 330 core

in vec4 frontColor;
in vec2 vtexCoord;

out vec4 fragColor;

in vec3 N ; 

uniform float time ;
uniform sampler2D window ;      
uniform sampler2D palm1 ;      
uniform sampler2D background2 ;

void main()
{
    vec4 finestra = texture(window, vtexCoord) ;
    
    if (finestra.a == 1.0) {
        fragColor = finestra ;
    }
    else {
        vec2 palmCoord = vtexCoord + 0.25*N.xy + vec2(0.1*sin(2.0*time)*vtexCoord.t, 0) ;
        vec4 palmera = texture(palm1, palmCoord) ;

        if (palmera.a >= 0.5) {
            fragColor = palmera ;
        }
        else {
            vec2 backgroundCoord = vtexCoord + 0.5*N.xy ;
            fragColor = texture(background2, backgroundCoord) ;
        }
    }
}