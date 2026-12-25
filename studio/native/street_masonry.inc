// Surface finish is a render tag, preserved on fragments. Compute courses in
// metres, not as a fraction of the procedural panels between window cuts.
R"LONDON(
void streetBrick(inout vec3 dye,inout vec3 n,inout float roughness,
                 vec2 p,vec3 horizontal,vec3 vertical,int finish,float pixel,float detail,float level){
 bool stock=finish==1,red=finish==2,glaze=finish==3,clinker=finish==4,stone=finish==5,wash=finish==6;
 float width=stone?.335:glaze?.302:clinker?.236:.228;
 float height=stone?.151:glaze?.133:stock?.086:.078;
 // Weathering shared across courses with darker vertical streaks and
 // splashback along the plinth. Work in wall space so reveals meet cleanly.
 float cloud=noise(p*vec2(.60,.78)+4.93);
 float rain=noise(p*vec2(3.6,.27)+cloud*.4);
 float damp=(1.-smoothstep(.0,.44+.6*rain,level))*(.95-.32*cloud);
 float streak=smoothstep(.49,.92,rain)*(.41+.59*cloud);
#ifdef ROOF_AT
 // From across the river the runs would add up to the grain of a plank.
 streak*=mix(.30,1.,1.-smoothstep(.012,.05,pixel));
#endif
 float wear=clamp(1.+(cloud-.5)*(glaze?.16:.46)-streak*(stock?.33:.19)-.31*damp,.45,1.28);
 dye*=mix(vec3(1.),vec3(wear)*(1.-vec3(.041,0.,.09)*damp),detail);
 roughness=glaze?.186:clinker?.53:stone?.91:.826;
 float resolve=detail*(1.-smoothstep(height*.32,height*1.24,pixel));
 if(resolve<.004)return;
 float y=p.y/height,row=floor(y);
 float x=p.x/width,odd=mod(row,2.);
 // Flemish bond, English bond, faience, and roughly coursed rubble.
 if(stock||red){
  x+=odd*.75;
  float pair=floor(x/1.5),s=x-1.5*pair;
  bool header=s>1.;
  x=pair*2.+(header?1.+2.*(s-1.):s);
  if(header)width*=.5;
 }else if(clinker){
  if(odd>.5){x=x*2.+.5;width*=.5;}
 }else if(stone){
  float factor=.72+.55*hash(vec2(row,8.));
  width/=factor;x=x*factor+hash(vec2(row,1.));
 }else if(!glaze)x+=odd*.5;
 vec2 key=vec2(floor(x),row);
 float fired=hash(key+71.7),oxide=hash(key+2.26);
 vec2 q=fract(vec2(x,y))-.5;
 vec2 edge=(.5-abs(q))*vec2(width,height);
 float fine=1.-smoothstep(.006,.032,pixel);
 float grit=noise(p*vec2(27.,49.))-.5;
 float joint=glaze?.0029:stone?.0082:red?.0036:stock?.0058:.0045;
 joint+=fine*grit*(glaze?.0008:stone?.008:.004);
 float dist=min(edge.x,edge.y);
 float aa=max(.0013,pixel*.52);
 float seam=(1.-smoothstep(joint-aa,joint+aa,dist))*min(1.,joint*2./aa);
 float salt=stock?.65:red?.43:stone?.56:clinker?.61:glaze?.109:.077;
 float burn=(stock||clinker||red)?smoothstep(.87,.985,fired)*(.35+.24*oxide):0.;
 vec3 clay=dye*(1.+(oxide-.5)*salt-burn);
 clay*=1.+vec3(.19,.042,-.13)*(fired-.46)*(glaze||wash?.16:1.);
 if(wash){
  float chip=smoothstep(.77,.865,rain*.55+cloud*.3+grit*.17+oxide*.19+damp*.18);
  clay=mix(clay,vec3(.26,.083,.045)*(.83+.4*fired),chip);
  seam*=.32+chip*.58;
 }
 vec3 lime=glaze?vec3(.152,.13,.102):clinker?vec3(.20,.175,.158):
           stock?vec3(.271,.227,.156):stone?vec3(.36,.305,.248):vec3(.403,.346,.274);
 if(wash)lime=dye*.63;
 vec2 lip=sign(q)*(1.-smoothstep(vec2(joint),vec2(joint+.009),edge));
 float crown=(q.y>0.?.19:-.26)*abs(lip.y);
 clay*=1.+fine*((glaze?.035:.29)*grit+crown-.085*abs(lip.x));
 lime*=wear*(.76+.17*grit+.10*oxide);
 dye=mix(dye,mix(clay,lime,seam),resolve);
 float slope=resolve*fine*(1.-seam)*(wash?.20:glaze?.56:.44);
 n=normalize(n+slope*(horizontal*(lip.x+(fired-.5)*.12)+vertical*(lip.y+grit*.3)));
 roughness=clamp(roughness+resolve*(.12*(oxide-.5)+seam*(glaze?.58:.097)),.08,.98);
}
)LONDON"
