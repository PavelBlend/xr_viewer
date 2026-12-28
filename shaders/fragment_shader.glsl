#version 460 core

in  vec2    TexCoord0;
out vec4    FragColor;
in  vec3    Normal0;
in  vec3    Position0;

uniform sampler2D   gSampler;
uniform bool        useShadeless;
uniform bool        useTexture;
uniform bool        useSmoothShading;
uniform float       ambient;
uniform vec3        solidColor;
uniform vec3        lightDir;

void main() {
    vec3 n;
    if (useSmoothShading) {
        n = normalize(Normal0);
    } else {
        // flat shading: нормаль грани из производных мировой позиции
        n = normalize(cross(dFdx(Position0), dFdy(Position0)));
        // ориентировать нормаль грани так же, как нормали вершин
        if (dot(n, Normal0) < 0.0) {
            n = -n;
        }
    }
    float ndotl = max(dot(n, lightDir), 0.0);

    float brightness = ambient + (1.0 - ambient) * ndotl;

    /* use texture */
    if (useTexture) {
        if (useShadeless) {
            FragColor = texture(gSampler, TexCoord0);
        } else {
            FragColor = vec4(texture(gSampler, TexCoord0).rgb * brightness, 1.0);
        }

    /* use solid color */
    } else {
        if (useShadeless) {
            FragColor = vec4(solidColor, 1.0);
        } else {
            FragColor = vec4(solidColor * brightness, 1.0);
        }
    }

}
