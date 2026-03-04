#version 330 core

in vec2 vtexCoord;
out vec4 fragColor;

uniform sampler2D foot0;
uniform sampler2D foot1;
uniform sampler2D foot2;
uniform sampler2D foot3;

const float R = 80.0;

uniform int layer = 1;

uniform vec2 mousePosition;
uniform bool virtualMouse = false;
uniform float mouseX, mouseY; 

vec2 mouse()
{
	if (virtualMouse) return vec2(mouseX, mouseY);
	else return mousePosition;
}

void main()
{
	float dist = distance(gl_FragCoord.xy, mouse()) ;
	vec4 C = texture(foot0, vtexCoord) ;

	if (dist >= R) {
		fragColor = C ;
	}
	else {
		vec4 D ;

		if (layer == 0) {
			D = texture(foot0, vtexCoord) ;
		}
		else if (layer == 1) {
			D = texture(foot1, vtexCoord) ;
		}
		else if (layer == 2) {
			D = texture(foot2, vtexCoord) ;
		}
		else if (layer == 3) {
			D = texture(foot3, vtexCoord) ;
		}
		fragColor = mix(D, C, dist/R) ;
	}
}