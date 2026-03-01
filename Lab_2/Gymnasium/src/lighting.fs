#version 330 core
out vec4 FragColor;

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoord;

// Material properties
uniform vec3 materialAmbient;
uniform vec3 materialDiffuse;
uniform vec3 materialSpecular;
uniform float materialShininess;
uniform vec3 emissiveColor;

// View position
uniform vec3 viewPos;

// Light toggles
uniform bool directionalLightOn;
uniform bool pointLightsOn;
uniform bool spotLightOn;
uniform bool ambientOn;
uniform bool diffuseOn;
uniform bool specularOn;

// Directional Light
struct DirectionalLight {
    vec3 direction;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};
uniform DirectionalLight dirLight;

// Point Lights
#define MAX_POINT_LIGHTS 4
struct PointLight {
    vec3 position;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    float constant;
    float linear;
    float quadratic;
};
uniform PointLight pointLights[MAX_POINT_LIGHTS];
uniform int numPointLights;

// Spot Light
struct SpotLight {
    vec3 position;
    vec3 direction;
    float cutOff;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    float constant;
    float linear;
    float quadratic;
};
uniform SpotLight spotLight;

// Function prototypes
vec3 CalcDirectionalLight(DirectionalLight light, vec3 normal, vec3 viewDir);
vec3 CalcPointLight(PointLight light, vec3 normal, vec3 fragPos, vec3 viewDir);
vec3 CalcSpotLight(SpotLight light, vec3 normal, vec3 fragPos, vec3 viewDir);

void main()
{
    vec3 norm = normalize(Normal);
    vec3 viewDir = normalize(viewPos - FragPos);
    
    vec3 result = vec3(0.0);
    
    // Emissive light (always on when set)
    result += emissiveColor;
    
    // Directional lighting
    if (directionalLightOn) {
        result += CalcDirectionalLight(dirLight, norm, viewDir);
    }
    
    // Point lights
    if (pointLightsOn) {
        for(int i = 0; i < numPointLights; i++) {
            result += CalcPointLight(pointLights[i], norm, FragPos, viewDir);
        }
    }
    
    // Spot light
    if (spotLightOn) {
        result += CalcSpotLight(spotLight, norm, FragPos, viewDir);
    }
    
    FragColor = vec4(result, 1.0);
}

vec3 CalcDirectionalLight(DirectionalLight light, vec3 normal, vec3 viewDir)
{
    vec3 lightDir = normalize(-light.direction);
    
    // Ambient
    vec3 ambient = vec3(0.0);
    if (ambientOn) {
        ambient = light.ambient * materialAmbient;
    }
    
    // Diffuse
    vec3 diffuse = vec3(0.0);
    if (diffuseOn) {
        float diff = max(dot(normal, lightDir), 0.0);
        diffuse = light.diffuse * (diff * materialDiffuse);
    }
    
    // Specular
    vec3 specular = vec3(0.0);
    if (specularOn) {
        vec3 reflectDir = reflect(-lightDir, normal);
        float spec = pow(max(dot(viewDir, reflectDir), 0.0), materialShininess);
        specular = light.specular * (spec * materialSpecular);
    }
    
    return (ambient + diffuse + specular);
}

vec3 CalcPointLight(PointLight light, vec3 normal, vec3 fragPos, vec3 viewDir)
{
    vec3 lightDir = normalize(light.position - fragPos);
    
    // Ambient
    vec3 ambient = vec3(0.0);
    if (ambientOn) {
        ambient = light.ambient * materialAmbient;
    }
    
    // Diffuse
    vec3 diffuse = vec3(0.0);
    if (diffuseOn) {
        float diff = max(dot(normal, lightDir), 0.0);
        diffuse = light.diffuse * (diff * materialDiffuse);
    }
    
    // Specular
    vec3 specular = vec3(0.0);
    if (specularOn) {
        vec3 reflectDir = reflect(-lightDir, normal);
        float spec = pow(max(dot(viewDir, reflectDir), 0.0), materialShininess);
        specular = light.specular * (spec * materialSpecular);
    }
    
    // Attenuation
    float distance = length(light.position - fragPos);
    float attenuation = 1.0 / (light.constant + light.linear * distance + light.quadratic * (distance * distance));
    
    ambient *= attenuation;
    diffuse *= attenuation;
    specular *= attenuation;
    
    return (ambient + diffuse + specular);
}

vec3 CalcSpotLight(SpotLight light, vec3 normal, vec3 fragPos, vec3 viewDir)
{
    vec3 lightDir = normalize(light.position - fragPos);
    
    // Check if inside spotlight cone
    float theta = dot(lightDir, normalize(-light.direction));
    
    if(theta > light.cutOff) 
    {
        // Ambient
        vec3 ambient = vec3(0.0);
        if (ambientOn) {
            ambient = light.ambient * materialAmbient;
        }
        
        // Diffuse
        vec3 diffuse = vec3(0.0);
        if (diffuseOn) {
            float diff = max(dot(normal, lightDir), 0.0);
            diffuse = light.diffuse * (diff * materialDiffuse);
        }
        
        // Specular
        vec3 specular = vec3(0.0);
        if (specularOn) {
            vec3 reflectDir = reflect(-lightDir, normal);
            float spec = pow(max(dot(viewDir, reflectDir), 0.0), materialShininess);
            specular = light.specular * (spec * materialSpecular);
        }
        
        // Attenuation
        float distance = length(light.position - fragPos);
        float attenuation = 1.0 / (light.constant + light.linear * distance + light.quadratic * (distance * distance));
        
        ambient *= attenuation;
        diffuse *= attenuation;
        specular *= attenuation;
        
        return (ambient + diffuse + specular);
    }
    else 
    {
        // Outside spotlight cone
        if (ambientOn) {
            return light.ambient * materialAmbient;
        }
        return vec3(0.0);
    }
}
