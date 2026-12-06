#version 330

in vec2 fragTexCoord;
in vec4 fragColor;

out vec4 finalColor;

uniform float alertLevel;
uniform vec2 screenSize;

void main()
{
    vec2 uv = gl_FragCoord.xy / screenSize;

    float edge = max(
        abs(uv.x - 0.5),
        abs(uv.y - 0.5)
    );

    if (alertLevel > 0.5 && edge > 0.28)
    {
        float strength = (alertLevel - 0.5) * 2.0;
        float border = smoothstep(0.28, 0.5, edge);
        float alpha = 0.85 * strength * border;

        finalColor = vec4(0.9, 0.02, 0.04, alpha);
    }
    else
    {
        finalColor = vec4(0.0, 0.0, 0.0, 0.0);
    }
}
