// Local 8-second cinemagraphs. Scene coordinates are in a 450 x 800 design space.
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <random>
#include <vector>
using namespace std;
constexpr int W=900,H=1600,N=W*H;
constexpr float tau=6.283185307f;
struct V{
 float x=0,y=0,z=0;
 V operator+(V b)const{return {x+b.x,y+b.y,z+b.z};}
 V operator-(V b)const{return {x-b.x,y-b.y,z-b.z};}
 V operator*(float a)const{return {x*a,y*a,z*a};}
 float dot(V b)const{return x*b.x+y*b.y;}
 float len()const{return sqrtf(dot(*this));}
};
float sat(float x){return clamp(x,0.f,1.f);}
float sm(float x){x=sat(x);return x*x*(3-2*x);}
float ramp(float a,float b,float x){return sm((x-a)/(b-a));}
float bell(float x){return expf(-x*x);}
V mix(V a,V b,float f){return a+(b-a)*f;}
V gold{1,.69,.29},ice{.28,.88,1},violet{.8,.43,1},white{1,1,1};
V src[N],out[N],bg[N]; float alpha[N],water[N];
unsigned char buf[N*3];
V pos(int i){return {(i%W)*.5f,(i/W)*.5f};}
template<class T>T sample(T* im,V p){
 float x=clamp(2*p.x,0.f,W-1.001f),y=clamp(2*p.y,0.f,H-1.001f);
 int k=int(y)*W+int(x);x-=int(x);y-=int(y);
 return (im[k]*(1-x)+im[k+1]*x)*(1-y)+(im[k+W]*(1-x)+im[k+W+1]*x)*y;
}
float ellipse(V p,float x,float y,float a,float b){
 float u=(p.x-x)/a,v=(p.y-y)/b;return sqrtf(u*u+v*v);
}
// Trace a matte and reconstruct the narrow strip uncovered by swimming.
void cut(vector<V> path,float softness){
 for(int i=0;i<N;i++){
  V p=pos(i),a=path.back();bool inside=false;float best=1e7;V edge;
  for(V b:path){
   V d=b-a,q=p-a;
   if((a.y>p.y)!=(b.y>p.y)&&p.x<a.x+d.x*q.y/d.y)inside=!inside;
   V e=a+d*sat(q.dot(d)/d.dot(d));float l=(p-e).dot(p-e);
   if(l<best)best=l,edge=e;
   a=b;
  }
  float dist=sqrtf(best);
  alpha[i]=ramp(-softness,softness,inside?dist:-dist);
  bg[i]=src[i];
  if(inside && dist<36)bg[i]=sample(src,edge+(edge-p)*(4/(dist+.01f)));
 }
 for(int pass=0;pass<28;pass++)for(int i=W+1;i<N-W-1;i++)
  if(alpha[i]>.1f)bg[i]=(bg[i-1]+bg[i+1]+bg[i-W]+bg[i+W])*.25f;
}
void glow(V p,float radius,V color){
 int n=ceilf(radius*4),cx=roundf(p.x*2),cy=roundf(p.y*2);
 for(int j=max(0,cy-n);j<=min(H-1,cy+n);j++)
 for(int k=max(0,cx-n);k<=min(W-1,cx+n);k++){
  int i=j*W+k;V d=pos(i)-p;out[i]=out[i]+color*expf(-d.dot(d)/(radius*radius));
 }
}
void sofa(float t){
 for(int i=0;i<N;i++){
  V p=pos(i),c=src[i];float x=p.x-218,y=p.y-424;
  float u=.857*x-.515*y,v=.515*x+.857*y;
  float r=hypotf(u/126,v/57);
  if(r>.85 && r<2.55){
   float a=atan2f(v/57,u/126),phase=2*t-7*r;
   float q=r-.083*sinf(5*a+t)-.047*cosf(9*a-2*t)-.04*sinf(3*a+phase);
   float bound=ramp(.93,1.13,q)*ramp(2.36,1.25,q);
   float peak=.5+.5*cosf(phase+.65*sinf(3*a+t));
   c=c+(c+violet*45)*(bound*(.51*peak-.09));
   for(int j=0;j<4;j++){
    float f=t/tau+j*.25f; f-=floorf(f);
    float d=(q-1.02f-1.23f*f)*60;
    V hue=j%2?gold:violet;
    float k=bound*sinf(f*3.14159f)*(.56+.44*cosf(6*a-3*t+j));
    c=c+hue*(k*(120*bell(d/.54)+34*bell(d/4)+9*bell(d/12)));
   }
  }
  out[i]=c;
 }
 for(int j=0;j<11;j++){
  float a=t+j*tau/11,r=1.2+.09*sinf(5*a+t)+.05*cosf(9*a-2*t)+.22*(j%3);
  float u=126*r*cosf(a),v=57*r*sinf(a);
  V p={218+.857f*u+.515f*v,424-.515f*u+.857f*v};
  float k=.5+.5*cosf(t*3+j*4);
  glow(p,7,gold*(37*k));glow(p,1.35,white*(180*k));
 }
 mt19937 g(411);uniform_real_distribution<float> rnd;
 for(int j=0;j<470;j++){
  float h=rnd(g),z=rnd(g),f=t/tau+h;f-=floorf(f);
  float y=44+418*f,x=201+65*f+(rnd(g)-.5f)*(90+140*f)+11*sinf(t+j)+4*cosf(2*t+j);
  float k=sinf(f*3.14159f)*(.5+.5*sinf(t*2+j))*z;
  glow({x,y},.34+z*z*.94,V{1,.91,.72}*(135*k));
 }
}
void monk(float);
void kitten(float);
void prepare(int);
int main(int argc,char**argv){
 int ep=atoi(argv[1]);
 if(fread(buf,1,sizeof buf,stdin)!=sizeof buf)return 1;
 for(int i=0;i<N;i++)src[i]={float(buf[i*3]),float(buf[i*3+1]),float(buf[i*3+2])};
 prepare(ep);
 for(int n=0;n<192;n++){
  float t=tau*n/192;
  (ep==4?sofa:ep==5?monk:kitten)(t);
  for(int i=0;i<N;i++){
   auto byte=[](float value){return (unsigned char)clamp(value+.5f,0.f,255.f);};
   buf[3*i]=byte(out[i].x);buf[3*i+1]=byte(out[i].y);buf[3*i+2]=byte(out[i].z);
  }
  if(fwrite(buf,1,sizeof buf,stdout)!=sizeof buf)return 2;
 }
}
void prepare(int ep){
 if(ep==5)cut({{222,172},{237,166},{261,169},{280,178},{310,187},{323,183},{324,163},{340,172},{364,168},{356,181},{342,184},{328,202},{310,215},{295,217},{311,232},{295,231},{280,218},{264,216},{261,237},{251,229},{251,209},{233,191}},2);
 if(ep==6)cut({{116,79},{121,73},{149,71},{191,72},{234,81},{266,88},{310,110},{330,90},{346,83},{357,83},{352,110},{356,148},{380,182},{391,201},{428,220},{447,239},{397,229},{404,258},{408,292},{421,329},{403,319},{391,362},{382,399},{376,389},{355,426},{356,477},{339,502},{338,446},{329,425},{306,414},{293,396},{280,395},{267,380},{293,377},{348,393},{361,357},{354,330},{345,326},{337,335},{341,296},{277,249},{273,265},{245,278},{217,317},{209,311},{207,280},{226,222},{181,195},{166,181},{160,162},{134,127},{119,104}},2);
}
V swim(int i,V q){return mix(bg[i],sample(src,q),sample(alpha,q));}
void monk(float t){
 for(int i=0;i<N;i++){
  V p=pos(i),c=src[i];float x=p.x,y=p.y;
  if(y<396&&y>135){
   if(y<253 && x>205 && x<380){
    float tail=ramp(270,350,x);
    V q=p-V{5*sinf(t),4*cosf(t)+tail*7*sinf(2*t-x*.033f)};
    c=swim(i,q);
   }
   if(x>92&&x<173&&y>257&&y<359){
    V d=p-V{133,308}; d.y*=.779f;
    float r=d.len(),u=.66f*sinf(t);
    V q={133+d.x*cosf(u)-d.y*sinf(u),308+(d.x*sinf(u)+d.y*cosf(u))/.779f};
    c=mix(c,sample(src,q),ramp(34,27,r));
   }
   if(x>255&&x<315&&y>342){
    V d=p-V{284,372};
    V q={284+d.x*cosf(t)+d.y*sinf(t),372-d.x*sinf(t)+d.y*cosf(t)};
    c=mix(c,sample(src,q),ramp(24,19,d.len()));
   }
   if(y<203&&x<210){
    float f=ramp(204,150,y),u=x-169-8*sinf(6*f-2*t)*f;
    float w=bell(u/(6+f*10))*(1-f)*(.6+.4*cosf(15*f-3*t+u*.2f));
    c=c+gold*(85*w*ramp(202,195,y));
   }
   if(x>307 && y>264)c=c+gold*(ramp(1.22,.4,ellipse(p,343,321,37,53))*(.5+.5*sinf(2*t+y*.12f))*sat((c.x-80)/85)*61);
   if(y>247&&y<333&&x>173&&x<315){
    V d=p-V{237,291};float r=d.len();
    float b=.23f*sinf(t);
    if(r<42&&y<284)c=mix(c,sample(src,{237+d.x*cosf(b)-d.y*sinf(b),291+d.x*sinf(b)+d.y*cosf(b)}),ramp(42,34,r)*ramp(282,271,y)*ramp(18,30,r));
   }
  }
  if(y>685&&x<366&&x>83){
   float k=ramp(1,.79,ellipse(p,230,745,138,55))*sat((108-c.x)/25);
   float dy=1.6*sinf(y*.55+x*.036-3*t)+.75*cosf(y*1.7+4*t+x*.12);
   c=mix(c,sample(src,{x+dy,y+dy})+gold*(17+12*sinf(2*t+dy*2))*bell((x-308)/21),k);
  }
  out[i]=c;
 }
 for(int j=0;j<3;j++)for(int k=0;k<880;k++){
  float a=tau*k/880,u=78*cosf(a),v=(17+4*sinf(t+j))*sinf(a),b=-.23+.18*sinf(t+j*2.094);
  V p={236+u*cosf(b)-v*sinf(b),287+u*sinf(b)+v*cosf(b)};
  float f=ramp(1,1.15,ellipse(p,234,321,24,38));
  float s=powf(.5+.5*cosf(a-t-j*2.094f),28);
  V color=j==1?ice:gold;
  glow(p,.42,color*(f*(5+19*s)));if(s>.1)glow(p,2.4,color*(f*s*1.1));
 }
 for(int j=0;j<3;j++){
  float a=t+j*2.094f;
  glow({233+104*cosf(a),292+86*sinf(a)},5,ice*32);
  glow({233+104*cosf(a),292+86*sinf(a)},1,white*154);
 }
 glow({169,207},14,gold*(30+17*sinf(t*3)));
 glow({133,309},13,gold*(34+32*cosf(t*2)));
 glow({284,372},10,ice*(40+34*sinf(t*3)));
}

// Refract a grid of rays through a periodic mixture of travelling surface waves.
void caustics(float t){
 fill(water,water+N,0);
 for(float y=-25;y<537;y+=1.5f)for(float x=34;x<475;x+=1.5f){
  float a=8*sinf(.092*x+.043*y+2*t),b=6*sinf(.13*y-.074*x-t),d=4*cosf(.158*x+.115*y-3*t);
  float u=x+a-.6*b+d,v=y+.46*a+b+.7*d+6*cosf(.14*y-.028*x+2*t);
  if(u<2||u>=448||v<2||v>=515)continue;
  int l=int(u*2),h=int(v*2);
  for(int j=h-3;j<=h+3;j++)for(int k=l-3;k<=l+3;k++){
   float dx=k-u*2,dy=j-v*2;
   float f=sat(1-(dx*dx+dy*dy)*.075);
   water[j*W+k]+=f*f;
  }
 }
}
void kitten(float t){
 caustics(t);
 for(int i=0;i<N;i++){
  V p=pos(i),c=src[i];float x=p.x,y=p.y;
  if(y<525&&x>55){
   float tail=ramp(230,453,y),head=ramp(310,122,y);
   float dx=-8*sinf(t)+tail*10*sinf(2*t-y*.016f);
   float dy=-5*cosf(t)+head*1.7f*cosf(t)+tail*3*cosf(t*2-y*.02f);
   V q=p-V{dx,dy};
   // Blend into the spectral wake at the translucent tail.
   float wake=ramp(264,349,y);
   float reach=ramp(255,309,x)*ramp(435,392,x)*ramp(543,490,y);
   c=mix(swim(i,q),sample(src,p-V{dx,dy}*reach),wake);
   float zone=max(ramp(1.1,.53,ellipse(p,276,105,211,194)),ramp(1.16,.52,ellipse(p,355,273,91,210)));
   float light=zone*(.42+.58*sat(c.z/130));
   float rays=bell(sinf((x+.32f*y)*.051f+t+.65f*sinf(y*.01f+t))*3);
   c=c+ice*(light*(min(65.f,water[i]*6)+rays*20+6*sinf(t*2+y*.038f)));
  }
  if(y>545&&y<649&&x>189&&x<260){
   float chest=ramp(1,.42,ellipse(p,224,607,23,31))*.5f*(1-cosf(t*3));
   float ear=ramp(1,.32,ellipse(p,239,560,10,14))*bell(11*sinf(t-1.32f));
   c=sample(src,{x-(x-224)*.044f*chest-3*ear,y+chest*1.55f-2*ear});
  }
  out[i]=c;
 }
 mt19937 gen(66); uniform_real_distribution<float> rnd;
 for(int j=0;j<88;j++){
  float f=rnd(gen)+t/tau*(1+j%2);f-=floorf(f);
  float y=(1-f)*154+(j%3==0?150:j%3==1?0:107);
  float x=(j%3==0?418:j%3==1?295:191)+39*(rnd(gen)-.5f)+6*sinf(3*t+j+f*5);
  float r=.55+3*powf(rnd(gen),4),k=sinf(f*3.14159f)*(.65+.35*cosf(4*t+j));
  glow({x,y},r*1.65,ice*(k*13));
  for(int a=0;a<22;a++){
   float u=tau*a/22;
   glow({x+r*cosf(u),y+.92f*r*sinf(u)},.43,ice*(k*(14+67*powf(.5+.5*cosf(u+2),8))*min(1.f,r/2)));
  }
  glow({x-.5f*r,y-.65f*r},.55,white*(k*95));
 }
 for(int j=0;j<135;j++){
  float f=rnd(gen)+(1+j%3)*t/tau;f-=floorf(f);
  float x=rnd(gen)*140,y=268+190*f;
  if((x>53&&x<88)||(x>53&&(y<311||fabs(y-359)<9))||(x<54&&fabs(y-347)<9))continue;
  float k=sinf(f*3.14159f)*rnd(gen);
  for(int a=0;a<19;a++)glow({x+a*.055f,y-a*.54f},.44,ice*(k*(20-a)));
  glow({x,y},.7,white*(k*46));
 }
}
