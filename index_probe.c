#include <OpenGL/OpenGL.h>
#include <OpenGL/gl.h>
#include <OpenGL/glext.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv) {
    setbuf(stdout, NULL);
    int flags=argc>1 ? atoi(argv[1]) : 0;
    CGLPixelFormatAttribute attr[]={kCGLPFAAccelerated,kCGLPFANoRecovery,0};
    CGLPixelFormatObj fmt=NULL;
    CGLContextObj ctx=NULL;
    GLint n=0;
    if(CGLChoosePixelFormat(attr,&fmt,&n)||!fmt||!n||CGLCreateContext(fmt,NULL,&ctx)||CGLSetCurrentContext(ctx)) return 1;
    printf("%s flags=%d ", glGetString(GL_RENDERER), flags);
    GLuint f,r,b[2];
    glGenFramebuffersEXT(1,&f);
    glBindFramebufferEXT(GL_FRAMEBUFFER_EXT,f);
    glGenRenderbuffersEXT(1,&r);
    glBindRenderbufferEXT(GL_RENDERBUFFER_EXT,r);
    glRenderbufferStorageEXT(GL_RENDERBUFFER_EXT,GL_RGBA8,64,64);
    glFramebufferRenderbufferEXT(GL_FRAMEBUFFER_EXT,GL_COLOR_ATTACHMENT0_EXT,GL_RENDERBUFFER_EXT,r);
    if(glCheckFramebufferStatusEXT(GL_FRAMEBUFFER_EXT)!=GL_FRAMEBUFFER_COMPLETE_EXT) return 2;
    glViewport(0,0,64,64);
    GLfloat v[]={-.5,-.5,.5,-.5,-.5,.5,.5,.5};
    GLushort ix[]={0,1,2,3};
    glGenBuffers(2,b);
    if(flags&1) {
        glBindBuffer(GL_ARRAY_BUFFER,b[0]);
        glBufferData(GL_ARRAY_BUFFER,sizeof v,v,GL_STATIC_DRAW);
    }
    glEnableClientState(GL_VERTEX_ARRAY);
    glVertexPointer(2,GL_FLOAT,0,(flags&1)?NULL:v);
    if(flags&2) {
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,b[1]);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER,sizeof ix,ix,GL_STATIC_DRAW);
    }
    for(int i=0;i<120;i++) {
        glClearColor(0,0,1,1);
        glClear(GL_COLOR_BUFFER_BIT);
        glColor3f(i&1,1-(i&1),0);
        glDrawRangeElements(GL_TRIANGLE_STRIP,0,3,4,GL_UNSIGNED_SHORT,(flags&2)?NULL:ix);
        GLubyte p[4]={0};
        glReadPixels(32,32,1,1,GL_RGBA,GL_UNSIGNED_BYTE,p);
        GLenum err=glGetError();
        if(err||p[0]!=255*(i&1)||p[1]!=255*(1-(i&1))||p[2]||p[3]!=255) {
            printf("FAIL frame %d err %x pixel %u %u %u %u\n",i,err,p[0],p[1],p[2],p[3]);
            return 3;
        }
    }
    puts("PASS");
    return 0;
}
