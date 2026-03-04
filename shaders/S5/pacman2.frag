#version 330 core

in vec4 frontColor;
out vec4 fragColor;

in vec2 vtexCoord ;

uniform sampler2D colormap ;

void main()
{
    const float gridSize = 15 ;
    vec2 gridPos = vtexCoord*gridSize ;
    ivec2 cell = ivec2(floor(gridPos)) ;
    vec2 cellCoord = fract(gridPos) ;
    int x = cell.x ;
    int y = cell.y ;

    const float subImageWidth = 1/6.0 ;
    const float GHOST_OFFSET = 0 ;
    const float PACMAN_OFFSET = subImageWidth ;
    const float EMPTY_OFFSET = 2*subImageWidth ;
    const float HWALL_OFFSET = 3*subImageWidth ;
    const float CORNER_OFFSET = 4*subImageWidth ;
    const float DOT_OFFSET = 5*subImageWidth ;

    float text = EMPTY_OFFSET ;
    vec2 texCoordLocal = cellCoord ;
    float rotation = 0 ;
    
    bool isTopWall = (y == 14) ;
    bool isBottomWall = (y == 0) ;
    bool isLeftWall = (x == 0) ;
    bool isRightWall = (x == 14) ;

    if (x == 0 && y == 14) {
        text = CORNER_OFFSET ;
        rotation = 3 ;
    }
    else if (x == 14 && y == 14) {
        text = CORNER_OFFSET ;
        rotation = 0 ;
    }
    else if (x == 14 && y == 0) {
        text = CORNER_OFFSET ;
        rotation = 1 ;
    }
    else if (x == 0 && y == 0) {
        text =  CORNER_OFFSET ;
        rotation = 2 ;
    }
    else if (isTopWall || isBottomWall) { 
        text = HWALL_OFFSET ;
        rotation = 0 ;
    }
    else if (isLeftWall || isRightWall) {
        text = HWALL_OFFSET ;
        rotation = 1 ;
    }
    else if ((y == 12 && x >= 2 && x <= 5) || (y == 12 && x >= 9 && x <= 12)) {
        text = HWALL_OFFSET ;
        rotation = 0 ;
    }
    else if ((y == 10 && x >= 2 && x <= 12)) {
        text = HWALL_OFFSET ; 
        rotation = 0 ;
    }
    else if ((x == 7 && y >= 6 && y <= 8)) {
        text = HWALL_OFFSET ;
        rotation = 1 ;
    }
    else if ((y == 5 && x >= 2 && x <= 5) || (y == 5 && x >= 9 && x <= 12)) {
        text = HWALL_OFFSET ;
        rotation = 0 ;
    }
    else if ((x == 3 && y >= 2 && y <= 4) || (x == 11 && y >= 2 && y <= 4)) {
        text = HWALL_OFFSET ;
        rotation = 1.0 ;
    }
    else if (x == 7 && y == 3) {
        text = PACMAN_OFFSET ;
        rotation = 0 ;
    }
    else if (x == 4 && y == 8) {
        text = GHOST_OFFSET ;
    }
    else if (x == 10 && y == 8) {
        text = GHOST_OFFSET ;
    }
    else if (y == 1 || (y == 2 || y == 7 || y == 9 || y == 13) && x >= 2 && x <= 12 && x != 7) {
        text = DOT_OFFSET ;
    }
    else if ((x == 1 || x == 2 || x == 6 || x == 8 || x == 12 || x == 13) && y >= 2 && y <= 13) {
        text = DOT_OFFSET ;
    }
    
    vec2 rotatedCoord = texCoordLocal ;

    if (rotation == 1) rotatedCoord = vec2(1 - texCoordLocal.y, texCoordLocal.x) ;
    else if (rotation == 2) rotatedCoord = vec2(1 - texCoordLocal.x, 1 - texCoordLocal.y) ;
    else if (rotation == 3) rotatedCoord = vec2(texCoordLocal.y, 1 - texCoordLocal.x) ;
    
    vec2 finalTexCoord = vec2(text + rotatedCoord.x*subImageWidth, rotatedCoord.y) ;
    fragColor = texture(colormap, finalTexCoord) ;
}