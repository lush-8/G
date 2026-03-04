#version 330 core

in vec4 frontColor;
out vec4 fragColor;

in vec2 vtexCoord ;
in vec2 P ;

uniform int mode ;
uniform vec2 p1 = vec2(-3, -8) ;
uniform vec2 p2 = vec2(3, -8) ;
uniform vec2 p3 = vec2(-2, 2) ;
uniform vec2 p4 = vec2(2, 2) ;

uniform sampler2D courtMap ;
uniform sampler2D player1 ;

const float GRID_LINE_WIDTH = 0.05 ;
const float GRID_CELL_SIZE = 1 ;

const float PLAYER_OUTER_RADIUS = 0.5 ;
const float PLAYER_INNER_RADIUS = 0.4 ;

const float PLAYER_TEXTURE_SIZE = 2 ;

bool isOnGridLine(vec2 p) {

    vec2 frac = fract(p/GRID_CELL_SIZE) ;
    return (frac.x < GRID_LINE_WIDTH || frac.y < GRID_LINE_WIDTH) ;
}

vec4 drawPlayerCircle(vec2 pos, vec4 color) {

    float dist = distance(P, pos) ;

    if (dist < PLAYER_INNER_RADIUS) {
        return vec4(1, 1, 1, 1) ;
    }
    else if (dist < PLAYER_OUTER_RADIUS) {
        return vec4(0, 0, 0, 1) ;
    }
    return color ;
}

vec4 drawPlayerTexture(vec2 pos, vec4 color) {

    vec2 offset = P - pos ;

    if (abs(offset.x) < PLAYER_TEXTURE_SIZE/2 && abs(offset.y) < PLAYER_TEXTURE_SIZE/2) {
        vec2 texCoord = (offset + PLAYER_TEXTURE_SIZE/2)/PLAYER_TEXTURE_SIZE ;
        texCoord.s = -texCoord.s ;

        if (pos.y > 0) texCoord.t = 1 - texCoord.t ;
        vec4 playerColor = texture(player1, texCoord) ;

        if (playerColor.r > 0.5 || playerColor.b < 0.5) return playerColor ;
    }
    return color ;
}

void main()
{
    vec4 color = texture(courtMap, vtexCoord) ;

    if (mode == 0) {
        fragColor = color ;
        return ;
    }
    if (mode >= 1) {
        if (isOnGridLine(P)) {
            color.rgb *= 1.2 ;
        }
    }
    if (mode == 2) {
        color = drawPlayerCircle(p1, color) ;
        color = drawPlayerCircle(p2, color) ;
        color = drawPlayerCircle(p3, color) ;
        color = drawPlayerCircle(p4, color) ;
    }
    if (mode == 3) {
        color = drawPlayerTexture(p1, color) ;
        color = drawPlayerTexture(p2, color) ;
        color = drawPlayerTexture(p3, color) ;
        color = drawPlayerTexture(p4, color) ;
    }
    fragColor = color ;
}