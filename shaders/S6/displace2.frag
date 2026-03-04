#version 330 core

in vec4 frontColor;
out vec4 fragColor;

in vec2 vtexCoord ;

uniform sampler2D heightMap ;

uniform float smoothness ;

uniform mat3 normalMatrix ;

void main()
{
    const float epsilon = 1/128.0 ;
    float h = texture(heightMap, vtexCoord).r ;
    float hx = texture(heightMap, vtexCoord + vec2(epsilon, 0)).r ;
    float hy = texture(heightMap, vtexCoord + vec2(0, epsilon)).r ;
    vec2 G = vec2((hx - h)/epsilon, (hy - h)/epsilon) ;
    vec3 normalObjectSpace = normalize(vec3(-G.x, -G.y, smoothness)) ;
    vec3 N = normalize(normalMatrix*normalObjectSpace) ;
    fragColor = vec4(N.z) ;
}