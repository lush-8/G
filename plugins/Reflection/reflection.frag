#version 330 core

out vec4 fragColor;

uniform sampler2D colorMap;
uniform float SIZE;

const int W = 4; 

void main()
{
    vec2 st = (gl_FragCoord.xy - vec2(0.5)) / SIZE;

    fragColor = texture2D(colorMap, st) * vec4(0.8, 0.8, 0.8, 1);
}