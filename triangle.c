#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <OpenGL/OpenGL.h>
#include <OpenGL/gl3.h>

static GLuint shader(GLenum type, const char *src) {
    GLuint s = glCreateShader(type);
    glShaderSource(s, 1, &src, NULL);
    glCompileShader(s);
    GLint ok = 0;
    glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[1024] = {0};
        glGetShaderInfoLog(s, sizeof log, NULL, log);
        printf("Compile failed %s\n", log);
        exit(2);
    }
    return s;
}

int main(void) {
    setbuf(stdout, NULL);
    CGLPixelFormatAttribute attr[] = {kCGLPFAAccelerated, kCGLPFANoRecovery,
        kCGLPFAOpenGLProfile, (CGLPixelFormatAttribute)kCGLOGLPVersion_3_2_Core, 0};
    CGLPixelFormatObj fmt = NULL;
    CGLContextObj ctx = NULL;
    GLint n = 0;
    if (CGLChoosePixelFormat(attr, &fmt, &n) || !fmt || !n ||
        CGLCreateContext(fmt, NULL, &ctx) || CGLSetCurrentContext(ctx)) return 1;
    printf("%s %s\n", glGetString(GL_RENDERER), glGetString(GL_VERSION));
    GLuint f, r, vao;
    glGenFramebuffers(1, &f);
    glBindFramebuffer(GL_FRAMEBUFFER, f);
    glGenRenderbuffers(1, &r);
    glBindRenderbuffer(GL_RENDERBUFFER, r);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_RGBA8, 64, 64);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_RENDERBUFFER, r);
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) return 2;
    GLuint p = glCreateProgram();
    puts("Compiling GLSL 150");
    glAttachShader(p, shader(GL_VERTEX_SHADER,
        "#version 150\nin vec2 pos;void main(){gl_Position=vec4(pos,0,1);}"));
    glBindAttribLocation(p, 0, "pos");
    glAttachShader(p, shader(GL_FRAGMENT_SHADER,
        "#version 150\nuniform vec4 ink;out vec4 color;void main(){color=ink;}"));
    glLinkProgram(p);
    GLint linked = 0;
    glGetProgramiv(p, GL_LINK_STATUS, &linked);
    if (!linked) {
        char log[1024] = {0};
        glGetProgramInfoLog(p, sizeof log, NULL, log);
        printf("Link failed %s\n", log);
        return 3;
    }
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);
    const GLfloat vertices[] = {-.75f,-.75f, .75f,-.75f, 0,.75f};
    GLuint vbo;
    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof vertices, vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, NULL);
    glEnableVertexAttribArray(0);
    glViewport(0, 0, 64, 64);
    glUseProgram(p);
    GLint ink = glGetUniformLocation(p, "ink");
    if (ink < 0) return 4;
    puts("Drawing");
    for (int i = 0; i < 32; ++i) {
        int red = i & 1;
        glClearColor(0, 0, 1, 1);
        glClear(GL_COLOR_BUFFER_BIT);
        glUniform4f(ink, red, 1-red, 0, 1);
        glDrawArrays(GL_TRIANGLES, 0, 3);
        unsigned char pixels[64][64][4] = {0};
        glReadPixels(0, 0, 64, 64, GL_RGBA, GL_UNSIGNED_BYTE, pixels);
        GLenum err = glGetError();
        int bad = 0;
        for (int y = 0; y < 64; ++y) for (int x = 0; x < 64; ++x) {
            int inside = y >= 8 && 2*abs(2*x-63) < 111-2*y;
            unsigned char expected[] = {255*red*inside, 255*(1-red)*inside, 255*!inside, 255};
            bad += memcmp(expected, pixels[y][x], 4) != 0;
        }
        if (err || bad) {
            printf("Frame %d mismatch %d GL error %x\n", i, bad, err);
            return 5;
        }
    }
    puts("PASS 32 frames, 131072 RGBA pixels");
    return 0;
}
