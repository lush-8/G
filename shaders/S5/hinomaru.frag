#version 330 core

in vec4 frontColor;
out vec4 fragColor;

in vec2 vtexCoord ;

uniform float r = 0.2 ;
uniform float edgeWidth = 0 ;

void main()
{
    const vec2 center = vec2(0.5, 0.5) ;
    const vec4 red = vec4(1, 0, 0, 1) ;
    const vec4 white = vec4(1, 1, 1, 1) ;

    float dist = length(vtexCoord - center) ;

    if (false) {
        if (pow(dist, 2) <= r*r) {
            fragColor = red ;
        }
        else fragColor = white ;
    }
    else { // anti-aliasing
        float t = smoothstep(r - edgeWidth, r + edgeWidth, dist) ;
        fragColor = mix(red, white, t) ;
    }
}