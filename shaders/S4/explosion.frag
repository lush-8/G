#version 330 core

in vec4 frontColor;
out vec4 fragColor;

in vec2 vtexCoord ;

uniform float time ;

uniform sampler2D explosion ;

const float FPS = 30 ;
const int ROWS = 6 ;
const int COLS = 8 ;

void main()
{
    int frameIndex = int(FPS*time)%(ROWS*COLS) ;
    vec2 scale = vec2(1.0/float(COLS), 1.0/float(ROWS)) ;
    int col = frameIndex%COLS ;
    int row = frameIndex/COLS ;
    vec2 offset = vec2(float(col), float(ROWS - 1 - row))*scale ;
    vec2 posTexture = vtexCoord*scale + offset ;
    vec4 colourTexture = texture(explosion, posTexture) ;
    fragColor = colourTexture*colourTexture.a ;
}