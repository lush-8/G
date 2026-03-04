#version 330 core

in vec4 frontColor;
out vec4 fragColor;

in vec2 vtexCoord ;

uniform sampler2D colormap ;

vec2 tile(int x, int y) {

    return vec2(x, y)/4.0 ;
}

void main()
{
    vec2 gridSize = vec2(15, 14) ;
    vec2 gridPos = gridSize*vtexCoord ;
    vec2 cell = floor(gridPos) ;
    vec2 cellCoord = fract(gridPos) ;
    float subImage = 1/4.0 ;

    vec2 alien1 = tile(0, 3) ;
    vec2 alien2 = tile(1, 3) ;
    vec2 alien3 = tile(2, 3) ;
    vec2 alien4 = tile(3, 3) ;
    vec2 alien5 = tile(0, 2) ;
    vec2 alien6 = tile(1, 2) ;
    vec2 alien7 = tile(2, 2) ;
    vec2 alien8 = tile(3, 2) ;
    vec2 alien9 = tile(0, 1) ;
    vec2 alien10 = tile(1, 1) ;
    vec2 alien11 = tile(2, 1) ;
    vec2 cannon = tile(3, 1) ;
    vec2 alien12 = tile(0, 0) ;
    vec2 alien13 = tile(1, 0) ;
    vec2 alien14 = tile(2, 0) ;
    vec2 shield = tile(3, 0) ;
 
    vec2 texOffset = vec2(0) ;

    if (0 < cell.x && cell.x < 14 && cell.y == 12) {
        texOffset = alien14 ;
    }
    else if (0 < cell.x && cell.x < 14 && cell.y == 11) {
        texOffset = alien2 ;
    }
    else if (0 < cell.x && cell.x < 14 && cell.y == 10) {
        texOffset = alien6 ;
    }
    else if (0 < cell.x && cell.x < 14 && cell.y == 9) {
        texOffset = alien10 ;
    }
    else if (0 < cell.x && cell.x < 14 && cell.y == 8) {
        texOffset = alien13 ;
    }
    else if (0 < cell.x && cell.x < 14 && cell.y == 7) {
        texOffset = alien1 ;
    }
    else if (0 < cell.x && cell.x < 14 && cell.y == 6) {
        texOffset = alien5 ;
    }
    else if (0 < cell.x && cell.x < 14 && cell.y == 5) {
        texOffset = alien9 ;
    }
    else if (0 < cell.x && cell.x < 14 && cell.y == 4) {
        texOffset = alien12 ;
    }
    else if (cell.y == 2 && (mod(cell.x, 4) == 1)) {
        texOffset = shield ;
    }
    else if (cell.x == 6 && cell.y == 1) {
        texOffset = cannon ;
    }
    else {
        fragColor = vec4(0) ;
        return ;
    }

    vec2 finalvtexCoord = texOffset + cellCoord*subImage ;
    fragColor = texture(colormap, finalvtexCoord) ;
}