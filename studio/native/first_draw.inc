// The graphics driver only finishes a shader when something is first drawn with it,
// and separately for each way of drawing it: solid, seen through, cut off, into the
// sun's map. For an aircraft that is most of a second each, and three of its four
// ways were first met in the middle of a crash. So everything is drawn once, too
// small to see, while the game loads. The driver keeps the result on disk: this
// takes seconds the first time after an update and next to nothing from then on.
namespace FirstDraw {
using namespace Render::GPU;
static bool done[2];
static void blend(bool on){if(on){Enable(BLEND);BlendFunc(0x0302,0x0303);DepthMask(0);}else{Disable(BLEND);DepthMask(1);}}
static void aircraft(bool shadow){
 using namespace Flight;Model* m=nullptr;for(auto& f:fleet)if(!m&&f.vao)m=&f;if(!m)return;
 const auto& kit=AirFit::meshes[int(m-fleet)];static const Transform still[43]={};static const float shut[skinSlots07*8]={};
 if(!openingsAt)GenBuffers(1,&openingsAt);
 BindBuffer(UBO,palette);BufferData(UBO,sizeof still,still,STREAM);BindBufferBase(UBO,2,palette);BindBuffer(UBO,openingsAt);BufferData(UBO,sizeof shut,shut,STREAM);BindBufferBase(UBO,3,openingsAt);
 UseProgram(shadow?depth:shade);Disable(CULL);Uniform1ui(51,0);if(!shadow)Uniform1ui(52,0);
 auto both=[&]{BindVertexArray(m->vao);DrawElementsInstanced(TRIS,3,UINT32,nullptr,1);if(kit.vao&&kit.all.n>=3){BindVertexArray(kit.vao);DrawArrays(TRIS,0,3);}};
 both();Enable(0x3000);Enable(0x3001);both();Disable(0x3000);Disable(0x3001);
 if(!shadow){Uniform1ui(50,1);blend(true);both();blend(false);Uniform1ui(50,0);BindBufferBase(UBO,2,0);}
}
static void vehicles(bool shadow){
 using namespace Coach;static const Instance none{V{0,-900,0},1,0,0};
 Street::flushCuts();Street::Crush::upload(modelCount);UseProgram(shadow?depth:shade);Disable(CULL);BindBuffer(ARRAY,instances);BufferData(ARRAY,sizeof none,&none,STREAM);
 for(int k=0;k<2;k++){U vao=0;for(auto& c:cars)if((&c>=cars+9)==(k==1)&&c.vao&&!vao)vao=c.vao;if(!vao)continue;BindVertexArray(vao);DrawElementsInstanced(TRIS,3,UINT32,nullptr,1);if(!shadow){blend(true);DrawElementsInstanced(TRIS,3,UINT32,nullptr,1);blend(false);}}
}
static void people(bool shadow){
 using namespace Figures;if(!prepareGpu())return;static const Entry nobody={};const U none=0;
 BindBuffer(0x90d2,Figures::people);BufferData(0x90d2,sizeof nobody,&nobody,STREAM);BindBuffer(0x90d2,roll);BufferData(0x90d2,4,&none,STREAM);packedCount=-1;
 BindVertexArray(vao);BindBufferBase(0x90d2,6,Figures::people);BindBufferBase(0x90d2,7,roll);UseProgram(shadow?shadowShader:shader);Disable(CULL);Uniform1f(60,0);
 DrawElementsInstanced(TRIS,3,UINT32,nullptr,1);if(!shadow){blend(true);DrawElementsInstanced(TRIS,3,UINT32,nullptr,1);blend(false);}
 BindBufferBase(0x90d2,6,0);BindBufferBase(0x90d2,7,0);
}
static void horses(bool shadow){
 using namespace HorseModel;if(!prepareGpu())return;static const Entry none={};BindBuffer(0x90d2,store);BufferData(0x90d2,sizeof none,&none,STREAM);BindVertexArray(HorseModel::vao);BindBufferBase(0x90d2,6,store);
 UseProgram(shadow?HorseModel::shadowShader:HorseModel::shader);Disable(CULL);Uniform1f(60,0);DrawElementsInstanced(TRIS,3,UINT32,nullptr,1);BindBufferBase(0x90d2,6,0);
}
static void hands(bool shadow){
 if(Models06::prepare()){
  using namespace Models06;static const Vertex none[3]={};BindVertexArray(meshVAO);BindBuffer(ARRAY,vbo);BufferData(ARRAY,sizeof none,none,STREAM);Disable(CULL);UseProgram(shadow?sunShader:shader);DrawArrays(TRIS,0,3);
 }
 using namespace ArsenalArt;if(!ArsenalArt::prepareGpu()||total<3)return;
 Disable(CULL);BindVertexArray(vao);UseProgram(shadow?shadowShader:shader);for(int j=0;j<4;j++)Uniform3f(40+j,0,-900,0);if(!shadow)for(int j=44;j<46;j++)Uniform3f(j,0,0,0);DrawArrays(TRIS,0,3);
 if(!shadow&&!burning){flames[burning++]={V{0,-900,0},V{0,1,0},.01f,0,0,0,0};burn();}
}
static void plants(bool shadow){
 Disable(CULL);
 for(int k=0;k<2;k++){
  const int at=k?3:0;const int n=k?Terrain::sprays[0].n:Terrain::roots[0].n;UseProgram(plantPrograms[2*k+shadow]);BindVertexArray(plantVao[at]);
  if(!n){BindBuffer(ARRAY,plantStream[at]);if(k){static const Draw none={};BufferData(ARRAY,sizeof none,&none,STREAM);}else{static const Terrain::Plant none={};BufferData(ARRAY,sizeof none,&none,STREAM);}}
  DrawArraysInstanced(TRIS,0,3,1);
 }
}
// Everything laid over the picture.
static void haze(Camera cam,int width,int height){
 const V away=cam.eye-cam.dir*100;blend(true);DepthFunc(GEQUAL);Disable(CULL);
 if(!nearPanes){static Draw pane={};pane.p=away;Enable(CULL);BindVertexArray(glassVao);BindBuffer(ARRAY,glassStream);BufferData(ARRAY,sizeof pane,&pane,STREAM);UseProgram(glassProgram);DrawElementsInstanced(TRIS,18,0x1401,nullptr,1);Disable(CULL);}
 BindVertexArray(emptyVao);UseProgram(waterProgram);Uniform3f(196,0,0,0);Uniform3f(195,1,-900,0);DrawArrays(TRIS,0,6);Uniform3f(195,0,0,0);
 UseProgram(rainProgram);DrawArraysInstanced(TRIS,0,3,1);
 // Dust is laid down in a picture of its own, half the size.
 if(dustProgram){
  const Burst none{away,.1f,0,0,-1000,0,{}};dustPicture(width,height);BlendFunc(1,0x0303);BindVertexArray(effectVao);BindBuffer(ARRAY,effectStream);BufferData(ARRAY,sizeof none,&none,STREAM);UseProgram(effectProgram);Uniform1f(20,2);DrawArraysInstanced(TRIS,0,30,1);
  BindFramebuffer(FB,frameFbo);Viewport(0,0,width,height);ActiveTexture(T0+1);BindTexture(TEX,dustTex);ActiveTexture(T0);BindVertexArray(emptyVao);UseProgram(dustProgram);Disable(DEPTH_TEST);DrawArrays(TRIS,0,3);Enable(DEPTH_TEST);BlendFunc(0x0302,0x0303);
 }
 if(!beamN){beams[0]={};beams[0].p=away;beamN=1;renderBeams();beamN=0;blend(true);}
 if(Live::Stain::much()&&Live::Stain::ready()){using namespace Live::Stain;static const Row none={V{0,-900,0}};BindVertexArray(vao);BindBuffer(ARRAY,Live::Stain::stream);BufferData(ARRAY,sizeof none,&none,STREAM);UseProgram(shader);DrawArraysInstanced(TRIS,0,6,1);}
 if(Flight::Slipstream06::prepare()){using namespace Flight::Slipstream06;static const Strand none={};BindVertexArray(vao);BindBuffer(ARRAY,Flight::Slipstream06::stream);BufferData(ARRAY,sizeof none,&none,STREAM);UseProgram(ribbon);DrawArraysInstanced(TRIS,0,6,1);}
 if(Flight::CabinRush::readyMist()){using namespace Flight::CabinRush;static const Flight::CabinRush::Puff none={};BindVertexArray(mistVao);BindBuffer(ARRAY,mistStream);BufferData(ARRAY,sizeof none,&none,STREAM);UseProgram(mist);DrawArraysInstanced(TRIS,0,6,1);}
 Disable(BLEND);
}
static void all(Camera cam,int width,int height,bool shadow){
 if(done[shadow]||!mapMode)return;done[shadow]=true;
 aircraft(shadow);vehicles(shadow);people(shadow);horses(shadow);hands(shadow);plants(shadow);
 if(!shadow)haze(cam,width,height);
 // As it was found.
 BindBuffer(ARRAY,0);if(shadow){Enable(CULL);BindVertexArray(boxVao);UseProgram(depthProgram);}else{Disable(CULL);Enable(DEPTH_TEST);DepthMask(0);DepthFunc(GEQUAL);BindVertexArray(emptyVao);}
}
}
