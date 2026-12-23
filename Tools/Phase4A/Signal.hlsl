// After tonemapping. Snap in viewport space even if the render target has padding.
// Input 0 is always point sampled. Keep a stable impression of oxide and blue-green shade.
float2 uv=GetViewportUV(Parameters);
float2 grid=float2(round(Lines*View.ViewSizeAndInvSize.x/View.ViewSizeAndInvSize.y),Lines);
float2 p=floor(uv*grid);
float2 d=uv-.5;
float edge=saturate(dot(d,d)*3.1);
float t=floor(ClockSec*9.)/9.;
float2 tile=floor(p/float2(44,32));
float2 within=frac(p/float2(44,32));
float2 offset=0;
[branch] if (Shake>0.001) {
    // Interpolate quantized offsets across a coarse lattice, without opening silhouettes.
    float2 q=tile+float2(0,0);
    float4 v=round(sin(dot(q,float2(4.2,7.3))+float4(0,4.2,7.3,11.5)+t*2.15)*1.45);
    offset.x=lerp(lerp(v.x,v.y,within.x),lerp(v.z,v.w,within.x),within.y);
    offset.y=.58*round(sin(tile.x*.71+t*2.1));
    offset*=Shake*(.24+edge);
}
float tracking=sin(p.y*.035+t*1.6);
float band=1-smoothstep(.0,.043,abs(uv.y-frac(t*.146)));
offset.x+=Warp*(tracking*.94+band*2.6+sin(floor(p.y/4.)*2.7+t)*.45);
offset+=d*edge*Warp*3.5;
float2 coord=clamp((p+.5+offset)/grid,.5/grid,1-.5/grid);
float3 c=SceneTextureLookup(ViewportUVToSceneTextureUV(coord,14),14,false).rgb;
float3 h=frac(float3(p.xyx+floor(ClockSec*6)*13.0)*float3(.1031,.103,.0973));
h+=dot(h,h.yzx+33.33);
float noise=frac((h.x+h.y)*h.z)-.5;
float l=dot(c,float3(.26,.62,.12));
float shadow=1-smoothstep(.04,.43,l);
c=lerp(l.xxx,c,1-.13*Grade-.11*Curse);
c*=lerp(float3(1.06,.99,.87),float3(.69,.95,1.12),shadow)*(.99-.085*Curse);
c+=float3(.005,.018,.022)*shadow*smoothstep(.0,.06,l);
c*=1-edge*(.075*Grade+.13*Curse);
float scan=fmod(p.y,2.);
c*=1-Analog*(.043*scan+.068*band);
c+=Analog*noise*(.043+.036*band)*smoothstep(.0,.09,l);
float2 a=fmod(p,2.), b=fmod(floor(p*.5),2.);
float order=(4*(2*a.x+3*a.y-4*a.x*a.y)+(2*b.x+3*b.y-4*b.x*b.y)-7.5)/16;
float3 levels=Steps*float3(1.,1.12,.93);
return saturate(floor(max(c,0)*levels+.5+order*Dither)/levels);
