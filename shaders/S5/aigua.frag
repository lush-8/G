#version 330 core

in vec4 frontColor;
out vec4 fragColor;

in vec2 vtexCoord ;

uniform sampler2D fons ;
uniform sampler2D noise1 ;

uniform float time = 0 ;

void main()
{
    vec2 coordRuido = vtexCoord + vec2(0.08*time, 0.07*time) ;
    vec4 ruido = texture(noise1, coordRuido) ;
    vec2 perturbation = ruido.rg*vec2(0.003, -0.005) ;
    vec2 finalCoord = vtexCoord + perturbation ;
    fragColor = texture(fons, finalCoord) ;
}