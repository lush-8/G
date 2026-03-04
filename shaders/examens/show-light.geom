#version 330 core

layout(triangles) in;
layout(triangle_strip, max_vertices = 32) out;

in vec2 vtexCoord[];
in vec4 vfrontColor[];

out vec2 gtexCoord;
out vec4 gfrontColor;

uniform mat4 projectionMatrix ;
uniform vec4 lightPosition ;
uniform float w = 0.3 ;

void main( void ) 
{
    for (int i = 0 ; i < 3 ; ++i) {
        gl_Position = gl_in[i].gl_Position ;
		gfrontColor = vfrontColor[i] ; 
        gtexCoord = vec2(-1.0, -1.0) ; 
        EmitVertex() ;
    }
    EndPrimitive() ;
 
    if (gl_PrimitiveIDIn == 0) {
        vec4 lightClip = projectionMatrix*lightPosition ;

        if (lightClip.w > 0) {
			vec3 lightNDC = lightClip.xyz/lightClip.w ;

            gl_Position = vec4(lightNDC.x - w, lightNDC.y + w, lightNDC.z, 1.0) ;
            gtexCoord = vec2(0, 1) ;
            EmitVertex() ;

            gl_Position = vec4(lightNDC.x + w, lightNDC.y + w, lightNDC.z, 1.0) ;
            gtexCoord = vec2(1, 1) ;
            EmitVertex() ;

            gl_Position = vec4(lightNDC.x - w, lightNDC.y - w, lightNDC.z, 1.0) ;
            gtexCoord = vec2(0, 0) ;
            EmitVertex() ;

            gl_Position = vec4(lightNDC.x + w, lightNDC.y - w, lightNDC.z, 1.0) ;
            gtexCoord = vec2(1, 0) ;
            EmitVertex() ;

            EndPrimitive() ;
		}
    }
}