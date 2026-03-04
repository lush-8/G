#version 330 core
        
layout(triangles) in;
layout(triangle_strip, max_vertices = 36) out;

in vec3 vNormal[] ;
out vec3 gNormal ;

uniform mat4 modelViewProjectionMatrix ;
uniform float d = 0.5 ;

void emitVertex(vec3 V, vec3 N) {

	gNormal = N ;
	gl_Position = modelViewProjectionMatrix*vec4(V, 1) ;
	EmitVertex() ;
}

vec3 getNormal(vec3 A, vec3 B, vec3 C) {

	vec3 u = B - A ;
	vec3 v = C - A ;
	return normalize(cross(u, v)) ;
}

void drawPrisma(vec3 v0, vec3 v1, vec3 v2, vec3 N) {

	vec3 vA = v0 + d*N ;
	vec3 vB = v1 + d*N ;
	vec3 vC = v2 + d*N ;

	// TOP
	emitVertex(vA, N) ;
	emitVertex(vB, N) ;
	emitVertex(vC, N) ;
	EndPrimitive() ;

	// BOTTOM
	emitVertex(v0, -N) ;
	emitVertex(v1, -N) ;
	emitVertex(v2, -N) ;
	EndPrimitive() ;

	// FACE 1
	vec3 n = getNormal(v0, v1, vA) ;
	emitVertex(v0, n) ;
	emitVertex(vA, n) ;
	emitVertex(v1, n) ;
	emitVertex(vB, n) ;
	EndPrimitive() ;

	// FACE 2
	n = getNormal(v1, v2, vB) ;
	emitVertex(v1, n) ;
	emitVertex(vB, n) ;
	emitVertex(v2, n) ;
	emitVertex(vC, n) ;
	EndPrimitive() ;

	// FACE 3
	n = getNormal(v2, v0, vC) ;
	emitVertex(v2, n) ;
	emitVertex(vC, n) ;
	emitVertex(v0, n) ;
	emitVertex(vA, n) ;
	EndPrimitive() ;
}

void main( void )
{
	vec3 v0 = gl_in[0].gl_Position.xyz ;
	vec3 v1 = gl_in[1].gl_Position.xyz ;
	vec3 v2 = gl_in[2].gl_Position.xyz ;
	vec3 N = normalize((vNormal[0] + vNormal[1] + vNormal[2])/3.0) ;
	drawPrisma(v0, v1, v2, N) ;
}