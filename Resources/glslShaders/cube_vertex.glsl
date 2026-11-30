#version 400

layout (location = 0) in vec3 inPos;
layout (location = 1) in vec3 inColor;
out vec3 exColor;

uniform mat4 model_matrix;
uniform mat4 view_matrix;

void main() {
	gl_Position = view_matrix * model_matrix * vec4(inPos, 1.0);
	exColor = inColor;
}
