#version 330 core

in vec4 frontColor;
out vec4 fragColor;

in vec2 vtexCoord ;

uniform float time ;

uniform sampler2D sampler ;

void main()
{
    const vec2 centroOjo = vec2(0.393, 0.652) ;
    const vec2 offsetBoca = vec2(0.057, -0.172) ; 
    const float radioOjo = 0.025 ;

    vec2 coordText = vtexCoord ;

    if (fract(time) > 0.5) {
        float dist = distance(vtexCoord, centroOjo) ;

        if (dist <= radioOjo) {
            coordText = vtexCoord + offsetBoca ;
        }
    }
    fragColor = texture(sampler, coordText) ;
}