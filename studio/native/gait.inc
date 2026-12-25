// How a person on foot carries themself, wherever they are: getting up to
// speed, crouching, sliding, pulling up onto a ledge, and what the eye does
// about it. Feet and collision belong to whatever floor is being walked on.
constexpr float crouchSpeed06=2.8f,slideSpeed06=12.2f;
namespace Gait {
constexpr float drop=.70f; // how far the eyes sink in a crouch
struct Body {
 bool down,latched,fresh; // crouching now; held down by a pad press; asked for since the last tick
 float low,slide,rest;    // 0 standing to 1 crouched; seconds into a slide; wait before the next one
 float dip,dipSpeed,phase,swing,lean,wide,side;
 V from,to;float climb,climbTime; // hauling up onto a ledge
};
static Body body[2];
static bool wants(int who){return body[who].latched||(!who&&keys[17]);}
static void reset(){body[0]=body[1]={};}
static void ask(int who); // once a step for anyone on foot, before they are moved
// Come up to a pace quickly, not at once, and stop quicker than that.
static V gather(V v,V aim,float dt){
 const float a=len(aim),now=len(v);V d=aim-v;const float s=len(d),rate=(a<.01f?74.f:a>now+.2f?(now<4.f?62.f:27.f):52.f)*dt;
 return s>rate?v+d*(rate/s):aim;
}
// The velocity of someone on their feet. Crouching at a run is a slide: friction
// takes the speed off, and the body can only be steered a little.
static void ground(int who,V& v,V pace,V dir,float dt){
 auto& b=body[who];const float going=len(v);b.rest=mx(0,b.rest-dt);
 if(b.fresh&&b.slide<=0&&b.rest<=0&&going>6.4f){b.slide=.0001f;v=v*(mx(going,slideSpeed06)/going);}
 b.fresh=false;
 if(b.slide<=0){v=gather(v,pace,dt);return;}
 b.slide+=dt;float speed=len(v);const V along=speed>.01f?v/speed:dir;V turn=dir-along*dot(dir,along);turn.y=0;
 speed-=(8.6f+3.f*mn(1.f,b.slide))*dt;v=norm(along+turn*(1.5f*dt))*mx(0,speed);
 if(speed<3.4f||!b.down){b.slide=0;b.rest=.35f;}
}
static float pace(int who,bool fast){return body[who].down?crouchSpeed06:fast?runSpeed06:walkSpeed06;}
static void land(int who,float speed){if(speed>2.2f)body[who].dipSpeed-=mn(3.4f,speed*.17f);}
// The eye: sinks in a crouch, gives on landing, rides the stride a little and
// opens out with speed. Small on purpose. The crosshair stays on the eye ray.
static void feel(int who,float dt,float speed,float side,bool grounded){
 auto& b=body[who];dt=mn(dt,.05f);
 b.low+=(float(b.down)-b.low)*(1-expf(-(b.down?17.f:12.f)*dt));if(ab(b.low-float(b.down))<.002f)b.low=float(b.down);
 for(int k=0;k<2;k++){b.dipSpeed+=(-210*b.dip-23*b.dipSpeed)*dt*.5f;b.dip+=b.dipSpeed*dt*.5f;}
 if(ab(b.dip)<.0004f&&ab(b.dipSpeed)<.004f)b.dip=b.dipSpeed=0;
 const bool sliding=b.slide>0;
 b.phase+=mn(speed,12.f)*dt*(speed>6?.98f:1.42f);if(b.phase>6.2831853f)b.phase-=6.2831853f;
 const float ease=1-expf(-9*dt);
 b.swing+=((grounded&&!sliding?clamp(speed/9.8f,0,1):0)-b.swing)*ease;
 b.lean+=(clamp(side,-1,1)*(sliding?.045f:.011f)-b.lean)*ease;
 b.wide+=((sliding?.12f:clamp((speed-5.2f)/4.6f,0,1)*.085f)-b.wide)*(1-expf(-7*dt));
 if(speed<.05f&&grounded){b.swing*=1-ease;if(b.swing<.002f)b.swing=0;}
 if(ab(b.lean)<.0002f)b.lean=0;if(b.wide<.0005f)b.wide=0;
}
static Camera lens(Camera c,int who,bool sinks){
 auto& b=body[who];
 const float up=(sinks?-drop*b.low:0)+b.dip-.034f*b.swing*ab(sinf(b.phase))+.016f*b.swing,out=.020f*b.swing*cosf(b.phase);
 c.eye+=V{0,up,0}+c.right*out;
 if(b.lean!=0){const V r=c.right,u=c.up;c.right=r-u*b.lean;c.up=u+r*b.lean;}
 c.tanHalfY*=1+b.wide;return c;
}
}
