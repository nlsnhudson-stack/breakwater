// Optional Studio overrides. See face-bank.mjs. Swap all six slots between
// frames, never while the parallel skinning jobs are reading them.
struct FaceOverride {
 U mask,hair,specs,skin,dye,eye;
 float shape[8],width,height;
 Performance poses[8];
};
struct FaceBank { U magic,version;FaceOverride heads[6]; };
static_assert(sizeof(FaceBank)==8+6*352);
static FaceBank faceBank;
static bool usableFace(const FaceOverride& a){
 if(a.mask>63||a.hair>U(Mohawk-Buzz+1)||a.specs>1||(a.skin|a.dye|a.eye)>0xffffffu)return false;
 auto validUnit=[](float x){return x>=-1&&x<=1;};
 for(float x:a.shape)if(!validUnit(x))return false;
 if(!validUnit(a.width)||!validUnit(a.height)||a.shape[6]<0||a.shape[7]<0)return false;
 for(const auto& p:a.poses){
  const float values[]={p.mouth,p.smile,p.brow,p.slant,p.lids,p.gaze,p.above,p.twistFace,p.clench};
  for(float x:values)if(!validUnit(x))return false;
  if(p.mouth<0||p.clench<0)return false;
 }
 return true;
}
static void refreshFaces(){
 static U frame;
 if(frame++%60)return;
 H f=openf("faces.bin");if(!valid(f))return;
 FaceBank next;
 bool ok=GetFileSize(f,nullptr)==sizeof next&&get(f,&next,sizeof next);
 closef(f);
 if(!ok||next.magic!=0x43465742u||next.version!=1)return;
 for(const auto& a:next.heads)if(!usableFace(a))return;
 if(memcmp(&faceBank,&next,sizeof next)){
  faceBank=next;
  if(isTest)logline("FACES Studio bank loaded");
 }
}
static const Performance& performance(U h,FacePose id){
 const auto& a=faceBank.heads[h];
 return a.mask?a.poses[id]:portraits[h].poses[id];
}
static void applyFace(Look& l){
 if(!faceBank.magic)return;
 U h=0;while(h<6&&!(l.kit&bit(Piece(HeadA+h))))++h;
 if(h==6)return;
 const auto& a=faceBank.heads[h];if(!a.mask)return;
 // Change the render copy only. Keep occupational hats and the underlying
 // NPC wardrobe, so restoring a slot also works on existing people.
 if(a.width!=0)l.across=1+.13f*a.width;
 if(a.height!=0)l.high=1+.09f*a.height;
 if((a.mask&2)&&!(l.kit&(bit(Piece(HoodUp+1))-bit(Cap)))){
  l.kit&=~(bit(Beard)-bit(Buzz));
  if(a.hair)l.kit|=bit(Piece(Buzz+a.hair-1));
 }
 if(a.mask&4){l.kit&=~bit(Specs);if(a.specs)l.kit|=bit(Specs);}
 if(a.mask&8)l.colour[Skin]=a.skin;
 if(a.mask&16)l.colour[Hair]=l.colour[Brow]=a.dye;
 if(a.mask&32)l.colour[Eye]=a.eye;
}
