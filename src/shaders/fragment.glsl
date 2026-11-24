#version 330 core

in vec3 new_col;
in vec2 tex_coord;
out vec4 frag_color;

uniform sampler2D tex1;
uniform sampler2D tex2;

void main()
{
  vec4 tex1_col = texture(tex1, tex_coord);
  vec4 tex2_col = texture(tex2, tex_coord);
  vec4 tex_col = mix(tex1_col, tex2_col, 0.7);
  frag_color = vec4(new_col, 1.0f) * tex_col;
}
