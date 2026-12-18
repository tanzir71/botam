/* SPDX-License-Identifier: Apache-2.0
 * Proof only: draws two designed screens with flat fills, shaped text and A8 icons. */
#define STB_TRUETYPE_IMPLEMENTATION
#define STBTT_STATIC
#include "stb/stb_truetype.h"
#include "hb/src/hb.h"
#include "hb/src/hb-ot.h"
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define W 240
#define H 320
static uint16_t fb[W*H];
typedef struct { stbtt_fontinfo f; hb_font_t *h; } face; static face F[3];
#define C(r,g,b) (uint16_t)((((r)>>3)<<11)|(((g)>>2)<<5)|((b)>>3))
static const uint16_t WHITE=0xffff, PETROL=C(0x07,0x32,0x3b), SLATE=C(0x52,0x69,0x6f), MARI=C(0xff,0xb0,0), HAIR=C(0xd3,0xdd,0xde), SOFT=C(0x9d,0xb3,0xb8);
static void rect(int x,int y,int w,int h,uint16_t c){ for(int j=y<0?0:y;j<y+h&&j<H;j++) for(int i=x<0?0:x;i<x+w&&i<W;i++) fb[j*W+i]=c; }
static inline void px(int x,int y,uint16_t c,int a){ if(x<0||y<0||x>=W||y>=H||!a) return; uint16_t d=fb[y*W+x]; int r=(d>>11)&31,g=(d>>5)&63,b=d&31,R=(c>>11)&31,G=(c>>5)&63,B=c&31; fb[y*W+x]=((r+((R-r)*a)/255)<<11)|((g+((G-g)*a)/255)<<5)|(b+((B-b)*a)/255); }
static void load(int i,const char*p){ FILE*f=fopen(p,"rb"); fseek(f,0,SEEK_END); long n=ftell(f); rewind(f); unsigned char*d=malloc(n); if(fread(d,1,n,f)!=(size_t)n) exit(1); fclose(f); stbtt_InitFont(&F[i].f,d,0); hb_blob_t*b=hb_blob_create((char*)d,n,HB_MEMORY_MODE_READONLY,0,0); hb_face_t*fc=hb_face_create(b,0); F[i].h=hb_font_create(fc); hb_ot_font_set_funcs(F[i].h);} 
static float run(int x,int base,const char*s,int fi,int size,uint16_t c,int draw){ face*f=&F[fi]; int upem=hb_face_get_upem(hb_font_get_face(f->h)); float sc=(float)size/upem; hb_buffer_t*b=hb_buffer_create(); hb_buffer_add_utf8(b,s,-1,0,-1); hb_buffer_guess_segment_properties(b); hb_shape(f->h,b,0,0); unsigned n; hb_glyph_info_t*g=hb_buffer_get_glyph_infos(b,&n); hb_glyph_position_t*p=hb_buffer_get_glyph_positions(b,0); float X=x; for(unsigned i=0;i<n;i++){ if(draw){ int w,h,ox,oy; float fx=X+p[i].x_offset*sc; int ix=(int)fx; unsigned char*m=stbtt_GetGlyphBitmapSubpixel(&f->f,sc,sc,fx-ix,0,g[i].codepoint,&w,&h,&ox,&oy); for(int j=0;j<h;j++)for(int k=0;k<w;k++)px(ix+ox+k,base+oy-(int)(p[i].y_offset*sc)+j,c,m[j*w+k]); stbtt_FreeBitmap(m,0);} X+=p[i].x_advance*sc;} hb_buffer_destroy(b); return X-x; }
static void text(int x,int y,int lh,const char*s,int fi,int sz,uint16_t c,int al,int w){ float tw=al?run(0,0,s,fi,sz,c,0):0; if(al==1)x+=(w-tw)/2; if(al==2)x+=w-tw; run(x,y+(lh+sz*0.66f)/2+0.5f,s,fi,sz,c,1); }
static void soft(const char*l,const char*m,const char*r){ rect(0,292,W,28,WHITE); rect(0,292,W,1,HAIR); text(10,296,20,l,1,15,PETROL,0,0); text(0,296,20,m,2,15,PETROL,1,W); text(0,296,20,r,1,15,PETROL,2,230); }
static void menu(void){ static const char*L[9]={"কল","মেসেজ","নম্বর","ওয়েব","টাকা","গান","ঘড়ি","টুলস","সেটিংস"}; rect(0,0,W,H,WHITE); text(0,2,16,"10:42",1,13,PETROL,2,210); for(int i=0;i<9;i++){int x=(i%3)*80,y=20+(i/3)*90,f=i==4; char d[2]={(char)('1'+i),0}; if(f)rect(x,y,80,90,PETROL); rect(x+27,y+25,26,24,f?WHITE:PETROL); text(x,y+59,19,L[i],0,15,f?WHITE:PETROL,1,80); text(x+7,y+3,19,d,0,15,f?MARI:SLATE,0,0);} soft("অপশন","খুলুন","পেছনে"); }
static void list(void){ static const char*T[6][3]={{"1","টাকা পাঠান",""},{"2","দুর্যোগ সতর্কতা","9:58"},{"3","ঘূর্ণিঝড় আশ্রয়","9:31"},{"4","Rahim Uddin","8:50"},{"5","ব্যালেন্স দেখুন","Thu"},{"6","৳১,২৫০ পেয়েছেন","Thu"}}; rect(0,0,W,H,WHITE); text(10,23,24,"মেসেজ",2,18,PETROL,0,0); for(int i=0;i<6;i++){int y=50+i*38,f=i==0; if(f)rect(0,y,W,38,PETROL); text(10,y+9,19,T[i][0],0,15,f?MARI:SLATE,0,0); text(28,y+7,24,T[i][1],1,18,f?WHITE:PETROL,0,0); text(0,y+10,18,T[i][2],0,14,f?SOFT:SLATE,2,230);} soft("অপশন","খুলুন","পেছনে"); }
static void save(const char*p){FILE*f=fopen(p,"wb"); fprintf(f,"P6 %d %d 255\n",W,H); for(int i=0;i<W*H;i++){uint16_t d=fb[i]; unsigned char q[3]={(unsigned char)(((d>>11)&31)*255/31),(unsigned char)(((d>>5)&63)*255/63),(unsigned char)((d&31)*255/31)}; fwrite(q,1,3,f);} fclose(f);} 
int main(void){ load(0,"Regular.ttf"); load(1,"Medium.ttf"); load(2,"SemiBold.ttf"); menu(); save("menu.ppm"); list(); save("list.ppm"); struct timespec a,b; clock_gettime(CLOCK_MONOTONIC,&a); for(int i=0;i<200;i++){menu();list();} clock_gettime(CLOCK_MONOTONIC,&b); printf("ms per full screen, no glyph cache: %.2f\n",((b.tv_sec-a.tv_sec)*1e3+(b.tv_nsec-a.tv_nsec)/1e6)/400); return 0; }
