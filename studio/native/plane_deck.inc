// The cockpit and the way to it. planes.mjs lists what is solid there: floors,
// steps, seats, consoles, walls, the door folded back. Beyond a line across the
// cabin whoever walks is moved among those by Upright, tilted or not.
struct Fore {float near,wide,above,tall,stand,floor;V lo,hi;U cut[2];int n;struct Box {V lo,hi;} box[96];};
static Fore fore[count];
static bool readFore(H f,int id){
 U n;auto& r=fore[id];r={};if(!get(f,&n,4)||n>96||!get(f,r.box,n*sizeof(Fore::Box))||!get(f,&r,56))return false;
 r.n=int(n);return true;
}
static_assert(__builtin_offsetof(Fore,n)==56);
// How far forward anybody can stand: up against the panel.
// How far back the inside of the skin is drawn round somebody in the cockpit.
static float frameEnd(int model){return single[model]?-2.2f*grown:cabin[model].z0;}
static float deckFront(int model){return fleet[model].spec.eye.z-.95f*grown;}
static bool inFore(int model,V p){
 auto& f=fore[model];if(!f.n)return false;
 if(p.z<f.near&&p.y>f.above&&(p.z<cabin[model].z0||ab(p.x)<f.wide))return true;
 return p.x>f.lo.x&&p.y>f.lo.y&&p.z>f.lo.z&&p.x<f.hi.x&&p.y<f.hi.y&&p.z<f.hi.z;
}
// Inside the walls of the cockpit, for the eye of a camera.
static bool inDeck(int model,V p){
 auto& f=fore[model];return f.n&&p.z<cabin[model].z0+.1f&&p.z>deckFront(model)&&p.y>f.floor-.1f&&p.y<fleet[model].spec.eye.y+1.3f*grown&&ab(p.x)<cabin[model].half;
}
static bool inWay(int model,V p,float pad){auto& f=fore[model];for(int i=0;i<f.n;i++){auto& b=f.box[i];if(p.x>b.lo.x-pad&&p.x<b.hi.x+pad&&p.y>b.lo.y-pad&&p.y<b.hi.y+pad&&p.z>b.lo.z-pad&&p.z<b.hi.z+pad)return true;}return false;}
