#version 330 core

in vec4 frontColor;
out vec4 fragColor;

in vec2 vtexCoord ;

vec3 color ;

void drawEllipse(vec2 center, float rX, float rY, bool background, vec3 backgroundColor) {

    vec2 relativePos = vtexCoord - center ;
    float distEllipse = (relativePos.x*relativePos.x)/(rX*rX) + (relativePos.y*relativePos.y)/(rY*rY) ;

    if (distEllipse <= 1) {
        if (!background) color = vec3(0.1, 0.1, 0.1) ;
        else color = backgroundColor ;
    }
}

void drawRectangle(vec2 center, float Width, float Height) {

    if (abs(vtexCoord.x - center.x) < Width/2 && abs(vtexCoord.y - center.y) < Height/2) {
        color = vec3(0.1, 0.1, 0.1) ;
    }
}

void main()
{
    vec2 center = vtexCoord - vec2(0.5, 0.5) ;
    float dist = length(center) ;

    const vec3 orange = vec3(1, 0.7, 0) ;
    const vec3 black = vec3(0, 0, 0) ;
    float gradient = smoothstep(0, 0.6, dist) ;
    vec3 backgroundColor = mix(orange, black, gradient) ;
    color = backgroundColor ;

    vec2 centerPumpkin = vec2(0.5, 0.5) ;
    float rX = 0.3 ;
    float rY = 0.3 ;

    drawEllipse(centerPumpkin, rX, rY, false, backgroundColor) ;

    vec2 centerSprout = vec2(0.5, 0.84) ;
    float SproutWidth = 0.06 ;
    float SproutHeight = 0.12 ;

    drawRectangle(centerSprout, SproutWidth, SproutHeight) ;

    rX = 0.08 ;
    rY = 0.08 ;
    vec2 centroOjoIzq = vec2(0.4, 0.6) ;

    drawEllipse(centroOjoIzq, rX, rY, true, backgroundColor) ;

    vec2 centroOjoDer = vec2(0.6, 0.6);
    
    drawEllipse(centroOjoDer, rX, rY, true, backgroundColor) ;

    vec2 centroBocaSup = vec2(0.5, 0.55) ;
    float radioBocaSup = 0.20 ;
    vec2 centroBocaInf = vec2(0.5, 0.5) ;
    float radioBocaInf = 0.2 ;

    float distanciaBocaSup = distance(vtexCoord, centroBocaSup);
    float distanciaBocaInf = distance(vtexCoord, centroBocaInf);
    
    if (distanciaBocaSup > radioBocaSup && distanciaBocaInf < radioBocaInf) {
        color = backgroundColor; 
    }
    fragColor = vec4(color, 1.0) ;
}