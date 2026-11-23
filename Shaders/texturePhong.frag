#version 330 core

#define MAX_LIGHTS 16

struct Light
{
	int type; // 0 = point, 1 = directional, 2 = spot
	vec3 position;
	vec3 direction;
	vec3 color;
	vec3 attenuation; // x = constant, y = linear, z = quadratic
	float alpha;
	float beta;
};

in vec3 worldPos;
in vec3 worldNorm;
in vec2 texCoord;

uniform sampler2D samplerTexture;

uniform vec3 cameraPosition;

uniform Light lights[MAX_LIGHTS];
uniform int numberOfLights;
uniform vec3 ambientColor;
uniform float specularStrength = 1.0;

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

void main()
{
	vec4 textureColor = texture(samplerTexture, texCoord);

	vec3 norm = normalize(worldNorm);
	vec3 viewDir = normalize(cameraPosition - worldPos);

	vec4 ambient = vec4(ambientColor, 1.0);
	fragColor = ambient;

	for (int index = 0; index < numberOfLights; index++)
	{
		vec3 lightDir;
		float att = 1.0;

		if (lights[index].type == 1)
		{
			lightDir = normalize(-lights[index].direction);
		}
		else
		{
			lightDir = normalize(lights[index].position - worldPos);
			float dist = length(lights[index].position - worldPos);
			att = attenuation(dist, lights[index].attenuation.x, lights[index].attenuation.y, lights[index].attenuation.z);
		}

		float diff = calculateDiffuse(lightDir, norm);
		vec4 diffuse = diff * textureColor * vec4(lights[index].color, 1.0);

		vec3 reflectDir = reflect(-lightDir, norm);
		float shininess = 32.0;
		float spec = pow(max(dot(viewDir, reflectDir), 0.0), shininess);
		vec4 specular = specularStrength * spec * vec4(lights[index].color, 1.0);

		if (dot(norm, lightDir) < 0.0)
		{
			specular = vec4(0.0);
		}

		if (lights[index].type == 2)
		{
			float spot = dot(normalize(lights[index].direction), -lightDir);
			float alpha = lights[index].alpha;
			float beta = lights[index].beta;
			float intens = clamp((spot - alpha) / (beta - alpha), 0.0, 1.0);
			diffuse *= intens;
			specular *= intens;
		}

		// I = Ia + sum of att * (Id + Is)
		fragColor += att * (diffuse + specular);
	}
}
