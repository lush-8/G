#version 330 core
        
layout(triangles) in;
layout(triangle_strip, max_vertices = 36) out;

in vec4 vfrontColor[];
out vec4 gfrontColor;
in vec3 vnormal[] ;

uniform mat4 modelViewProjectionMatrix ;
uniform float time ;

void main( void )
{
	int grup = (17 * gl_PrimitiveIDIn + 19) % 10;

	float raw_move = (time - float(grup)) / 4.0;
    float move = clamp(raw_move * raw_move, 0.0, 1.0);

	// 3. Calculate Triangle Center (Barycenter) for shrinking
    vec3 center = (gl_in[0].gl_Position.xyz + gl_in[1].gl_Position.xyz + gl_in[2].gl_Position.xyz) / 3.0;
    
    // 4. Calculate Face Normal for movement direction
    // (Using per-vertex normals is also possible, but face normal keeps triangle flat)
    vec3 V0 = gl_in[0].gl_Position.xyz;
    vec3 V1 = gl_in[1].gl_Position.xyz;
    vec3 V2 = gl_in[2].gl_Position.xyz;
    vec3 N = normalize(cross(V1 - V0, V2 - V0));

    // Emit vertices
    for(int i = 0; i < 3; i++)
    {
        gfrontColor = vfrontColor[i];
        
        vec3 originalPos = gl_in[i].gl_Position.xyz;
        
        // Effect 1: Shrink towards center (Interpolate position with center) [cite: 244]
        vec3 shrunkenPos = mix(originalPos, center, move);
        
        // Effect 2: Move along normal [cite: 243]
        // "move" is used for distance traveled. 
        vec3 finalPos = shrunkenPos + N * move; 
        
        gl_Position = modelViewProjectionMatrix * vec4(finalPos, 1.0);
        EmitVertex();
    }
    EndPrimitive();
}