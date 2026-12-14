#version 460 core

in vec2 FragPos;
in vec2 TexCoords;

out vec4 FragColor;

uniform vec4 rect;
uniform vec4 radii;
uniform float border;
uniform vec4 bg_color;
uniform vec4 border_color;
uniform float edge_softness;

uniform bool use_texture;
uniform sampler2D texture0;

// SDF of a rectangle with differently rounded corners
float sd_rec(vec2 p, vec4 rec, vec4 radii) {
    vec2 half_sz = 0.5 * rec.zw;
    vec2 center = rec.xy + half_sz;
    vec2 p_local = p - center;

    float r = (p_local.x < 0.0)
        ? (p_local.y < 0.0)
            ? radii.x
            : radii.z
        : (p_local.y < 0.0)
            ? radii.y
            : radii.w;
    r = min(r, min(half_sz.x, half_sz.y));
    vec2 q = abs(p_local) - half_sz + vec2(r);
    return length(max(q, 0.0)) + min(max(q.x, q.y), 0.0) - r;
}

void main() {
    float d = sd_rec(FragPos, rect, radii);
    float aa = fwidth(d);
    float alpha = 1.0 - smoothstep(-aa * 0.5, aa * 0.5, d);
    vec4 col = (d < 0.0)
        ? (d < -border)
            ? bg_color
            : border_color
        : vec4(0.0);
    vec4 final_color = use_texture ? texture(texture0, TexCoords) * bg_color : col;
    final_color.w *= alpha;
    FragColor = final_color;
}
