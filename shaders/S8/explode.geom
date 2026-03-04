#version 330 core
        
layout(triangles) in;
layout(triangle_strip, max_vertices = 36) out;

in vec4 vfrontColor[];
out vec4 gfrontColor;

in vec3 norm[] ;

uniform mat4 modelViewProjectionMatrix ;

uniform float time ;
const float speed = 0.5 ;

void main( void )
{
	vec3 n = (norm[0] + norm[1] + norm[2])/3.0 ;
	vec4 disp = vec4(speed*time*n, 0) ;

	for( int i = 0 ; i < 3 ; i++ )
	{
		gfrontColor = vfrontColor[i];
		gl_Position = modelViewProjectionMatrix*(gl_in[i].gl_Position + disp) ;
		EmitVertex();
	}
    EndPrimitive();
}