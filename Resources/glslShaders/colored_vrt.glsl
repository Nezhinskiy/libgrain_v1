#version 330



// Inputs

in vec3 vVertex;
in vec2 vUV;
in vec4 vVertexColor;


// Outputs

smooth out vec2 vFragUV;
smooth out vec4 vFragVertexColor;



// Uniforms

uniform mat4 vModelMatrix;
uniform mat4 vViewMatrix;

uniform vec2 vOrigin = vec2(0.0, 0.0);
uniform vec2 vScale = vec2(1.0, 1.0);
uniform float vRotation = 0.0;



void main() {

	vFragUV = vUV;
//	vFragVertexColor = vVertexColor;

/*
	float radian = vRotation * 0.0174532925199433;
	float cosRadian = cos(radian);
	float sinRadian = sin(radian);
	
	vec2 vertex = vVertex * vScale;
	vec2 rotatedVertex = vec2(vertex.x * cosRadian - vertex.y * sinRadian, vertex.x * sinRadian + vertex.y * cosRadian);
	vertex = rotatedVertex + vOrigin;

//	mat4 modelViewMatrix = vViewMatrix * vModelMatrix;
//	gl_Position = modelViewMatrix * vec4(vertex, 0.0, 1.0);*/
	
	gl_Position = vec4(vVertex, 1.0);
}

