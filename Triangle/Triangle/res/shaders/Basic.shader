#shader vertex
#version 330 core

layout(location = 0) in vec2 aPos;
layout(location = 1) in vec2 aTexCoord;

out vec2 v_TexCoord;

uniform mat4 u_MVP;

void main()
{
    gl_Position = u_MVP * vec4(aPos, 0.0, 1.0);
    v_TexCoord = aTexCoord;
}

#shader fragment
#version 330 core


out vec4 FragColor;

in vec2 v_TexCoord;

uniform vec4 u_Color;
uniform sampler2D u_Texture;
uniform vec2 u_Resolution;
uniform float u_Time;


void main()
{
    vec4 texColor = texture(u_Texture, v_TexCoord);
    vec2 p = (2.0 * gl_FragCoord.xy - u_Resolution) / u_Resolution.y;

    float beat = 1.0 + 0.06 * sin(u_Time * 6.0) + 0.03 * sin(u_Time * 12.0);
    p *= 1.3 / beat;

    p.y += 0.15;

    float a = p.x * p.x + p.y * p.y - 1.0;
    if (a * a * a - p.x * p.x * p.y * p.y * p.y < 0.0)
       FragColor = texColor * u_Color;
    else
        discard;
}