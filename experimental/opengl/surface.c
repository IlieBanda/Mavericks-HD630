#include <IOSurface/IOSurface.h>
#include <OpenGL/OpenGL.h>
#include <OpenGL/CGLIOSurface.h>
#include <OpenGL/gl.h>
#include <stdio.h>
int main(void) {
    setbuf(stdout, NULL);
    CGLPixelFormatAttribute a[]={kCGLPFAAccelerated,kCGLPFANoRecovery,0};
    CGLPixelFormatObj fmt=NULL;
    CGLContextObj ctx=NULL;
    GLint n=0;
    if(CGLChoosePixelFormat(a,&fmt,&n)||!fmt||!n||CGLCreateContext(fmt,NULL,&ctx)||CGLSetCurrentContext(ctx))return 1;
    printf("%s\n",glGetString(GL_RENDERER));
    int dimension=64, bytes=4;
    CFNumberRef size=CFNumberCreate(NULL,kCFNumberIntType,&dimension);
    CFNumberRef bpp=CFNumberCreate(NULL,kCFNumberIntType,&bytes);
    const void *keys[]={kIOSurfaceWidth,kIOSurfaceHeight,kIOSurfaceBytesPerElement};
    const void *values[]={size,size,bpp};
    CFDictionaryRef props=CFDictionaryCreate(NULL,keys,values,3,&kCFTypeDictionaryKeyCallBacks,&kCFTypeDictionaryValueCallBacks);
    GLuint t;
    glGenTextures(1,&t);
    glBindTexture(GL_TEXTURE_RECTANGLE_ARB,t);
    for(int i=0;i<50;i++){
        IOSurfaceRef s=IOSurfaceCreate(props);
        if(!s)return 2;
        CGLError e=CGLTexImageIOSurface2D(ctx,GL_TEXTURE_RECTANGLE_ARB,GL_RGBA,dimension,dimension,GL_BGRA,GL_UNSIGNED_INT_8_8_8_8_REV,s,0);
        glFinish();
        CFRelease(s);
        if(e||glGetError()){printf("bind failed %d at %d\n",e,i);return 3;}
    }
    puts("50 binds OK");
    return 0;
}
