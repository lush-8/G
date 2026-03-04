#version 330 core

in vec4 vfrontColor;
out vec4 fragColor;

uniform vec2 mousePos;

void main()
{
    // Calculate distance between this fragment and the mouse cursor
    float dist = distance(gl_FragCoord.xy, mousePos);
    
    // Apply opacity rules:
    // > 100 pixels: 0.025 opacity
    // <= 100 pixels: 0.25 opacity
    float alpha = (dist > 100.0) ? 0.025 : 0.25;
    
    fragColor = vec4(vfrontColor.rgb, alpha);
}