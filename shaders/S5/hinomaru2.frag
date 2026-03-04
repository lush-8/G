#version 330 core

in vec4 frontColor;
out vec4 fragColor;

in vec2 vtexCoord ;

uniform float r = 0.2 ;
uniform bool classic ;

void main()
{
    const vec2 center = vec2(0.5, 0.5) ;
    const vec4 red = vec4(1, 0, 0, 1) ;
    const vec4 white = vec4(1, 1, 1, 1) ;

    vec2 u = vtexCoord - center ;
    float distSquared = dot(u, u) ;
    float rSquared = r*r ;

    bool inside = (distSquared <= rSquared) ;

    if (inside) {
        fragColor = red ;
    }
    else if (classic) {
        fragColor = white ;
    } 
    else {
        const float phi = radians(180.0)/16 ;
        float theta = atan(u.y, u.x) ;
        float val = mod(theta/phi + 0.5, 2) ;

        if (val < 1) fragColor = red ;
        else fragColor = white ;
    }
}