#version 450 core

#define MAX_LIGHTS 7
#define MAX_PCF_SAMPLES 64

struct LightData
{
    vec3 position;
    vec3 direction;
    vec3 color;
    float intensity;
    float range;
    bool hasShadowMap;
};

uniform LightData uLights[MAX_LIGHTS];
uniform int uLightCount;
uniform samplerCube uShadowCubes[MAX_LIGHTS];
uniform float uShadowFarPlane[MAX_LIGHTS];
uniform vec2 uPcfKernel[MAX_PCF_SAMPLES];
uniform int uFilterSampleCount;
uniform int uBlockerSampleCount;
uniform float uShadowAngularRadius;
uniform bool uUseShadowPCSS;
uniform float uMaxFilterAnglePCSS;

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

float PointShadowPCSS(int lightIndex, vec3 dir, float receiverDistance, float bias, vec3 tangent, vec3 bitangent);
float PointShadowPCF(int lightIndex, vec3 dir, float receiverDistance, float bias, vec3 tangent, vec3 bitangent);

void main()
{
    vec3 albedo = texture(uTexture, vTexCoord).rgb * uBaseColor;
    vec3 normal = normalize(vWorldNormal);
    vec3 diffuseLighting = vec3(0.05);
    vec3 specularLighting = vec3(0.0);
    vec3 viewDirection = normalize(uCameraPosition - vWorldPosition);

    for (int i = 0; i < uLightCount; ++i)
    {
        vec3 toLight;
        float distanceToLight = 0.0;

        toLight = uLights[i].position - vWorldPosition;
        distanceToLight = length(toLight);

        if (distanceToLight >= uLights[i].range) continue;
        if (distanceToLight < 0.001) continue;

        float visibility = 1.0;

        if (uLights[i].hasShadowMap)
        {
            vec3 lightToFragment = vWorldPosition - uLights[i].position;

            // add a world-space depth bias so closer objects don't suffer from shadow acne
            float ndotl = max(dot(normal, normalize(toLight)), 0.0);
            float texelWorld =
                2.0 * distanceToLight /
                float(textureSize(uShadowCubes[i], 0).x);

            float bias = max(
                0.02,
                texelWorld * (1.0 + 4.0 * (1.0 - ndotl))
            );

            // soft shadows
            vec3 dir = normalize(lightToFragment);
            vec3 helper = abs(dir.y) < 0.99 ? vec3(0, 1, 0) : vec3(1, 0, 0);
            vec3 tangent = normalize(cross(helper, dir));
            vec3 bitangent = cross(dir, tangent);

            visibility = uUseShadowPCSS 
            ? PointShadowPCSS(i, dir, distanceToLight, bias, tangent, bitangent)
            : PointShadowPCF(i, dir, distanceToLight, bias, tangent, bitangent);
        }

        vec3 lightDirection = normalize(toLight);
        float diffuse = max(dot(normal, lightDirection), 0.0);

        float attenuation = 1.0 / (1.0 + 0.09 * distanceToLight + 0.032 * distanceToLight * distanceToLight);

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

float PointShadowPCSS(int lightIndex, vec3 dir, float receiverDistance, float bias, vec3 tangent, vec3 bitangent)
{
    int blockerCount = clamp(uBlockerSampleCount, 1, MAX_PCF_SAMPLES);
    int filterCount  = clamp(uFilterSampleCount, 1, MAX_PCF_SAMPLES);

    float searchAngle = atan(uShadowAngularRadius / max(receiverDistance, 0.001));

    float blockerDistanceSum = 0.0;
    int blockerHits = 0;

    for (int k = 0; k < blockerCount; ++k)
    {
        vec2 disk = uPcfKernel[k];

        vec3 sampleDir = normalize(
            dir + (tangent * disk.x + bitangent * disk.y) * searchAngle
        );

        float storedDistance =
            texture(uShadowCubes[lightIndex], sampleDir).r
            * uShadowFarPlane[lightIndex];

        if (storedDistance < receiverDistance - bias)
        {
            blockerDistanceSum += storedDistance;
            ++blockerHits;
        }
    }

    // if no blocked hits fragment is lit
    if (blockerHits == 0) return 1.0;

    float averageBlockerDistance = blockerDistanceSum / float(blockerHits);

    // similar-triangles penumbra estimate, converted to an angle for offsets around a cubemap direction
    float penumbraWorld =
        uShadowAngularRadius
        * max(receiverDistance - averageBlockerDistance, 0.0)
        / max(averageBlockerDistance, 0.001);

    float filterAngle = atan(penumbraWorld / max(receiverDistance, 0.001));

    filterAngle = clamp(filterAngle, 0.0, uMaxFilterAnglePCSS);

    float litSamples = 0.0;

    for (int k = 0; k < filterCount; ++k)
    {
        vec2 disk = uPcfKernel[k];

        vec3 sampleDir = normalize(
            dir + (tangent * disk.x + bitangent * disk.y) * filterAngle
        );

        float storedDistance = texture(uShadowCubes[lightIndex], sampleDir).r * uShadowFarPlane[lightIndex];

        litSamples += (receiverDistance - bias <= storedDistance) ? 1.0 : 0.0;
    }

    return litSamples / float(filterCount);
}

float PointShadowPCF(int lightIndex, vec3 dir, float receiverDistance, float bias, vec3 tangent, vec3 bitangent)
{
    float litSamples = 0.0;
    int sampleCount = clamp(uFilterSampleCount, 1, MAX_PCF_SAMPLES);

    for (int k = 0; k < sampleCount; ++k)
    {
        vec2 diskOffset = uPcfKernel[k];

        vec3 sampleDir = normalize(
            dir + (tangent * diskOffset.x + bitangent * diskOffset.y)
                * uShadowAngularRadius
        );

        float storedDistance =
            texture(uShadowCubes[lightIndex], sampleDir).r * uShadowFarPlane[lightIndex];

        litSamples += receiverDistance - bias <= storedDistance ? 1.0 : 0.0;
    }

    return litSamples / sampleCount;
}
