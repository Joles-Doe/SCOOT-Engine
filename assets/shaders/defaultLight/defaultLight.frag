#version 450 core

#define MAX_LIGHTS 7

struct LightData
{
    int type;             // Point=0, Directional=1, Spot=2
    vec3 position;
    vec3 direction;
    vec3 color;
    float intensity;
    float range;
    float innerCos;
    float outerCos;
    bool hasShadowMap;
};

uniform LightData uLights[MAX_LIGHTS];
uniform int uLightCount;

uniform sampler2D uShadowMaps2D[MAX_LIGHTS];
uniform samplerCube uShadowCubes[MAX_LIGHTS];
uniform float uShadowFarPlane[MAX_LIGHTS];
uniform int uShadowType[MAX_LIGHTS]; // Directional2D=0, Spot2D=1, PointCube=2
uniform mat4 uLightSpaceMatrices[MAX_LIGHTS];

uniform sampler2D uTexture;
uniform vec3 uCameraPosition;
uniform vec3 uBaseColor;
uniform vec3 uSpecularColor;
uniform float uSpecularStrength;
uniform float uShininess;

in vec2 vTexCoord;
in vec3 vWorldPosition;
in vec3 vWorldNormal;

out vec4 oFragColor;

void main()
{
    vec3 albedo = texture(uTexture, vTexCoord).rgb * uBaseColor;
    vec3 normal = normalize(vWorldNormal);
    vec3 diffuseLighting = vec3(0.05);
    vec3 specularLighting = vec3(0.0);
    vec3 viewDirection = normalize(uCameraPosition - vWorldPosition);

    for (int i = 0; i < uLightCount; ++i)
    {
        if (uLights[i].type == 2) continue;

        vec3 toLight;
        float distanceToLight = 0.0;

        if (uLights[i].type == 1) // if directional light
        {
            toLight = normalize(-uLights[i].direction);
        }
        else
        {
            toLight = uLights[i].position - vWorldPosition;
            distanceToLight = length(toLight);

            if (distanceToLight >= uLights[i].range) continue;
            if (distanceToLight < 0.001) continue;
        }

        float visibility = 1.0;

        if (uLights[i].hasShadowMap)
        {
            if (uShadowType[i] == 0) // if directional light
            {
                vec4 lightClip = uLightSpaceMatrices[i] * vec4(vWorldPosition, 1.0);

                vec3 lightNdc = lightClip.xyz / lightClip.w;
                vec3 shadowCoord = lightNdc * 0.5 + 0.5;

                // treat as lit if outside the ortho camera
                if (shadowCoord.z >= 0.0 && shadowCoord.z <= 1.0 &&
                    shadowCoord.x >= 0.0 && shadowCoord.x <= 1.0 &&
                    shadowCoord.y >= 0.0 && shadowCoord.y <= 1.0)
                {
                    float closestDepth = texture(uShadowMaps2D[i], shadowCoord.xy).r;
                    float ndotl = max(dot(normal, toLight), 0.0);
                    float bias = max(0.0005 * (1.0 - ndotl), 0.00005);

                    visibility = shadowCoord.z - bias > closestDepth ? 0.0 : 1.0;
                }
            }
            else
            {
                vec3 lightToFragment = vWorldPosition - uLights[i].position;

                float closestDepth = texture(uShadowCubes[i], lightToFragment).r * uShadowFarPlane[i];

                // add a world-space depth bias so closer objects don't suffer from shadow acne
                float ndotl = max(dot(normal, normalize(toLight)), 0.0);
                float texelWorld =
                    2.0 * distanceToLight /
                    float(textureSize(uShadowCubes[i], 0).x);

                float bias = max(
                    0.02,
                    texelWorld * (1.0 + 4.0 * (1.0 - ndotl))
                );

                float shadow = distanceToLight - bias > closestDepth ? 1.0 : 0.0;
                visibility = 1.0 - shadow;
            }
        }

        vec3 lightDirection = normalize(toLight);
        float diffuse = max(dot(normal, lightDirection), 0.0);

        float attenuation = 1.0;

        if (uLights[i].type == 0) // point light
        {
            attenuation = 1.0 / (1.0 + 0.09 * distanceToLight + 0.032 * distanceToLight * distanceToLight);
        }

		vec3 radiance = uLights[i].color * uLights[i].intensity * attenuation * visibility;
		diffuseLighting += radiance * diffuse;

		if (diffuse > 0.0)
		{
			vec3 halfwayDirection = normalize(lightDirection + viewDirection);
			float specular = pow(
				max(dot(normal, halfwayDirection), 0.0),
				uShininess);
			specularLighting += radiance * uSpecularColor * (uSpecularStrength * specular);
		}
    }

    oFragColor = vec4(albedo * diffuseLighting + specularLighting, 1.0);
}
