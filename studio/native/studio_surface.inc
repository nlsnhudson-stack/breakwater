// Only Studio render copies carry palette indices. Original assets retain RGB.
namespace StudioSurface {
 struct Entry {float tint[3],kind,detail[4],joint[3],origin;};
 static_assert(sizeof(Entry)==48);
 static Entry rows[4096];
 static U count;
 static bool glazing;
 static bool has(U ink){
  U i=(ink&0xffffffu)-0x01f000u;
  return i<count&&rows[i].kind>0;
 }
 static void load(){
  if(!opt("--studio-materials"))return;
  H f=openf("studio.materials");
  if(!valid(f))fail("Studio materials");
  U bytes=GetFileSize(f,nullptr);
  if(!bytes||bytes>sizeof rows||bytes%sizeof(Entry)||!get(f,rows,bytes))fail("Material table size");
  count=bytes/sizeof(Entry);closef(f);
 }
}
