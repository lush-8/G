#version 330 core

layout (location = 0) in vec3 vertex;
layout (location = 1) in vec3 normal;
layout (location = 2) in vec3 color;
layout (location = 3) in vec2 texCoord;

out vec4 frontColor;
out vec2 vtexCoord;

uniform mat4 modelViewProjectionMatrix;
uniform mat3 normalMatrix;

// +++++++++++++++++++++++++++++++++++++++++

// Solar System constants (Sun + 8 planets)
// Some data approximated from NASA Planetary Fact Sheet

const int NUM_BODIES = 9;  // Sun + 8 planets


// fake radii
const float bodyRadii[NUM_BODIES] = float[NUM_BODIES](
    1.6,  // Sun
    0.3,  // Mercury
    0.5,  // Venus
    0.5,  // Earth
    0.3,  // Mars
    1.3,  // Jupiter
    1.2,  // Saturn
    0.7,  // Uranus
    0.7   // Neptune
);
 

// Rotational angular speeds (radians/second)
const float bodyRotAngularSpeed[NUM_BODIES] = float[NUM_BODIES](
    2.0 * 3.1415926 / (25.05 * 86400.0),    // Sun (~25 Earth days at equator)
    2.0 * 3.1415926 / (58.646 * 86400.0),   // Mercury
    -2.0 * 3.1415926 / (243.025 * 86400.0), // Venus (retrograde)
    2.0 * 3.1415926 / (0.997 * 86400.0),    // Earth
    2.0 * 3.1415926 / (1.026 * 86400.0),    // Mars
    2.0 * 3.1415926 / (0.4135 * 86400.0),   // Jupiter
    2.0 * 3.1415926 / (0.444 * 86400.0),    // Saturn
    -2.0 * 3.1415926 / (0.718 * 86400.0),   // Uranus (retrograde)
    2.0 * 3.1415926 / (0.671 * 86400.0)     // Neptune
);

// Orbital angular speeds (radians/second)
const float bodyOrbitalAngularSpeed[NUM_BODIES] = float[NUM_BODIES](
    0.0,                                      // Sun (stationary at center)
    2.0 * 3.1415926 / (87.97 * 86400.0),     // Mercury
    2.0 * 3.1415926 / (224.70 * 86400.0),    // Venus
    2.0 * 3.1415926 / (365.256 * 86400.0),   // Earth
    2.0 * 3.1415926 / (686.98 * 86400.0),    // Mars
    2.0 * 3.1415926 / (4332.59 * 86400.0),   // Jupiter
    2.0 * 3.1415926 / (10759.22 * 86400.0),  // Saturn
    2.0 * 3.1415926 / (30688.5 * 86400.0),   // Uranus
    2.0 * 3.1415926 / (60182.0 * 86400.0)    // Neptune
);

// Fake orbital distances from the Sun 
const float bodySunDistance[NUM_BODIES] = float[NUM_BODIES](
    0.0,   // Sun
    3.2,   // Mercury
    4.0,   // Venus
    5.0,   // Earth
    6.2,   // Mars
    8.0,   // Jupiter
    12.0,  // Saturn
    17.0,  // Uranus
    24.0   // Neptune
);

// RGB colors 
const vec3 bodyColors[NUM_BODIES] = vec3[NUM_BODIES](
    vec3(1.0, 0.9, 0.6),   // Sun  bright yellow-white
    vec3(0.5, 0.5, 0.5),   // Mercury  gray
    vec3(0.9, 0.8, 0.6),   // Venus  pale yellow
    vec3(0.2, 0.4, 1.0),   // Earth  blue oceans + white clouds
    vec3(0.8, 0.4, 0.3),   // Mars  reddish
    vec3(0.9, 0.8, 0.6),   // Jupiter  light tan/orange
    vec3(0.8, 0.7, 0.5),   // Saturn  pale yellow/beige
    vec3(0.6, 0.8, 0.9),   // Uranus  light blue-green
    vec3(0.4, 0.6, 0.9)    // Neptune  deep blue
);


// +++++++++++++++++++++++++++++++++++++++++

const int NUM_VERTS_SPHERE = 960 ;

uniform float time ;

const float TIME_SCALE = 1e7 ;

uniform mat4 modelViewMatrix ;

void main()
{
    int id = (gl_VertexID)/NUM_VERTS_SPHERE ;
    float r = bodyRadii[id] ;
    float d = bodySunDistance[id] ;
    float ang_speed = bodyOrbitalAngularSpeed[id] ;

    vec3 pos = vertex ;

    pos += vec3(-4.0*id, 0, 0) ; 
    
    pos *= r ;

    pos += vec3(d, 0, 0) ; 

    float angle = ang_speed*time*TIME_SCALE ;
    mat3 rotate = mat3(vec3(cos(angle), 0, -sin(angle)), vec3(0, 1, 0), vec3(sin(angle), 0, cos(angle))) ;         
    pos = rotate*pos ; 
    
    pos += vec3(16, 0, 0) ;

    vec3 sun_pos = vec3(16, 0, 0) ;
    float diffuse ;

    vec3 N = normalize(rotate*normal);            
    vec3 L = normalize(sun_pos - pos);

    if (id == 0) {
        diffuse = 1 ;
    }
    else {
        diffuse = max(dot(N, L), 0) ;
    }
    
    frontColor = vec4(bodyColors[id], 1)*diffuse ;
    vtexCoord = texCoord;
    gl_Position = modelViewProjectionMatrix * vec4(pos, 1.0);
}