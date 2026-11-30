#version 330


in vec3 vVertex;

uniform mat4 vModelMatrix;
uniform mat4 vViewMatrix;



void main() {

//	mat4 modelViewMatrix = vViewMatrix * vModelMatrix;
//	gl_Position = modelViewMatrix * vec4(vVertex, 1.0);
	gl_Position = vec4(vVertex, 1.0);
	
//	oColor = vec4(1.0, 0.5, 0.0, 1.0);
}
