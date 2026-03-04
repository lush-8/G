#version 330 core
        
layout(triangles) in;
layout(triangle_strip, max_vertices = 36) out;

in vec3 vNormal[] ;

out vec3 gNorm ;
out vec3 gPos ;
out vec2 gTexCoord ;

uniform mat4 modelViewProjectionMatrix ;
uniform float d = 0.1 ;

vec3 getNormal(vec3 A, vec3 B, vec3 C) {

	vec3 u = B - A ;
	vec3 v = C - A ;
	return normalize(cross(u, v)) ;
}

void main( void )
{
	vec3 v0 = gl_in[0].gl_Position.xyz ;
	vec3 v1 = gl_in[1].gl_Position.xyz ;
	vec3 v2 = gl_in[2].gl_Position.xyz ;
	vec3 N = normalize((vNormal[0] + vNormal[1] + vNormal[2])/3.0) ;

	vec3 t0 = v0 + d*N ;
    vec3 t1 = v1 + d*N ;
    vec3 t2 = v2 + d*N ;

	vec3 bottomNormal = -N ;

	gNorm = bottomNormal ; 
	gPos = v0 ;  
	gTexCoord = vec2(0, 0) ; 
    gl_Position = modelViewProjectionMatrix*vec4(v0, 1.0) ; 
	EmitVertex();

	gNorm = bottomNormal ; 
	gPos = v2 ; 
	gTexCoord = vec2(0, 0) ;
    gl_Position = modelViewProjectionMatrix*vec4(v2, 1.0) ; 
	EmitVertex() ;

	gNorm = bottomNormal ; 
	gPos = v1 ; 
	gTexCoord = vec2(0, 0) ;
    gl_Position = modelViewProjectionMatrix*vec4(v1, 1.0) ; 
	EmitVertex() ;
    
    EndPrimitive() ;

	vec3 V[3] = vec3[](v0, v1, v2) ;
    vec3 T[3] = vec3[](t0, t1, t2) ;

    for (int i = 0 ; i < 3 ; ++i) {
        vec3 v_curr = V[i] ;
        vec3 v_next = V[(i + 1)%3] ;
        vec3 t_curr = T[i] ;
        vec3 t_next = T[(i + 1)%3] ;

        vec3 sideNormal = getNormal(v_curr, v_next, t_curr) ;

        // 1. Bottom-Left
        gNorm = sideNormal ; 
		gPos = v_curr ; 
		gTexCoord = vec2(0.0, 0.0) ;
        gl_Position = modelViewProjectionMatrix*vec4(v_curr, 1.0) ; 
		EmitVertex() ;

        // 2. Bottom-Right
        gNorm = sideNormal ; 
		gPos = v_next ; 
		gTexCoord = vec2(1.0, 0.0) ;
        gl_Position = modelViewProjectionMatrix*vec4(v_next, 1.0) ; 
		EmitVertex() ;

        // 3. Top-Left
        gNorm = sideNormal ; 
		gPos = t_curr ; 
		gTexCoord = vec2(0.0, 1.0) ;
        gl_Position = modelViewProjectionMatrix*vec4(t_curr, 1.0) ; 
		EmitVertex() ;

        // 4. Top-Right
        gNorm = sideNormal ; 
		gPos = t_next ; 
		gTexCoord = vec2(1.0, 1.0) ;
        gl_Position = modelViewProjectionMatrix*vec4(t_next, 1.0) ; 
		EmitVertex() ;

        EndPrimitive() ;
	}
}