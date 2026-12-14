// NPC/traffic density by deterministic rank fade (item 3).
// The authored population is fixed, so density is raised where it is seen:
// agents stay fully drawn inside the old range, then a rank-selected
// fraction survives out to a longer range instead of every pedestrian,
// bus and traffic light vanishing at one hard distance. Rank is a stable
// hash of the agent/signal index, so the surviving set does not flicker
// frame to frame and both split-screen eyes agree. Buses (kind 1) and
// signals get the longest reach: they are the landmarks of a street.
// Menu toggle: NpcDensity06::enabled (default on; off = old hard ranges).
#pragma once
namespace NpcDensity06 {
static bool enabled=true;
static int keptFar,culledFar; // per-draw diagnostics, reset by Actors::draw
static float rank(U seed){
 U h=seed*2654435761u;h^=h>>15;h*=2246822519u;h^=h>>13;
 return float(h>>8)*(1.f/16777216.f);
}
// Survival probability at distance d for a class whose full-density range
// is `full` and whose rank-faded reach is `reach`. Smoothstep falloff so
// the far field thins gradually; 1 inside full, 0 at reach.
static float survival(float d,float full,float reach){
 if(d<=full)return 1.f;
 if(d>=reach)return 0.f;
 float t=(d-full)/(reach-full);
 return 1.f-t*t*(3.f-2.f*t);
}
enum Class {Pedestrian,Vehicle,Bus,Rail,Signal,Ship};
// Extended reach per class; full ranges match the pre-existing cutoffs.
static float reach(Class c){
 if(!enabled)return c==Pedestrian?167.f:c==Rail?620.f:c==Ship?1950.f:
                    c==Signal?290.f:438.f;
 return c==Pedestrian?285.f:c==Bus?820.f:c==Signal?560.f:
        c==Rail?760.f:c==Ship?1950.f:660.f;
}
static float full(Class c){
 return c==Pedestrian?167.f:c==Rail?620.f:c==Ship?1950.f:
        c==Signal?290.f:c==Bus?520.f:438.f;
}
// Decide one agent/signal. `d2` is squared distance to the camera.
static bool keep(Class c,U seed,float d2){
 float r=reach(c);
 if(d2>r*r)return false;
 if(!enabled)return true;
 float d=__builtin_sqrtf(d2);
 float p=survival(d,full(c),r);
 if(p>=1.f)return true;
 bool kept=rank(seed)<p;
 if(kept)++keptFar;else ++culledFar;
 return kept;
}
}
