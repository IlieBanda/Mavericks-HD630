#include <stdio.h>
#include <CoreGraphics/CoreGraphics.h>
#include <OpenGL/OpenGL.h>
#include <OpenGL/gl.h>
int main(void) {
    setbuf(stdout, NULL);
    CGDirectDisplayID ids[16];
    uint32_t n=0;
    if (CGGetOnlineDisplayList(16, ids, &n) || !n) return 1;
    for (unsigned i=0; i<n; i++) {
        CGDirectDisplayID d=ids[i];
        GLuint mask=CGDisplayIDToOpenGLDisplayMask(d);
        CGRect b=CGDisplayBounds(d);
        printf("ID %x main %d mask %x Quartz %d at %.0f,%.0f %.0fx%.0f\n",
            d, CGDisplayIsMain(d), mask, CGDisplayUsesOpenGLAcceleration(d),
            b.origin.x,b.origin.y,b.size.width,b.size.height);
        for (int core=0; core<2; ++core) {
            CGLPixelFormatAttribute a[]={kCGLPFADisplayMask,(CGLPixelFormatAttribute)mask,
                kCGLPFAAccelerated,kCGLPFANoRecovery,kCGLPFADoubleBuffer,
                kCGLPFAOpenGLProfile,(CGLPixelFormatAttribute)(core?kCGLOGLPVersion_3_2_Core:kCGLOGLPVersion_Legacy),0};
            CGLPixelFormatObj fmt=NULL;
            CGLContextObj ctx=NULL;
            GLint count=0;
            CGLError e=CGLChoosePixelFormat(a,&fmt,&count);
            printf("  %s formats %d",core?"core":"legacy",count);
            if (!e && count && fmt) e=CGLCreateContext(fmt,NULL,&ctx);
            if (!e && ctx) e=CGLSetCurrentContext(ctx);
            if (!e && ctx) printf(" %s %s",glGetString(GL_RENDERER),glGetString(GL_VERSION));
            else printf(" error %d",e);
            puts("");
            CGLSetCurrentContext(NULL);
            if (ctx) CGLDestroyContext(ctx);
            if (fmt) CGLDestroyPixelFormat(fmt);
        }
    }
    return 0;
}
