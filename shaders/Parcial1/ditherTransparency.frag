#version 330 core

in vec4 frontColor;
out vec4 fragColor;

in float diagonal ;
in float dist ;

uniform float thresholdDistanceRatio = 0.25 ;
uniform int mode = 0 ;
uniform int n = 4 ;

uniform sampler2D ditherTexture ;

in vec2 vtexCoord ;

void main()
{
    if (dist <= diagonal*thresholdDistanceRatio) { 
        if (mode == 0) {
            ivec2 pixel = ivec2(gl_FragCoord.xy) ;
            int bx = pixel.x/n ;
            int by = pixel.y/n ;

            if (bx%2 == 0 && by%2 == 0) discard ;
        }
        else if (mode == 1) {
            vec2 uv = (gl_FragCoord.xy/256)*float(n) ;
            vec4 t = texture(ditherTexture, uv) ;

            if (t.r <= 0.6) discard ;
        }
    }
    fragColor = frontColor;
}