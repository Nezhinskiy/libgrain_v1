#version 330



// Constants

#define DRAW_COLOR_MODE_SINGLE		1
#define DRAW_COLOR_MODE_PER_VERTEX	2

#define DRAW_MODE_COLOR				1
#define DRAW_MODE_RGB_TEXTURE		2
#define DRAW_MODE_RGBA_TEXTURE		3
#define DRAW_MODE_GREY_TEXTURE		4
#define DRAW_MODE_ALPHA_TEXTURE		5


// Inputs

smooth in vec2 vFragUV;
smooth in vec4 vFragVertexColor;


// Outputs

out vec4 vFinalColor;


// Uniforms

uniform sampler2D vColorTexture;
uniform vec4 vMainColor = vec4(1.0, 0.0, 0.0, 1.0);
uniform int vDrawColorMode = DRAW_COLOR_MODE_SINGLE;
uniform int vDrawMode = DRAW_MODE_COLOR;



void main(void) {

//	vFinalColor = vec4(1.0, 0.5, 0.0, 1.0);
	vFinalColor = texture(vColorTexture, vFragUV);
	
/*
	if (vDrawMode == DRAW_MODE_COLOR) {
		vFinalColor = vMainColor;
	}
	else if (vDrawMode == DRAW_MODE_RGB_TEXTURE) {
		vFinalColor.rgb = texture(vColorTexture, vFragUV).rgb;
		vFinalColor.a = 1.0;
		vFinalColor *= vMainColor;
	}
	else if (vDrawMode == DRAW_MODE_RGBA_TEXTURE) {
		vFinalColor = texture(vColorTexture, vFragUV);
		vFinalColor *= vMainColor;
	}
	else if (vDrawMode == DRAW_MODE_GREY_TEXTURE) {
		vFinalColor.rgb = texture(vColorTexture, vFragUV).rrr;
		vFinalColor.a = 1.0;
		vFinalColor *= vMainColor;
	}
	else if (vDrawMode == DRAW_MODE_ALPHA_TEXTURE) {
		vFinalColor = vMainColor;
		vFinalColor.a *= texture(vColorTexture, vFragUV).r;
	}
	else {
		vFinalColor.rgb = vMainColor.rgb;
		vFinalColor.a = (1.0 - texture(vColorTexture, vFragUV).r) * vMainColor.a;
	}

	if (vDrawColorMode == DRAW_COLOR_MODE_PER_VERTEX)
		vFinalColor *= vFragVertexColor;
	}
 */
}

