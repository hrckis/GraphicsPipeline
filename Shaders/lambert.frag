#version 330 core

in vec3 worldPos;
in vec3 worldNorm;
in vec3 objectColor;

uniform vec3 lightPosition;
uniform vec3 lightColor;
uniform vec3 lightAttenuation; // x = constant, y = linear, z = quadratic

out vec4 fragColor;

float attenuation(float d, float c, float l, float q)
{
    // d = distance from the light to the fragment
    // c = constant attenuation factor
    // l = linear attenuation factor
    // q = quadratic attenuation factor
    float att = 1.0 / (c + l*d + q*d*d);
    return clamp(att , 0.0 , 1.0);
}

void main(void)
{
	vec3 norm = normalize(worldNorm);
	vec3 lightDir = normalize(lightPosition - worldPos);

	float dist = length(lightPosition - worldPos);
	float att = attenuation(dist, lightAttenuation.x, lightAttenuation.y, lightAttenuation.z);

	vec4 ambient = vec4(0.1, 0.1, 0.1, 1.0);

	float diff = max(dot(lightDir, norm), 0.0);
	vec4 diffuse = diff * vec4(objectColor * lightColor, 1.0);

	// I = Ia + att * Id
	fragColor = ambient + att * diffuse;
}
