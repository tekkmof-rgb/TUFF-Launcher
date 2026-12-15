#include "raylib.h"
#include "raymath.h"
#include <vector>
#include <cmath>
#include <cstdlib>
#include <algorithm>

struct ResourceNode { Vector3 pos; int type; bool alive=true; };
struct Structure { Vector3 pos; bool door=false; bool open=false; int lock=0; };

static float heightAt(float x,float z) {
    return 1.65f*sinf(x*0.025f)*cosf(z*0.022f)
         + 0.85f*sinf((x+z)*0.043f)
         + 0.32f*cosf(z*0.085f+x*0.031f);
}
static Vector3 normalAt(float x,float z) {
    const float e=0.25f;
    return Vector3Normalize({heightAt(x-e,z)-heightAt(x+e,z),2.0f,
                             heightAt(x,z-e)-heightAt(x,z+e)});
}
static Mesh makeTerrain(int resolution,float size) {
    Mesh m{};
    m.vertexCount=resolution*resolution;
    m.triangleCount=(resolution-1)*(resolution-1)*2;
    m.vertices=(float*)MemAlloc(m.vertexCount*3*sizeof(float));
    m.normals=(float*)MemAlloc(m.vertexCount*3*sizeof(float));
    m.texcoords=(float*)MemAlloc(m.vertexCount*2*sizeof(float));
    m.indices=(unsigned short*)MemAlloc(m.triangleCount*3*sizeof(unsigned short));
    for(int z=0;z<resolution;z++) for(int x=0;x<resolution;x++) {
        int i=z*resolution+x;
        float wx=((float)x/(resolution-1)-0.5f)*size;
        float wz=((float)z/(resolution-1)-0.5f)*size;
        Vector3 n=normalAt(wx,wz);
        m.vertices[i*3]=wx; m.vertices[i*3+1]=heightAt(wx,wz); m.vertices[i*3+2]=wz;
        m.normals[i*3]=n.x; m.normals[i*3+1]=n.y; m.normals[i*3+2]=n.z;
        m.texcoords[i*2]=(float)x/(resolution-1)*24.0f;
        m.texcoords[i*2+1]=(float)z/(resolution-1)*24.0f;
    }
    int t=0;
    for(int z=0;z<resolution-1;z++) for(int x=0;x<resolution-1;x++) {
        unsigned short a=(unsigned short)(z*resolution+x);
        unsigned short b=(unsigned short)(a+1);
        unsigned short c=(unsigned short)(a+resolution);
        unsigned short d=(unsigned short)(c+1);
        m.indices[t++]=a; m.indices[t++]=c; m.indices[t++]=b;
        m.indices[t++]=b; m.indices[t++]=c; m.indices[t++]=d;
    }
    UploadMesh(&m,false);
    return m;
}
static Color nodeColor(int t) {
    if(t==1) return {125,130,133,255};
    if(t==2) return {154,99,61,255};
    return {214,185,69,255};
}
static void drawTree(Vector3 p,float scale) {
    // raylib DrawCylinder starts at its position and grows upward.
    // Keep the trunk base exactly on the sampled terrain height.
    float h=2.65f*scale;
    DrawCylinder({p.x,p.y,p.z},0.23f*scale,0.16f*scale,h,10,{83,57,38,255});
    // Bark grooves and sunlit ridges give the trunk visible surface detail.
    for(int k=0;k<7;k++) {
        float a=(float)k*PI/3.5f;
        float x=p.x+cosf(a)*0.205f*scale;
        float z=p.z+sinf(a)*0.205f*scale;
        DrawCylinder({x,p.y+0.12f*scale,z},0.012f*scale,0.008f*scale,h*0.88f,5,
                     (k%2)?Color{111,76,48,255}:Color{61,43,31,255});
    }
    // Layered, irregular foliage instead of a single smooth floating cone.
    DrawCylinder({p.x,p.y+h*0.55f,p.z},0.0f,1.22f*scale,2.35f*scale,10,{35,78,43,255});
    DrawCylinder({p.x,p.y+h*0.92f,p.z},0.0f,0.91f*scale,1.95f*scale,10,{43,94,49,255});
    DrawCylinder({p.x,p.y+h*1.22f,p.z},0.0f,0.59f*scale,1.42f*scale,10,{55,108,57,255});
    for(int k=0;k<9;k++) {
        float a=(float)k*2.39996f;
        float y=p.y+(2.0f+0.19f*(float)(k%4))*scale;
        Vector3 leaf={p.x+cosf(a)*0.72f*scale,y,p.z+sinf(a)*0.72f*scale};
        DrawSphere(leaf,0.52f*scale,(k%3==0)?Color{48,99,49,255}:Color{39,86,43,255});
    }
}
static void drawOreNode(const ResourceNode& n) {
    // Faceted, readable ore deposits instead of placeholder smooth spheres.
    Color base=nodeColor(n.type);
    DrawSphereEx({n.pos.x,n.pos.y+0.48f,n.pos.z},0.72f,5,7,base);
    DrawSphereEx({n.pos.x+0.34f,n.pos.y+0.34f,n.pos.z-0.18f},0.43f,4,6,ColorLerp(base,BLACK,0.22f));
    DrawSphereEx({n.pos.x-0.28f,n.pos.y+0.27f,n.pos.z+0.22f},0.34f,4,6,ColorLerp(base,WHITE,0.10f));
    Color vein=n.type==1?Color{190,198,202,255}:n.type==2?Color{205,139,92,255}:Color{244,211,91,255};
    for(int k=0;k<5;k++) {
        float a=(float)k*1.2566f;
        Vector3 p={n.pos.x+cosf(a)*0.43f,n.pos.y+0.57f+(k%2)*0.12f,n.pos.z+sinf(a)*0.43f};
        DrawSphereEx(p,0.075f,3,5,vein);
    }
}
static void drawHands2D(int w,int h) {
    // Camera-locked first-person sleeves and hands, with layered fabric/skin shading.
    const Color cloth={31,39,36,255}, clothMid={55,65,56,255}, clothLight={83,91,73,255};
    const Color skin={157,105,76,255}, skinMid={184,128,94,255}, skinLight={211,157,119,255};
    const Color seam={24,30,28,255}, crease={125,78,57,255};
    DrawTriangle({w*0.17f,(float)h},{w*0.365f,h*0.73f},{w*0.465f,h*0.94f},cloth);
    DrawTriangle({w*0.83f,(float)h},{w*0.635f,h*0.73f},{w*0.535f,h*0.94f},cloth);
    DrawTriangle({w*0.205f,(float)h},{w*0.372f,h*0.755f},{w*0.447f,h*0.94f},clothMid);
    DrawTriangle({w*0.795f,(float)h},{w*0.628f,h*0.755f},{w*0.553f,h*0.94f},clothMid);
    DrawLineEx({w*0.345f,h*0.82f},{w*0.435f,h*0.96f},3.0f,seam);
    DrawLineEx({w*0.655f,h*0.82f},{w*0.565f,h*0.96f},3.0f,seam);
    for(int i=0;i<8;i++) {
        float t=(float)i/8.0f;
        DrawLineEx({w*(0.30f+t*0.12f),h*(0.88f+t*0.06f)},
                   {w*(0.32f+t*0.12f),h*(0.90f+t*0.06f)},1.4f,clothLight);
        DrawLineEx({w*(0.70f-t*0.12f),h*(0.88f+t*0.06f)},
                   {w*(0.68f-t*0.12f),h*(0.90f+t*0.06f)},1.4f,clothLight);
    }
    // Cuffs and palms are larger and sit naturally at the sleeve ends.
    DrawEllipse((int)(w*0.444f),(int)(h*0.905f),(int)(w*0.055f),(int)(h*0.043f),seam);
    DrawEllipse((int)(w*0.556f),(int)(h*0.905f),(int)(w*0.055f),(int)(h*0.043f),seam);
    DrawEllipse((int)(w*0.444f),(int)(h*0.884f),(int)(w*0.049f),(int)(h*0.045f),skin);
    DrawEllipse((int)(w*0.556f),(int)(h*0.884f),(int)(w*0.049f),(int)(h*0.045f),skin);
    DrawEllipse((int)(w*0.435f),(int)(h*0.868f),(int)(w*0.033f),(int)(h*0.022f),skinLight);
    DrawEllipse((int)(w*0.565f),(int)(h*0.868f),(int)(w*0.033f),(int)(h*0.022f),skinLight);
    for(int i=0;i<4;i++) {
        float off=(float)i*7.0f;
        DrawLineEx({w*0.412f+off,h*0.884f},{w*0.431f+off,h*0.901f},1.7f,crease);
        DrawLineEx({w*0.588f-off,h*0.884f},{w*0.569f-off,h*0.901f},1.7f,crease);
    }
}

struct LootContainer { Vector3 pos; bool opened=false; int kind=0; };
static void drawCrate(Vector3 p, bool opened) {
    Color wood={112,75,43,255}, edge={65,48,34,255};
    DrawCube({p.x,p.y+0.38f,p.z},1.15f,0.76f,0.9f,wood);
    DrawCubeWires({p.x,p.y+0.38f,p.z},1.15f,0.76f,0.9f,edge);
    for(int i=-1;i<=1;i++) DrawCube({p.x+i*0.34f,p.y+0.39f,p.z-0.46f},0.055f,0.72f,0.035f,{151,111,67,255});
    if(opened) DrawCube({p.x,p.y+0.82f,p.z+0.12f},1.18f,0.12f,0.92f,{83,61,39,255});
    else DrawCube({p.x,p.y+0.79f,p.z},1.18f,0.12f,0.94f,{137,94,52,255});
}
static void drawBarrel(Vector3 p, Color c) {
    DrawCylinder({p.x,p.y,p.z},0.38f,0.38f,1.05f,12,c);
    DrawCylinderWires({p.x,p.y,p.z},0.38f,0.38f,1.05f,12,{48,52,49,255});
    for(float y: {0.22f,0.72f}) DrawCylinder({p.x,p.y+y,p.z},0.395f,0.395f,0.055f,12,{64,69,66,255});
}
static void drawWarehouse(Vector3 p) {
    DrawCube({p.x,p.y+2.2f,p.z},15.0f,4.4f,10.0f,{111,119,111,255});
    DrawCube({p.x,p.y+4.55f,p.z},15.8f,0.35f,10.8f,{65,75,70,255});
    DrawCube({p.x,p.y+2.0f,p.z-5.08f},5.2f,3.8f,0.12f,{55,65,61,255});
    DrawCube({p.x-3.1f,p.y+2.0f,p.z-5.16f},0.12f,4.0f,0.18f,{174,179,164,255});
    DrawCube({p.x+3.1f,p.y+2.0f,p.z-5.16f},0.12f,4.0f,0.18f,{174,179,164,255});
    DrawCube({p.x,p.y+4.1f,p.z-5.16f},6.3f,0.12f,0.18f,{174,179,164,255});
    DrawCube({p.x-7.58f,p.y+2.2f,p.z},0.25f,4.4f,10.0f,{55,65,61,255});
    DrawCube({p.x+7.58f,p.y+2.2f,p.z},0.25f,4.4f,10.0f,{55,65,61,255});
}
static void drawGasStation(Vector3 p) {
    DrawCube({p.x,p.y+1.6f,p.z},9.0f,3.2f,7.0f,{176,166,135,255});
    DrawCube({p.x,p.y+3.35f,p.z},9.5f,0.28f,7.5f,{79,87,82,255});
    DrawCube({p.x,p.y+1.5f,p.z-3.56f},3.0f,2.4f,0.10f,{54,67,65,255});
    DrawCube({p.x-5.2f,p.y+2.0f,p.z+1.0f},0.5f,4.0f,0.5f,{190,190,177,255});
    DrawCube({p.x-5.2f,p.y+4.1f,p.z+1.0f},4.0f,0.25f,4.0f,{190,190,177,255});
    DrawCube({p.x-5.2f,p.y+2.8f,p.z+1.0f},3.4f,0.18f,3.4f,{180,52,43,255});
    DrawCube({p.x-5.2f,p.y+1.3f,p.z+1.0f},0.65f,1.4f,0.65f,{76,83,82,255});
}
static void drawPort(Vector3 p) {
    DrawCube({p.x,p.y+0.22f,p.z},22.0f,0.44f,14.0f,{103,91,72,255});
    for(int i=0;i<4;i++) {
        float x=p.x-7.0f+i*4.6f;
        DrawCube({x,p.y+1.8f,p.z-3.5f},3.7f,3.2f,3.2f,(i%2)?Color{104,119,116,255}:Color{139,104,72,255});
        DrawCubeWires({x,p.y+1.8f,p.z-3.5f},3.7f,3.2f,3.2f,{48,57,55,255});
    }
    DrawCube({p.x+8.0f,p.y+3.5f,p.z+2.0f},0.35f,7.0f,0.35f,{66,72,69,255});
    DrawCube({p.x+5.0f,p.y+6.9f,p.z+2.0f},6.3f,0.28f,0.28f,{66,72,69,255});
    DrawCube({p.x+7.5f,p.y+5.0f,p.z+2.0f},0.25f,3.8f,0.25f,{66,72,69,255});
}

static void drawMapOverlay(const Camera3D& camera, float yaw, const std::vector<ResourceNode>& nodes, int screenW, int screenH) {
    const int panel=540, mapSize=492;
    const int x=(screenW-panel)/2, y=(screenH-panel)/2;
    const int mx=x+(panel-mapSize)/2, my=y+34;
    const float range=160.0f;
    const float scale=(float)mapSize/(range*2.0f);
    DrawRectangle(0,0,screenW,screenH,{0,0,0,145});
    DrawRectangle(x,y,panel,panel,{14,20,24,245});
    DrawRectangleLines(x,y,panel,panel,{116,143,128,255});
    DrawText("WORLD MAP",x+22,y+12,22,RAYWHITE);
    DrawText("M  CLOSE",x+panel-112,y+17,13,{180,196,185,255});
    DrawRectangle(mx,my,mapSize,mapSize,{48,66,52,255});
    // Square world grid, one line every 20 metres.
    for(int i=-8;i<=8;i++) {
        int gx=mx+mapSize/2+(int)(i*20.0f*scale);
        int gy=my+mapSize/2+(int)(i*20.0f*scale);
        DrawLine(gx,my,gx,my+mapSize,{91,112,83,170});
        DrawLine(mx,gy,mx+mapSize,gy,{91,112,83,170});
    }
    DrawRectangleLines(mx,my,mapSize,mapSize,{150,166,135,255});
    // Resource deposits are plotted relative to the player.
    for(const auto& n:nodes) if(n.alive && n.type>0) {
        float dx=n.pos.x-camera.position.x;
        float dz=n.pos.z-camera.position.z;
        if(fabsf(dx)>range || fabsf(dz)>range) continue;
        int px=mx+mapSize/2+(int)(dx*scale);
        int py=my+mapSize/2-(int)(dz*scale);
        Color c=n.type==1?Color{175,181,185,255}:n.type==2?Color{190,119,70,255}:Color{225,194,70,255};
        DrawCircle(px,py,4.0f,c);
    }
    // Player marker points in the direction the camera faces.
    Vector2 center={(float)(mx+mapSize/2),(float)(my+mapSize/2)};
    Vector2 tip={center.x+sinf(yaw)*13.0f,center.y-cosf(yaw)*13.0f};
    Vector2 left={center.x+sinf(yaw+2.55f)*9.0f,center.y-cosf(yaw+2.55f)*9.0f};
    Vector2 right={center.x+sinf(yaw-2.55f)*9.0f,center.y-cosf(yaw-2.55f)*9.0f};
    DrawTriangle(tip,left,right,{100,220,150,255});
    DrawCircleLines((int)center.x,(int)center.y,11,{235,245,235,255});
    DrawText("N",mx+mapSize/2-5,my+7,14,RAYWHITE);
    DrawText("STONE",x+22,y+panel-23,12,{190,197,203,255});
    DrawCircle(x+90,y+panel-17,4,{175,181,185,255});
    DrawText("METAL",x+112,y+panel-23,12,{205,151,108,255});
    DrawCircle(x+175,y+panel-17,4,{190,119,70,255});
    DrawText("SULFUR",x+198,y+panel-23,12,{225,194,70,255});
    DrawText("YOU",x+panel-62,y+panel-23,12,{100,220,150,255});
}
static Texture2D makeGroundTexture() {
    Image noise=GenImagePerlinNoise(512,512,0,0,5.5f);
    Image tex=GenImageColor(512,512,{70,83,54,255});
    for(int y=0;y<512;y++) for(int x=0;x<512;x++) {
        Color n=GetImageColor(noise,x,y);
        float v=(float)n.r/255.0f;
        float fine=(float)((x*17+y*31+(x*y)%97)%23)/23.0f;
        float k=0.72f+v*0.48f+fine*0.12f;
        Color c={(unsigned char)Clamp(68*k,0,255),(unsigned char)Clamp(91*k,0,255),(unsigned char)Clamp(48*k,0,255),255};
        if(v<0.24f) c=ColorLerp(c,{77,67,48,255},0.42f);
        if(v>0.78f) c=ColorLerp(c,{105,111,75,255},0.35f);
        ImageDrawPixel(&tex,x,y,c);
    }
    UnloadImage(noise);
    Texture2D result=LoadTextureFromImage(tex);
    SetTextureWrap(result,TEXTURE_WRAP_REPEAT);
    UnloadImage(tex);
    return result;
}
int main() {
    const int screenW=1440,screenH=900;
    // Disable 4x MSAA: expensive on entry-level GPUs; use normal antialiasing from the driver if desired.
    InitWindow(screenW,screenH,"STONEWAKE | Survival");
    SetTargetFPS(120);
    DisableCursor();
    SetExitKey(KEY_NULL);

    Mesh terrainMesh=makeTerrain(181,720.0f);
    Model terrainModel=LoadModelFromMesh(terrainMesh);
    Texture2D groundTexture=makeGroundTexture();
    terrainModel.materials[0].maps[MATERIAL_MAP_DIFFUSE].texture=groundTexture;
    terrainModel.materials[0].maps[MATERIAL_MAP_DIFFUSE].color=WHITE;
    Camera3D camera{};
    camera.position={0,4.0f,10.0f}; camera.target={0,4.0f,9.0f};
    camera.up={0,1,0}; camera.fovy=76.0f; camera.projection=CAMERA_PERSPECTIVE;
    float yaw=PI,pitch=-0.08f,verticalVelocity=0;
    bool grounded=false;
    bool mapOpen=false;
    int wood=0,stone=0,metal=0,sulfur=0;
    std::vector<ResourceNode> nodes;
    std::vector<Structure> structures;
    std::vector<LootContainer> loot={{{-85,heightAt(-85,-95),-95},false,0},{{-91,heightAt(-91,-92),-92},false,1},{{112,heightAt(112,74),74},false,0},{{108,heightAt(108,79),79},false,1},{{-145,heightAt(-145,132),132},false,0},{{-139,heightAt(-139,128),128},false,1},{{-80,heightAt(-80,-90),-90},false,0},{{116,heightAt(116,72),72},false,0},{{-142,heightAt(-142,130),130},false,0}};
    std::srand(7319);
    for(int i=0;i<230;i++) {
        float x=(float)(std::rand()%640-320),z=(float)(std::rand()%640-320);
        if(fabsf(x)<12&&fabsf(z)<12) continue;
        int type=(i%19==0)?3:(i%13==0)?2:(i%5==0)?1:0;
        nodes.push_back({{x,heightAt(x,z),z},type,true});
    }

    while(!WindowShouldClose()) {
        float dt=std::min(GetFrameTime(),0.033f);
        if(IsKeyPressed(KEY_ESCAPE)) { if(IsCursorHidden()) EnableCursor(); else DisableCursor(); }
        if(IsKeyPressed(KEY_M)) mapOpen=!mapOpen;
        if(IsCursorHidden()) {
            Vector2 md=GetMouseDelta(); yaw-=md.x*0.0024f; pitch=Clamp(pitch-md.y*0.0024f,-1.42f,1.42f);
        }
        Vector3 forward={sinf(yaw),0,cosf(yaw)},right={cosf(yaw),0,-sinf(yaw)};
        Vector3 movement={0,0,0};
        if(IsKeyDown(KEY_W)) movement=Vector3Add(movement,forward);
        if(IsKeyDown(KEY_S)) movement=Vector3Subtract(movement,forward);
        if(IsKeyDown(KEY_D)) movement=Vector3Add(movement,right);
        if(IsKeyDown(KEY_A)) movement=Vector3Subtract(movement,right);
        if(Vector3Length(movement)>0) movement=Vector3Normalize(movement);
        float speed=IsKeyDown(KEY_LEFT_SHIFT)?10.5f:6.5f;
        camera.position.x+=movement.x*speed*dt;
        camera.position.z+=movement.z*speed*dt;
        float floorY=heightAt(camera.position.x,camera.position.z)+1.72f;
        if(IsKeyPressed(KEY_SPACE)&&grounded) { verticalVelocity=6.8f; grounded=false; }
        verticalVelocity-=18.0f*dt; camera.position.y+=verticalVelocity*dt;
        if(camera.position.y<floorY) { camera.position.y=floorY; verticalVelocity=0; grounded=true; }
        Vector3 view={sinf(yaw)*cosf(pitch),sinf(pitch),cosf(yaw)*cosf(pitch)};
        camera.target=Vector3Add(camera.position,view);

        if(IsKeyPressed(KEY_B)) {
            Vector3 p=Vector3Add(camera.position,Vector3Scale(forward,3.8f));
            p.y=heightAt(p.x,p.z)+0.18f; structures.push_back({p,false,false,0});
        }
        if(IsKeyPressed(KEY_F)) {
            Vector3 p=Vector3Add(camera.position,Vector3Scale(forward,3.0f));
            p.y=heightAt(p.x,p.z); structures.push_back({p,true,false,0});
        }
        if(IsKeyPressed(KEY_L)) for(auto it=structures.rbegin();it!=structures.rend();++it)
            if(it->door&&Vector3Distance(it->pos,camera.position)<5.0f) { it->lock=(it->lock+1)%3; break; }
        if(IsKeyPressed(KEY_E)) {
            bool used=false;
            int lootBest=-1; float lootDistance=3.6f;
            for(int i=0;i<(int)loot.size();i++) if(!loot[i].opened) {
                float d=Vector3Distance(camera.position,loot[i].pos);
                if(d<lootDistance) { lootDistance=d; lootBest=i; }
            }
            if(lootBest>=0) {
                loot[lootBest].opened=true;
                if(loot[lootBest].kind==0) { wood+=45; stone+=25; }
                else { metal+=18; sulfur+=12; }
                used=true;
            }
            for(auto &s:structures) if(s.door&&Vector3Distance(s.pos,camera.position)<4.0f) {
                if(s.lock==0) s.open=!s.open;
                used=true; break;
            }
            if(!used) {
                int best=-1; float nearest=3.8f;
                for(int i=0;i<(int)nodes.size();i++) if(nodes[i].alive) {
                    float d=Vector3Distance(camera.position,nodes[i].pos);
                    if(d<nearest) { nearest=d; best=i; }
                }
                if(best>=0) {
                    auto &n=nodes[best];
                    if(n.type==0) wood+=30; else if(n.type==1) stone+=20; else if(n.type==2) metal+=15; else sulfur+=15;
                    n.alive=false;
                }
            }
        }

        BeginDrawing();
        ClearBackground({137,181,211,255});
        BeginMode3D(camera);
        DrawModel(terrainModel,{0,0,0},1.0f,WHITE);
        DrawPlane({0,-1.5f,0},{1000,1000},{59,103,133,255});
        // Distance culling + level of detail: avoid submitting thousands of tiny
        // draw calls for trees that are far away or outside useful gameplay range.
        for(const auto &n:nodes) if(n.alive) {
            float dx=n.pos.x-camera.position.x, dz=n.pos.z-camera.position.z;
            float d2=dx*dx+dz*dz;
            if(d2>14400.0f) continue; // 120 m render distance
            if(n.type==0) {
                float scale=0.82f+(float)(abs((int)(n.pos.x*13))%5)*0.035f;
                if(d2<1600.0f) {
                    drawTree(n.pos,scale); // full detail within 40 m
                } else {
                    // Cheap silhouette for distant trees: only two primitives.
                    float h=2.65f*scale;
                    DrawCylinder({n.pos.x,n.pos.y,n.pos.z},0.20f*scale,0.15f*scale,h,6,{83,57,38,255});
                    DrawCylinder({n.pos.x,n.pos.y+h*0.75f,n.pos.z},0.0f,0.95f*scale,2.7f*scale,6,{42,88,46,255});
                }
            } else {
                drawOreNode(n);
            }
        }
        const Vector3 warehouse={-85,heightAt(-85,-95),-95};
        const Vector3 station={112,heightAt(112,74),74};
        const Vector3 port={-145,heightAt(-145,132),132};
        if(Vector3Distance(camera.position,warehouse)<190.0f) {
            drawWarehouse(warehouse);
            for(const auto &c:loot) if(Vector3Distance(c.pos,warehouse)<18.0f) drawCrate(c.pos,c.opened);
            drawBarrel({-91,heightAt(-91,-99),-99},{92,101,96,255});
            drawBarrel({-78,heightAt(-78,-99),-99},{92,101,96,255});
        }
        if(Vector3Distance(camera.position,station)<190.0f) {
            drawGasStation(station);
            for(const auto &c:loot) if(Vector3Distance(c.pos,station)<18.0f) drawCrate(c.pos,c.opened);
            drawBarrel({119,heightAt(119,78),78},{153,54,43,255});
        }
        if(Vector3Distance(camera.position,port)<210.0f) {
            drawPort(port);
            for(const auto &c:loot) if(Vector3Distance(c.pos,port)<18.0f) drawCrate(c.pos,c.opened);
            drawBarrel({-137,heightAt(-137,140),140},{92,101,96,255});
        }
        for(const auto &s:structures) {
            if(!s.door) {
                DrawCube({s.pos.x,s.pos.y,s.pos.z},4.0f,0.34f,4.0f,{139,106,70,255});
                DrawCube({s.pos.x,s.pos.y+0.20f,s.pos.z},3.82f,0.08f,3.82f,{173,137,91,255});
            } else {
                DrawCube({s.pos.x-1.0f,s.pos.y+1.1f,s.pos.z},0.18f,2.2f,0.22f,{94,65,42,255});
                DrawCube({s.pos.x+1.0f,s.pos.y+1.1f,s.pos.z},0.18f,2.2f,0.22f,{94,65,42,255});
                DrawCube({s.pos.x,s.pos.y+2.15f,s.pos.z},2.15f,0.18f,0.22f,{94,65,42,255});
                DrawCube({s.pos.x+(s.open?1.0f:0),s.pos.y+1.0f,s.pos.z+0.12f},1.8f,1.95f,0.12f,{132,91,55,255});
                DrawSphere({s.pos.x+0.58f,s.pos.y+1.0f,s.pos.z+0.23f},0.075f,GOLD);
            }
        }
        EndMode3D();
        drawHands2D(screenW,screenH);

        // Context-sensitive interaction hint: show only the nearest usable object.
        const char* actionHint=null;
        float hintDistance=4.0f;
        for(const auto& c:loot) if(!c.opened) {
            float d=Vector3Distance(camera.position,c.pos);
            if(d<hintDistance) { hintDistance=d; actionHint="E  OPEN SUPPLY CRATE"; }
        }
        for(const auto& n:nodes) if(n.alive) {
            float d=Vector3Distance(camera.position,n.pos);
            if(d<hintDistance) {
                hintDistance=d;
                actionHint=n.type==0?"E  GATHER WOOD":n.type==1?"E  MINE STONE":n.type==2?"E  MINE METAL":"E  MINE SULFUR";
            }
        }
        for(const auto& st:structures) if(st.door) {
            float d=Vector3Distance(camera.position,st.pos);
            if(d<hintDistance) { hintDistance=d; actionHint=st.lock==0?"E  OPEN / CLOSE DOOR":"DOOR LOCKED"; }
        }
        if(actionHint) {
            int tw=MeasureText(actionHint,18);
            DrawRectangle(screenW/2-tw/2-18,screenH-128,tw+36,34,{13,20,25,220});
            DrawText(actionHint,screenW/2-tw/2,screenH-120,18,RAYWHITE);
        }

        DrawRectangle(18,18,520,104,{13,20,25,218});
        DrawText("STONEWAKE",34,29,25,RAYWHITE);
        DrawText("SURVIVAL  /  FIELD TEST",190,36,14,{179,199,184,255});
        DrawText(TextFormat("WOOD %d   STONE %d   METAL %d   SULFUR %d",wood,stone,metal,sulfur),34,75,17,RAYWHITE);
        DrawRectangle(18,screenH-76,600,58,{13,20,25,190});
        DrawText("WASD move  |  SHIFT run  |  SPACE jump  |  E gather / loot / door",30,screenH-65,15,RAYWHITE);
        DrawText("B foundation  |  F door  |  L lock mode  |  ESC cursor",30,screenH-39,15,LIGHTGRAY);
        DrawLine(screenW/2-9,screenH/2,screenW/2+9,screenH/2,WHITE);
        DrawLine(screenW/2,screenH/2-9,screenW/2,screenH/2+9,WHITE);
        DrawFPS(screenW-90,18);
        if(mapOpen) drawMapOverlay(camera,yaw,nodes,screenW,screenH);
        EndDrawing();
    }
    UnloadModel(terrainModel);
    UnloadTexture(groundTexture);
    CloseWindow();
    return 0;
}
