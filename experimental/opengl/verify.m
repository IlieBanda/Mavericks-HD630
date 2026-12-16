#import <Cocoa/Cocoa.h>
#import <OpenGL/gl.h>
int main(void) {
    @autoreleasepool {
        [NSApplication sharedApplication];
        [NSApp setActivationPolicy:NSApplicationActivationPolicyRegular];
        [NSApp activateIgnoringOtherApps:YES];
        NSOpenGLPixelFormatAttribute attrs[] = {NSOpenGLPFAScreenMask,
            CGDisplayIDToOpenGLDisplayMask(CGMainDisplayID()), NSOpenGLPFAAccelerated,
            NSOpenGLPFANoRecovery, 0};
        NSOpenGLPixelFormat *fmt = [[NSOpenGLPixelFormat alloc] initWithAttributes:attrs];
        NSOpenGLContext *ctx = fmt ? [[NSOpenGLContext alloc] initWithFormat:fmt shareContext:nil] : nil;
        [ctx makeCurrentContext];
        const GLubyte *r = ctx ? glGetString(GL_RENDERER) : NULL;
        NSAlert *a = [[NSAlert alloc] init];
        a.messageText = @"OpenGL";
        a.informativeText = r ? [NSString stringWithUTF8String:(const char *)r] : @"No accelerated context";
        [a runModal];
        return r ? 0 : 1;
    }
}
