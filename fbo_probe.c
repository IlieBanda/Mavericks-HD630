#include <stdio.h>
#include <OpenGL/OpenGL.h>
#include <OpenGL/gl3.h>
#define STEP(x) do{x; GLenum err=glGetError(); if(err)printf("%s error %x\n",#x,err);}while(0)
int main(int argc,char **argv){
 setbuf(stdout,NULL);
 CGLPixelFormatAttribute a[]={kCGLPFAAccelerated,kCGLPFANoRecovery,kCGLPFAOpenGLProfile,(CGLPixelFormatAttribute)(argc>1?kCGLOGLPVersion_Legacy:kCGLOGLPVersion_3_2_Core),0};
 CGLPixelFormatObj fmt=NULL; CGLContextObj ctx=NULL; GLint n=0;
 if(CGLChoosePixelFormat(a,&fmt,&n)||!fmt||!n||CGLCreateContext(fmt,NULL,&ctx)||CGLSetCurrentContext(ctx)){puts("no context");return 1;}
 printf("%s %s\n",glGetString(GL_RENDERER),glGetString(GL_VERSION));
 GLint max=0;STEP(glGetIntegerv(GL_MAX_TEXTURE_SIZE,&max)); printf("max texture %d\n",max);
 GLuint f=0,r=0,t=0;
 STEP(glGenFramebuffers(1,&f)); STEP(glBindFramebuffer(GL_FRAMEBUFFER,f));
 STEP(glGenRenderbuffers(1,&r)); STEP(glBindRenderbuffer(GL_RENDERBUFFER,r));
 STEP(glRenderbufferStorage(GL_RENDERBUFFER,GL_RGBA8,16,16));
 STEP(glFramebufferRenderbuffer(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_RENDERBUFFER,r));
 GLenum status=glCheckFramebufferStatus(GL_FRAMEBUFFER);
 printf("fbo %u rb %u status %x err %x\n",f,r,status,glGetError());
 if(status!=GL_FRAMEBUFFER_COMPLETE){
 STEP(glGenTextures(1,&t)); STEP(glBindTexture(GL_TEXTURE_2D,t));
 STEP(glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST));
 STEP(glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA8,16,16,0,GL_RGBA,GL_UNSIGNED_BYTE,NULL));
 STEP(glFramebufferTexture2D(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_TEXTURE_2D,t,0));
 status=glCheckFramebufferStatus(GL_FRAMEBUFFER);
 printf("tex %u status %x err %x\n",t,status,glGetError());
 if(status!=GL_FRAMEBUFFER_COMPLETE)return 2;
 }
 STEP(glViewport(0,0,16,16));STEP(glDrawBuffer(GL_COLOR_ATTACHMENT0));STEP(glReadBuffer(GL_COLOR_ATTACHMENT0));
 for(int i=0;i<2;i++){
 unsigned char p[4]={1,2,3,4};
 glClearColor(1-i,i,1-i,1);glClear(GL_COLOR_BUFFER_BIT);glFinish();
 glReadPixels(8,8,1,1,GL_RGBA,GL_UNSIGNED_BYTE,p);
 GLenum e=glGetError();
 printf("RGBA %u %u %u %u err %x\n",p[0],p[1],p[2],p[3],e);
 if(e||p[0]!=255*(1-i)||p[1]!=255*i||p[2]!=255*(1-i)||p[3]!=255)return 3;
 }
 puts("PASS");return 0;
}
