#version 330 core
out vec4 FragColor;

in vec2 TexCoord;

// Unlit flat color
uniform vec3 drawColor;
uniform float lightScale;
uniform bool useBeltScroll;
uniform float beltScroll;

void main()
{
    vec3 base = drawColor * lightScale;
    if (useBeltScroll) {
        // Simple moving stripes using UV.x; beltScroll shifts UVs over time
        float stripes = step(0.5, fract((TexCoord.x + beltScroll) * 4.0));
        vec3 stripeColor = base * 1.5;
        FragColor = vec4(mix(base, stripeColor, stripes), 1.0);
    } else {
        FragColor = vec4(base, 1.0);
    }
}
