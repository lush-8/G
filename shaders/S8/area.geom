#version 330 core
        
layout(triangles) in;
layout(triangle_strip, max_vertices = 36) out;

in vec4 vfrontColor[];
out vec4 gfrontColor;

uniform mat4 projectionMatrix ;

const float areamax = 0.0005 ;

void main( void )
{
	vec3 p0 = (gl_in[0].gl_Position).xyz ;
	vec3 p1 = (gl_in[1].gl_Position).xyz ;
	vec3 p2 = (gl_in[2].gl_Position).xyz ;

	vec3 u = p1 - p0 ;
	vec3 v = p2 - p0 ;

	float area = length(cross(u, v))/2.0 ;
	float t = area/areamax ;

	gfrontColor = mix(vec4(1, 0, 0, 1), vec4(1, 1, 0, 1), clamp(t, 0, 1)) ;
	
	for( int i = 0 ; i < 3 ; i++ )
	{
		gl_Position = projectionMatrix*gl_in[i].gl_Position ;
		EmitVertex() ;
	}
    EndPrimitive() ;
}