#version 330 core

in vec3 worldPos;
in vec3 worldNorm;
in vec3 objectColor;

uniform vec3 cameraPosition;

uniform vec3 lightPosition;
uniform vec3 lightColor;
uniform vec3 lightAttenuation; // x = constant, y = linear, z = quadratic

out vec4 fragColor;

float calculateDiffuse (vec3 lightDir , vec3 norm)
{
	float dotLN = dot(normalize(lightDir), normalize(norm));
	return max(dotLN , 0.0);
}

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
	vec3 viewDir = normalize(cameraPosition - worldPos);

	float dist = length(lightPosition - worldPos);
	float att = attenuation(dist, lightAttenuation.x, lightAttenuation.y, lightAttenuation.z);

	vec4 ambient = vec4(0.1, 0.1, 0.1, 1.0);

	float diff = calculateDiffuse(lightDir, norm);
	vec4 diffuse = diff * vec4(objectColor * lightColor, 1.0);

	vec3 reflectDir = reflect(-lightDir, norm);
	float shininess = 32.0;
	float spec = pow(max(dot(viewDir, reflectDir), 0.0), shininess);
	vec4 specular = spec * vec4(lightColor, 1.0);

	if (dot(norm, lightDir) < 0.0)
	{
		specular = vec4(0.0, 0.0, 0.0, 0.0);
	}

	// I = Ia + att * (Id + Is)
	fragColor = ambient + att * (diffuse + specular);
}
