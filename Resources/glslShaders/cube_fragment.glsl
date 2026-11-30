#version 400

in vec3 exColor;
out vec4 fragColor;

void main() {
	fragColor = vec4(exColor[0], exColor[1], exColor[2], 0.3);
}
