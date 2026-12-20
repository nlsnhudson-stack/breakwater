R"LONDON(
// Occupancy in London is a rolling 48 m cube. Never clamp a visibility
// ray to the edge of the texture or shine a source through unknown space.
vec3 londonCell(vec3 p){
 return (p-fixtureGrid.xyz)*2.+48.;
}
float londonVolumeWeight(vec3 q){
 vec3 edge=min(q,96.-q);
 return smoothstep(.8,6.,min(edge.x,min(edge.y,edge.z)));
}
float londonCanopy(vec3 start,vec3 normal){
 // Use broad coverage above the receiver, not the distant roof atlas.
 // Consecutive footprints overlap at the usual 3.1 and 5 metre storeys.
 float roof=0.;
 for(int i=0;i<5;++i){
  float t=float(i);
  vec3 q=start+vec3(0.,2.1+t*(1.2+.42*t),0.)+vec3(normal.x,0.,normal.z)*(.37*t);
  if(q.y>95.||min(q.x,q.z)<1.||max(q.x,q.z)>95.)break;
  float a=textureLod(occupancy,q/96.,.55+.44*t).r;
  roof=max(roof,a*(1.+.38*t)*smoothstep(.5,4.,96.-q.y));
 }
 return smoothstep(.13,.78,roof);
}
float londonClear(vec3 a,vec3 b){
 vec3 ray=b-a;
 float span=length(ray);
 if(span>15.9)return 0.;
 // At most one lookup per 40 cm. Even a thin opaque partition occupies
 // a full 50 cm cell. Test only the best diffuse source at each pixel.
 int count=max(1,int(ceil(span*1.25)));
 vec3 stepRay=ray/float(count);
 for(int i=0;i<20;i++){
  if(i>=count)break;
  if(texelFetch(occupancy,ivec3(a+stepRay*(float(i)+.5)),0).r>.48)return 0.;
 }
 return 1.;
}
// Project the same sash divisions as the transparent surface pass. Real
// walls, remaining glass bars and breaches already use the live sun map.
// This mask can only remove sunlight, never light an occluded receiver.
float londonSash(vec2 p,vec2 size,int style,float path){
 float width=2.*size.x/max(1.,round(size.x*.94));
 float x=(fract((p.x+size.x)/width)-.5)*width;
 bool sash=width<1.62&&size.y>.61&&size.y<1.16;
 float line=min(width*.5-abs(x)-.05,size.y-abs(p.y)-.062);
 if(style==1||style==4||style==5||(style==0&&sash))
  line=min(line,abs(x)-(style==5?.031:.02));
 if(style==1||style==4)line=min(line,abs(abs(p.y)-size.y*.333)-.016);
 if(style==1||style==5)line=min(line,abs(p.y)-.032);
 if(style==2||style==6)line=min(line,abs(p.y-size.y*.46)-.032);
 if(style==2&&p.y>size.y*.46)line=min(line,abs(abs(x)-width/6.)-.018);
 if(style==3)line=min(line,min(abs(abs(x)-width*.325)-.02,abs(abs(p.y)-size.y*.73)-.021));
 if(style==6||style==7)line=min(line,abs(x+(style==7?.18*width:0.))-.031);
 if(style==7&&x<-.18*width)line=min(line,abs(p.y-.03*size.y)-.029);
 if(style==0&&(sash||size.y>.86))
  line=min(line,abs(p.y-size.y*(sash?.026:.33))-(sash?.037:.022));
 float softness=.018+.012*path;
 return .83-.57*(1.-smoothstep(-softness,softness,line))*min(1.,.048/softness);
}
struct LondonSky {float cover,transmit,fill; vec3 direction;};
LondonSky londonDaylight(vec3 p,vec3 normal,float dist,float sunFacing){
 LondonSky sky=LondonSky(0.,1.,0.,vec3(0.,1.,0.));
 if(dist>=25.)return sky;
 vec3 start=londonCell(p+normal*.55);
 float fade=1.-smoothstep(15.,25.,dist);
 float bound=londonVolumeWeight(start)*fade;
 if(bound>.001)sky.cover=londonCanopy(start,normal)*bound;
 if(shopWindows[0].w>=-1.)return sky;
 float best=0.;
 vec3 target=vec3(0.);
 for(int j=0;j<4;j++){
  vec4 pane=shopWindows[j];
  if(pane.w>=-1.)break;
  int mask=int(-pane.w);
  bool acrossX=(mask&4194304)!=0;
  vec2 size=vec2(mask&255,(mask>>8)&127)/16.;
  float depth=float((mask>>15)&15)/32.;
  vec3 delta=pane.xyz-p;
  if(!acrossX)delta=delta.zyx;
  float face=abs(delta.z);
  if(face<depth+.02||face>13.)continue;
  bool broken=(mask&8388608)!=0;
  if(sunFacing>.005&&!broken){
   vec3 ray=acrossX?sun:sun.zyx;
   float path=delta.z*sign(ray.z)/max(.001,abs(ray.z));
   if(path>0.&&path<16.){
    vec2 hit=ray.xy*path-delta.xy;
    if(all(lessThan(abs(hit),size))){
     float pass=londonSash(hit,size,(mask>>19)&7,path);
     sky.transmit=min(sky.transmit,mix(1.,pass,fade*(1.-smoothstep(10.,16.,path))));
    }
   }
  }
  if(bound<.001||face>7.5||(broken&&skyState.z<.05))continue;
  // Aim into the clear part of the pane and stop before its own occupied
  // voxel. The nearest point is pulled gently towards the aperture centre.
  vec3 d=vec3(delta.xy-clamp(delta.xy,-size*.77,size*.77),delta.z);
  float r2=dot(d,d);
  if(r2>56.)continue;
  vec3 L=(acrossX?d:d.zyx)*inversesqrt(max(.001,r2));
  float facing=dot(normal,L);
  if(facing<=.01)continue;
  float area=min(8.,size.x*size.y);
  float strength=area/(area+.43*r2)*sq(1.-r2/56.)*facing*face*inversesqrt(r2);
  if(broken)strength*=skyState.z;
  if(strength>best){
   best=strength;sky.direction=L;
   d.z-=sign(d.z)*(broken?-.25:min(face,depth+.51));
   target=londonCell(p+(acrossX?d:d.zyx));
  }
 }
 if(best>.006){
  float visible=bound*londonVolumeWeight(target);
  if(visible>.001)sky.fill=best*visible*londonClear(start,target);
 }
 return sky;
}
)LONDON"
