R"EDGE(
// Classify in a bounded, perceptual range so a bright sky and a shaded
// sash can share thresholds. Only discontinuities need the span search.
float aaY(float y){return sqrt(max(0.,y)/(1.+max(0.,y)));}
float aaAt(vec2 d){return aaY(luma(readColour(d)));}
vec3 resolveSceneEdge(vec3 center,vec3 west,vec3 east,vec3 north,vec3 south){
 float m=aaY(luma(center)),w=aaY(luma(west)),e=aaY(luma(east));
 float n=aaY(luma(north)),s=aaY(luma(south));
 float hi=max(m,max(max(n,s),max(w,e)));
 float lo=min(m,min(min(n,s),min(w,e)));
 float contrast=hi-lo;
 if(contrast<max(.022,.101*hi))return center;
 float nw=aaAt(vec2(-1,1)),ne=aaAt(vec2(1,1));
 float sw=aaAt(vec2(-1,-1)),se=aaAt(vec2(1,-1));
 // Compare second differences perpendicular to each possible edge.
 float hor=abs(nw+sw-2.*w)+2.*abs(n+s-2.*m)+abs(ne+se-2.*e);
 float ver=abs(nw+ne-2.*n)+2.*abs(w+e-2.*m)+abs(sw+se-2.*s);
 bool row=hor>=ver;
 float a=row?s:w,b=row?n:e;
 bool neg=abs(a-m)>=abs(b-m);
 float across=neg?a:b;
 vec2 stepN=(row?vec2(0,1):vec2(1,0))*(neg?-1.:1.);
 vec2 stepT=row?vec2(1,0):vec2(0,1);
 // Match the linear-light interpolation used by the hardware taps.
 vec3 opp=row?(neg?south:north):(neg?west:east);
 float middle=aaY(.5*luma(center+opp));
 float threshold=max(.008,abs(across-m)*.24);
 vec2 start=.5*stepN;
 float left=0.,right=0.,dL=0.,dR=0.;
 const float reach[8]=float[8](1.,2.,3.,4.,5.5,7.5,10.5,15.);
 for(int i=0;i<8;i++){
  if(left==0.){
   dL=aaAt(start-stepT*reach[i])-middle;
   if(abs(dL)>threshold)left=reach[i];
  }
  if(right==0.){
   dR=aaAt(start+stepT*reach[i])-middle;
   if(abs(dR)>threshold)right=reach[i];
  }
  if(left>0.&&right>0.)break;
 }
 if(left==0.)left=20.;
 if(right==0.)right=20.;
 float shift=0.;
 if((left<right?dL:dR)*(m-middle)<0.)
  shift=.5-min(left,right)/(left+right);
 float neighbours=(2.*(n+s+w+e)+nw+sw+ne+se)/12.;
 float tiny=smoothstep(.14,.91,abs(neighbours-m)/contrast);
 shift=max(shift,.33*tiny*tiny);
 // Retain long parallel strokes and preserve authored hard corners.
 float corner=abs(hor-ver)/max(hor+ver,.0001);
 shift*=.7+.3*smoothstep(.02,.35,corner);
 vec3 value=mix(center,opp,min(shift,.47));
 // Blend near-black railings against the sky in display-like space
 // rather than letting an HDR neighbour wash out the dark edge.
 vec3 display=mix(sqrt(max(center,vec3(0.))),sqrt(max(opp,vec3(0.))),min(shift,.47));
 return mix(value,display*display,.72);
}
)EDGE"
