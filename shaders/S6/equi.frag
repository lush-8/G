#version 330 core

in vec4 frontColor;
out vec4 fragColor;

in vec3 objectSpacePos ;

uniform sampler2D panorama ;

const float PI = 3.14159265359 ;

void main()
{
    vec3 dir = objectSpacePos ;
    float x = dir.x ;
    float y = dir.y ;
    float z = dir.z ;

    float psi = asin(y) ;
    float theta = atan(z, x) ;

    float s = theta/(2*PI) ;
    float t = psi/PI + 0.5 ;

    fragColor = texture(panorama, vec2(s, t)) ;
}