#version 330 core

in vec4 frontColor;
out vec4 fragColor;
in vec2 vtexCoord ;

uniform sampler2D colorMap ;

void main()
{
    vec2 Q = (vtexCoord - vec2(0.5))*2.0 ;
    
    float r = length(Q) ;

    float r_prime = r + 0.22*pow(r, 3) + 0.24*pow(r, 5) ;

    vec2 Q_prime = (r > 0.0) ? (Q/r)*r_prime : Q ;

    vec2 st_prime = (Q_prime/2.0) + vec2(0.5) ;

    if (st_prime.s >= 0.0 && st_prime.s <= 1.0 && st_prime.t >= 0.0 && st_prime.t <= 1.0) {
        fragColor = texture(colorMap, st_prime) ;
    }
    else fragColor = vec4(0.0) ; 
}