#version 330

in vec2 fragTexCoord;
in vec4 fragColor;

out vec4 finalColor;

uniform sampler2D sceneTexture;
uniform sampler2D glyphAtlas;
uniform vec2 gridSize;
uniform vec3 style; // brightness, contrast, monochrome
uniform vec3 tint;
uniform vec3 background;

const float glyphCount = 10.0;

void main() {
    vec2 cell = floor(fragTexCoord * gridSize);
    vec2 cellUv = fract(fragTexCoord * gridSize);
    vec2 sampleUv = (cell + vec2(0.5)) / gridSize;
    vec4 scene = texture(sceneTexture, sampleUv);
    float luminance = dot(scene.rgb, vec3(0.2126, 0.7152, 0.0722));
    float density = clamp((sqrt(luminance)*1.25-0.5)*style.y+0.5,0.0,0.9999);
    if (luminance < 0.001) density=0.0;
    float glyphIndex = floor(density * glyphCount);
    vec2 atlasUv = vec2((glyphIndex + cellUv.x) / glyphCount, cellUv.y);
    float glyph = texture(glyphAtlas, atlasUv).r;
    // Lift dark blue detail without illuminating the black background.
    vec3 source=mix(scene.rgb,tint*luminance,style.z);
    vec3 color = min(pow(source, vec3(0.72)) * style.x, vec3(1.0)) * glyph;
    color+=background*(1.0-glyph);
    finalColor = vec4(color, 1.0) * fragColor;
}
