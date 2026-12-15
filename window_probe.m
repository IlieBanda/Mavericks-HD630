#import <Cocoa/Cocoa.h>
#import <OpenGL/gl.h>
#include <stdio.h>

int main(void) {
    @autoreleasepool {
        setbuf(stdout, NULL);
        [NSApplication sharedApplication];
        [NSApp setActivationPolicy:NSApplicationActivationPolicyRegular];
        [NSApp finishLaunching];
        CGDirectDisplayID d=CGMainDisplayID();
        NSOpenGLPixelFormatAttribute a[]={NSOpenGLPFAScreenMask,
            CGDisplayIDToOpenGLDisplayMask(d),NSOpenGLPFAAccelerated,
            NSOpenGLPFANoRecovery,NSOpenGLPFADoubleBuffer,0};
        NSOpenGLPixelFormat *fmt=[[NSOpenGLPixelFormat alloc] initWithAttributes:a];
        NSOpenGLContext *ctx=[[NSOpenGLContext alloc] initWithFormat:fmt shareContext:nil];
        if (!ctx) return 1;
        NSWindow *w=[[NSWindow alloc] initWithContentRect:NSMakeRect(0,0,640,360)
            styleMask:NSTitledWindowMask backing:NSBackingStoreBuffered defer:NO];
        [w setTitle:@"Mavericks  /  HD 630     •     OpenGL window test"];
        [w center];
        [w makeKeyAndOrderFront:nil];
        [NSApp activateIgnoringOtherApps:YES];
        [ctx setView:[w contentView]];
        [ctx makeCurrentContext];
        [ctx update];
        printf("Renderer %s GL %s Quartz %d\n",glGetString(GL_RENDERER),
               glGetString(GL_VERSION),CGDisplayUsesOpenGLAcceleration(d));
        glViewport(0,0,640,360);
        const GLfloat data[]={-.66,-.7,0,1,.85, .66,-.7,.28,.44,1, 0,.78,1,.32,.56};
        GLuint vbo;
        glGenBuffers(1,&vbo);
        glBindBuffer(GL_ARRAY_BUFFER,vbo);
        glBufferData(GL_ARRAY_BUFFER,sizeof data,data,GL_STATIC_DRAW);
        glEnableClientState(GL_VERTEX_ARRAY);
        glEnableClientState(GL_COLOR_ARRAY);
        glVertexPointer(2,GL_FLOAT,5*sizeof(GLfloat),NULL);
        glColorPointer(3,GL_FLOAT,5*sizeof(GLfloat),(void*)(2*sizeof(GLfloat)));
        int bad=0;
        for (int i=0;i<240;i++) {
            @autoreleasepool {
                NSEvent *e;
                while ((e=[NSApp nextEventMatchingMask:NSAnyEventMask untilDate:[NSDate distantPast]
                    inMode:NSDefaultRunLoopMode dequeue:YES])) [NSApp sendEvent:e];
                glClearColor(.03,.07,.15,1);
                glClear(GL_COLOR_BUFFER_BIT);
                glDrawArrays(GL_TRIANGLES,0,3);
                glEnable(GL_SCISSOR_TEST);
                glScissor(0,0,(i+1)*640/240,5);
                glClearColor(0,1,.85,1);glClear(GL_COLOR_BUFFER_BIT);
                glDisable(GL_SCISSOR_TEST);
                {
                    unsigned char p[4]={0};
                    glReadPixels(320,180,1,1,GL_RGBA,GL_UNSIGNED_BYTE,p);
                    GLenum err=glGetError();
                    if (i%60==0) printf("frame %d center %u %u %u err %x\n",i,p[0],p[1],p[2],err);
                    bad += err || p[0]<120 || p[1]<115 || p[2]<170;
                }
                [ctx flushBuffer];
                [NSThread sleepForTimeInterval:.05];
            }
        }
        printf("Failed samples %d of 240\n",bad);
        [ctx clearDrawable];
        return bad?2:0;
    }
}
