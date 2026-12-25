R"LONDON(
// Contact darkening in creases, worked out from the depth of the picture.
float crease(float z,float scale,vec2 offset){
 float a=z-surface(coord+offset),b=z-surface(coord-offset);
 // Opposite taps cancel a slope. Reject the long silhouette of a distant
 // object cast across the sky, keeping only short-range contact darkening.
 float delta=max(0.,max(a,b));
 float band=1.-smoothstep(.6*scale,2.25*scale,delta);
 return band*smoothstep(.018*scale,.45*scale,a+b);
}
#ifdef ROOF_AT
const float creased=900.;
#else
const float creased=185.;
#endif
float creases(float z){
 if(z>=creased)return 0.;
 float scale=clamp(.098+.024*z,.18,1.52+max(0.,z-60.)*(creased>200.?.0085:0.));
 float radius=clamp(.36*scale/(pixel.y*tanY*z),2.,35.);
 vec2 a=pixel*radius;
 float occ=crease(z,scale,a*vec2(.81,.35))+crease(z,scale,a*vec2(-.35,.81));
 if(quality.x>.5)occ+=crease(z,scale,a*vec2(.41,-.16))+crease(z,scale,a*vec2(.16,.41));else occ*=1.6;
 occ+=.65*crease(z,scale*.46,a*vec2(.178,.107));
 occ+=.65*crease(z,scale*.46,a*vec2(-.107,.178));
 // A second, smaller contact radius anchors feet, kerbs and loose glass.
 return clamp(occ*.106*(1.-smoothstep(creased*.4,creased,z)),0.,.46);
}
)LONDON"
