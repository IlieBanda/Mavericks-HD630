#import <Cocoa/Cocoa.h>
#import <OpenGL/gl.h>
#include <stdio.h>
#include <mach/mach_time.h>
static double now(void){mach_timebase_info_data_t t; mach_timebase_info(&t); return (double)mach_absolute_time()*t.numer/t.denom*1e-9;}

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
        NSWindow *w=[[NSWindow alloc] initWithContentRect:NSMakeRect(0,0,1280,720)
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
        glViewport(0,0,1280,720);
        const GLfloat data[]={-.66,-.7,0,1,.85, .66,-.7,.28,.44,1, 0,.78,1,.32,.56};
        GLuint vbo;
        glGenBuffers(1,&vbo);
        glBindBuffer(GL_ARRAY_BUFFER,vbo);
        glBufferData(GL_ARRAY_BUFFER,sizeof data,data,GL_STATIC_DRAW);
        glEnableClientState(GL_VERTEX_ARRAY);
        glEnableClientState(GL_COLOR_ARRAY);
        glVertexPointer(2,GL_FLOAT,5*sizeof(GLfloat),NULL);
        glColorPointer(3,GL_FLOAT,5*sizeof(GLfloat),(void*)(2*sizeof(GLfloat)));
        GLint sync=1;
        [ctx setValues:&sync forParameter:NSOpenGLCPSwapInterval];
        double start=now(), last=start;
        int n=0,slow=0;
        while (now()-start<10.0) {
            @autoreleasepool {
                NSEvent *e;
                while ((e=[NSApp nextEventMatchingMask:NSAnyEventMask untilDate:[NSDate distantPast]
                    inMode:NSDefaultRunLoopMode dequeue:YES])) [NSApp sendEvent:e];
                glClearColor(.03,.07,.15,1);
                glClear(GL_COLOR_BUFFER_BIT);
                glLoadIdentity();
                glRotatef(n*1.5f,0,0,1);
                glDrawArrays(GL_TRIANGLES,0,3);
                glEnable(GL_SCISSOR_TEST);
                glScissor(0,0,1280,64);
                glClearColor(218.f/255.f,(n&255)/255.f,83.f/255.f,1);
                glClear(GL_COLOR_BUFFER_BIT);
                glDisable(GL_SCISSOR_TEST);
                [ctx flushBuffer];
                double end=now();
                slow+=end-last>0.0167;
                last=end;
                n++;
            }
        }
        printf("frames %d seconds %.3f swaps/s %.2f over16.7ms %d error %x\n",n,last-start,n/(last-start),slow,glGetError());
        [ctx clearDrawable];
        return 0;
    }
}
