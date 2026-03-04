#version 330 core

in vec4 frontColor;
out vec4 fragColor;

uniform float time ;

uniform sampler2D spiral ;

in vec2 vtexCoord ;

const float PI = 3.141592 ;

uniform int mult = 2 ;

void main()
{
    float angle = 2*PI*sin(0.3*time) ;

    mat2 R = mat2(vec2(cos(angle), sin(angle)), vec2(-sin(angle), cos(angle))) ;
    
    vec2 tiled = fract(mult*vtexCoord) ;

    vec2 rotated = R*(tiled - 0.5) + 0.5 ;
    rotated = clamp(rotated, 0, 1) ;

    fragColor = texture(spiral, rotated);
}