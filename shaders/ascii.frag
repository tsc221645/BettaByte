#version 330

in vec2 fragTexCoord;
in vec4 fragColor;

out vec4 finalColor;

uniform sampler2D sceneTexture;
uniform sampler2D glyphAtlas;
uniform vec2 gridSize;

const float glyphCount = 10.0;

void main() {
    vec2 cell = floor(fragTexCoord * gridSize);
    vec2 cellUv = fract(fragTexCoord * gridSize);
    vec2 sampleUv = (cell + vec2(0.5)) / gridSize;
    vec4 scene = texture(sceneTexture, sampleUv);
    float luminance = dot(scene.rgb, vec3(0.2126, 0.7152, 0.0722));
    float glyphIndex = floor(clamp(sqrt(luminance) * 1.25, 0.0, 0.9999) * glyphCount);
    vec2 atlasUv = vec2((glyphIndex + cellUv.x) / glyphCount, cellUv.y);
    float glyph = texture(glyphAtlas, atlasUv).r;
    // Lift dark blue detail without illuminating the black background.
    vec3 color = min(pow(scene.rgb, vec3(0.72)) * 1.45, vec3(1.0)) * glyph;
    finalColor = vec4(color, 1.0) * fragColor;
}
