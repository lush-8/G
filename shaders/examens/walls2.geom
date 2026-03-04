#version 330 core
        
layout(triangles) in;
layout(triangle_strip, max_vertices = 36) out;

in vec4 vfrontColor[];
out vec4 gfrontColor;

uniform mat4 modelViewProjectionMatrix ;
uniform mat4 modelViewMatrix ;
uniform vec3 boundingBoxMin ;
uniform vec3 boundingBoxMax ;

void main( void )
{
    vec4 camPosObj = inverse(modelViewMatrix)*vec4(0, 0, 0, 1) ;
    vec3 camPos = camPosObj.xyz/camPosObj.w ;

	bool inside = all(greaterThanEqual(camPos, boundingBoxMin)) && all(lessThanEqual(camPos, boundingBoxMax)) ;
    
    float multiplier = inside ? 2.0 : 1.0 ;

	for( int i = 0 ; i < 3 ; i++ )
	{
		gfrontColor = vfrontColor[i]*multiplier;
		gl_Position = gl_in[i].gl_Position;
		EmitVertex();
	}
    EndPrimitive();

	if (gl_PrimitiveIDIn == 0) {
		vec3 min = boundingBoxMin ;
		vec3 max = boundingBoxMax ;

		gfrontColor = vec4(1, 0, 0, 1) ;
		gl_Position = modelViewProjectionMatrix*vec4(min.x, min.y, max.z, 1) ;
		EmitVertex() ;
		gl_Position = modelViewProjectionMatrix*vec4(min.x, max.y, max.z, 1) ;
		EmitVertex() ;
		gl_Position = modelViewProjectionMatrix*vec4(min.x, min.y, min.z, 1) ;
		EmitVertex() ;
		gl_Position = modelViewProjectionMatrix*vec4(min.x, max.y, min.z, 1) ;
		EmitVertex() ;
		EndPrimitive() ;

        gfrontColor = vec4(1, 0, 0, 1) ;
        gl_Position = modelViewProjectionMatrix*vec4(max.x, min.y, max.z, 1) ; 
		EmitVertex() ;
        gl_Position = modelViewProjectionMatrix*vec4(max.x, max.y, max.z, 1) ; 
		EmitVertex() ;
        gl_Position = modelViewProjectionMatrix*vec4(max.x, min.y, min.z, 1) ; 
		EmitVertex() ;
        gl_Position = modelViewProjectionMatrix*vec4(max.x, max.y, min.z, 1) ; 
		EmitVertex() ;
        EndPrimitive() ;

		gfrontColor = vec4(0, 1, 0, 1) ;
        gl_Position = modelViewProjectionMatrix*vec4(min.x, min.y, max.z, 1) ; 
		EmitVertex() ;
        gl_Position = modelViewProjectionMatrix*vec4(max.x, min.y, max.z, 1) ; 
		EmitVertex() ;
        gl_Position = modelViewProjectionMatrix*vec4(min.x, min.y, min.z, 1) ; 
		EmitVertex() ;
        gl_Position = modelViewProjectionMatrix*vec4(max.x, min.y, min.z, 1) ; 
		EmitVertex() ;
        EndPrimitive() ;

        gfrontColor = vec4(0, 0, 1, 1) ;
        gl_Position = modelViewProjectionMatrix * vec4(min.x, min.y, min.z, 1) ; 
		EmitVertex() ;
        gl_Position = modelViewProjectionMatrix * vec4(min.x, max.y, min.z, 1) ; 
		EmitVertex() ;
        gl_Position = modelViewProjectionMatrix * vec4(max.x, min.y, min.z, 1) ; 
		EmitVertex() ;
        gl_Position = modelViewProjectionMatrix * vec4(max.x, max.y, min.z, 1) ; 
		EmitVertex() ;
        EndPrimitive() ;
	}
}