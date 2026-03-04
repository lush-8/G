#version 330 core
        
layout(triangles) in;
layout(triangle_strip, max_vertices = 36) out;

in vec4 vfrontColor[];
out vec4 gfrontColor;

in vec3 vert[] ;

uniform mat4 modelViewProjectionMatrix ;

uniform vec3 boundingBoxMin ;
uniform vec3 boundingBoxMax ;

void main( void )
{
	for( int i = 0 ; i < 3 ; i++ )
	{
		gfrontColor = vfrontColor[i];
		gl_Position = gl_in[i].gl_Position;
		EmitVertex();
	}
    EndPrimitive();

	gfrontColor = vec4(0) ;

	for (int i = 0 ; i < 3 ; ++i) {
		vec3 v = vert[i] ;
		v.y = boundingBoxMin.y ;
		gl_Position = modelViewProjectionMatrix*vec4(v, 1) ;
		EmitVertex() ;
	}
	EndPrimitive() ;

	if (gl_PrimitiveIDIn == 0) {
		gfrontColor = vec4(0, 1, 1, 1) ;
		vec3 C = (boundingBoxMax + boundingBoxMin)/2 ;
		float R = length(boundingBoxMax - boundingBoxMin)/2 ;
		float y = boundingBoxMin.y - 0.01 ;

		vec3 p0 = vec3(C.x - R, y, C.z - R) ;
		vec3 p1 = vec3(C.x + R, y, C.z - R) ;
		vec3 p2 = vec3(C.x - R, y, C.z + R) ;
		vec3 p3 = vec3(C.x + R, y, C.z + R) ;

		gl_Position = modelViewProjectionMatrix*vec4(p0, 1) ;
		EmitVertex() ;
		gl_Position = modelViewProjectionMatrix*vec4(p1, 1) ;
		EmitVertex() ;
		gl_Position = modelViewProjectionMatrix*vec4(p2, 1) ;
		EmitVertex() ;
		gl_Position = modelViewProjectionMatrix*vec4(p3, 1) ;
		EmitVertex() ;
	}
	EndPrimitive() ;
}