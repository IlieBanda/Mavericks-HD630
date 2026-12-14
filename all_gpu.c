#include <stdio.h>
#include <CoreGraphics/CoreGraphics.h>
#include <OpenGL/OpenGL.h>
#include <OpenGL/gl3.h>
#define CHECK(x) do { CGLError e=(x); if(e){printf("%s: %s\n",#x,CGLErrorString(e));return 1;} } while(0)
int main(void) {
    CGDirectDisplayID ids[16];
    uint32_t n=0;
    CGGetOnlineDisplayList(16,ids,&n);
    for(unsigned i=0;i<n;i++)
        printf("Display %x mask %x Quartz %d\n",ids[i],CGDisplayIDToOpenGLDisplayMask(ids[i]),CGDisplayUsesOpenGLAcceleration(ids[i]));
    CGLRendererInfoObj ri=NULL;
    GLint nr=0;
    CHECK(CGLQueryRendererInfo(0xffffffff,&ri,&nr));
    for(int i=0;i<nr;i++) {
        GLint acc=0,id=0,mask=0;
        CGLDescribeRenderer(ri,i,kCGLRPRendererID,&id);
        CGLDescribeRenderer(ri,i,kCGLRPAccelerated,&acc);
        CGLDescribeRenderer(ri,i,kCGLRPDisplayMask,&mask);
        printf("Renderer %x mask %x accelerated %d\n",id,mask,acc);
    }
    if(ri) CGLDestroyRendererInfo(ri);
    CGDirectDisplayID d=CGMainDisplayID();
    printf("Main display OpenGL acceleration (Quartz): %s\n",CGDisplayUsesOpenGLAcceleration(d)?"YES":"NO");
    CGLPixelFormatAttribute a[]={
        kCGLPFAAccelerated,kCGLPFANoRecovery,kCGLPFAOpenGLProfile,(CGLPixelFormatAttribute)kCGLOGLPVersion_3_2_Core,0};
    CGLPixelFormatObj fmt=NULL;
    CGLContextObj ctx=NULL;
    GLint count=0;
    CHECK(CGLChoosePixelFormat(a,&fmt,&count));
    if(!fmt || !count){puts("No accelerated OpenGL 3.2 core format");return 1;}
    CHECK(CGLCreateContext(fmt,NULL,&ctx));
    CHECK(CGLSetCurrentContext(ctx));
    printf("Renderer: %s\nVersion: %s\n",glGetString(GL_RENDERER),glGetString(GL_VERSION));
    GLuint f,r;
    glGenFramebuffers(1,&f);
    glBindFramebuffer(GL_FRAMEBUFFER,f);
    glGenRenderbuffers(1,&r);
    glBindRenderbuffer(GL_RENDERBUFFER,r);
    glRenderbufferStorage(GL_RENDERBUFFER,GL_RGBA8,64,64);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_RENDERBUFFER,r);
    if(glCheckFramebufferStatus(GL_FRAMEBUFFER)!=GL_FRAMEBUFFER_COMPLETE){puts("Incomplete framebuffer");return 2;}
    glClearColor(1,0,1,1);
    glClear(GL_COLOR_BUFFER_BIT);
    unsigned char p[4]={0};
    glReadPixels(32,32,1,1,GL_RGBA,GL_UNSIGNED_BYTE,p);
    int ok=glGetError()==GL_NO_ERROR && p[0]==255 && !p[1] && p[2]==255 && p[3]==255;
    printf("Accelerated framebuffer clear/readback: %s\n",ok?"PASS":"FAIL");
    return ok?0:2;
}
