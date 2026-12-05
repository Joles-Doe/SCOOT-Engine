#version 450 core

#define MAX_LIGHTS 7

const int LIGHT_POINT = 0;
const int LIGHT_DIRECTIONAL = 1;
const int LIGHT_SPOT = 2;

const int SHADOW_DIRECTIONAL_2D = 0;
const int SHADOW_SPOT_2D = 1;
const int SHADOW_POINT_CUBE = 2;

struct Light
{
    int type;

    vec3 position;
    vec3 direction;

    vec3 color;
    float intensity;
    float range;

    float innerCos;
    float outerCos;
};

uniform Light uLights[MAX_LIGHTS];
uniform int uLightCount;

uniform sampler2D uShadowMaps2D[MAX_LIGHTS];
uniform samplerCube uShadowCubes[MAX_LIGHTS];
uniform int uLightHasShadow[MAX_LIGHTS];
uniform int uShadowType[MAX_LIGHTS];
uniform float uShadowFarPlane[MAX_LIGHTS];

uniform sampler2D uTexture;
uniform vec3 uCameraPosition;
uniform vec3 uBaseColor;
uniform vec3 uSpecularColor;
uniform float uSpecularStrength;
uniform float uShininess;

in vec2 vTexCoord;
in vec3 vWorldPosition;
in vec3 vWorldNormal;
in vec4 vLightSpacePositions[MAX_LIGHTS];

out vec4 oFragColor;

float ShadowAmount(int i, vec3 normal, vec3 lightDirection);

void main()
{
    vec3 albedo = texture(uTexture, vTexCoord).rgb * uBaseColor;
    vec3 normal = normalize(vWorldNormal);

    vec3 diffuseLighting = vec3(0.05);
    vec3 specularLighting = vec3(0.0);
    vec3 viewDirection = normalize(uCameraPosition - vWorldPosition);

    for (int i = 0; i < uLightCount; ++i)
    {
        Light light = uLights[i];

        vec3 lightDirection;
        float attenuation = 1.0;

        if (light.type == LIGHT_DIRECTIONAL)
        {
            lightDirection = normalize(-light.direction);
        }
        else
        {
            vec3 toLight = light.position - vWorldPosition;
            float distanceToLight = length(toLight);

            if (distanceToLight < 0.001 || distanceToLight >= light.range)
                continue;

            lightDirection = toLight / distanceToLight;

            attenuation = 1.0 /
                (1.0 +
                 0.09 * distanceToLight +
                 0.032 * distanceToLight * distanceToLight);

            if (light.type == LIGHT_SPOT)
            {
                vec3 fromLight = -lightDirection;
                float coneDot = dot(normalize(light.direction), fromLight);

                float spotFactor = smoothstep(
                    light.outerCos,
                    light.innerCos,
                    coneDot
                );

                attenuation *= spotFactor;
            }
        }

        float diffuse = max(dot(normal, lightDirection), 0.0);
        vec3 radiance = light.color * light.intensity * attenuation;

        float shadow = ShadowAmount(i, normal, lightDirection);
        float visibility = 1.0 - shadow;

        diffuseLighting += radiance * diffuse * visibility;

        if (diffuse > 0.0)
        {
            vec3 halfwayDirection = normalize(lightDirection + viewDirection);

            float specular = pow(
                max(dot(normal, halfwayDirection), 0.0),
                uShininess
            );

            specularLighting += radiance * uSpecularColor * (uSpecularStrength * specular) * visibility;
        }
    }

    oFragColor = vec4(
        albedo * diffuseLighting + specularLighting,
        1.0
    );
}

float ShadowAmount(int i, vec3 normal, vec3 lightDirection)
{
    if (uLightHasShadow[i] == 0) return 0.0;

    if (uShadowType[i] == SHADOW_POINT_CUBE)
    {
        vec3 fromLight = vWorldPosition - uLights[i].position;
        float currentDepth = length(fromLight) / uShadowFarPlane[i];
        float storedDepth = texture(uShadowCubes[i], fromLight).r;

        const float pointBias = 0.0005;
        return currentDepth - pointBias > storedDepth ? 1.0 : 0.0;
    }

    float bias = max(
        0.005 * (1.0 - dot(normal, lightDirection)),
        0.0005
    );

    vec3 projected = vLightSpacePositions[i].xyz / vLightSpacePositions[i].w;
    projected = projected * 0.5 + 0.5;

    if (projected.z > 1.0 ||
        projected.x < 0.0 || projected.x > 1.0 ||
        projected.y < 0.0 || projected.y > 1.0)
        return 0.0;

    float storedDepth = texture(uShadowMaps2D[i], projected.xy).r;

    return projected.z - bias > storedDepth ? 1.0 : 0.0;
}