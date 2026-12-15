#include <CoreGraphics/CoreGraphics.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <IOKit/pwr_mgt/IOPMLib.h>

static CGDirectDisplayID gpu,aux;
static int query(void){
    CGDirectDisplayID ds[8]; uint32_t n=0;
    gpu=aux=0;
    if(CGGetOnlineDisplayList(8,ds,&n)||n!=2)return 1;
    for(int i=0;i<2;i++){
        CGDirectDisplayID d=ds[i];
        CGDisplayModeRef m=CGDisplayCopyDisplayMode(d);
        if(!m)return 1;
        printf("mask %x main %d mirror %d Quartz %d %zux%zu %.2f Hz\n",
            CGDisplayIDToOpenGLDisplayMask(d),CGDisplayIsMain(d),CGDisplayIsInMirrorSet(d),
            CGDisplayUsesOpenGLAcceleration(d),CGDisplayModeGetWidth(m),CGDisplayModeGetHeight(m),CGDisplayModeGetRefreshRate(m));
        CGDisplayModeRelease(m);
        if(CGDisplayIDToOpenGLDisplayMask(d)==4&&CGDisplayUsesOpenGLAcceleration(d))gpu=d;
        if(CGDisplayIDToOpenGLDisplayMask(d)==1&&!CGDisplayUsesOpenGLAcceleration(d))aux=d;
    }
    return !gpu||!aux;
}
int main(int argc,char **argv){
    setbuf(stdout,NULL);
    int login=argc==2&&!strcmp(argv[1],"login");
    if(argc>1&&!login&&strcmp(argv[1],"small")&&strcmp(argv[1],"split"))return 64;
    if(login){
        sleep(8);
        puts("Waiting for the accelerated display");
        while(query()){
            // A powered-off monitor may be absent at Aqua login.
            CGDirectDisplayID ids[8]; uint32_t count=0;
            if(!CGGetOnlineDisplayList(8,ids,&count)&&count>2)return 1;
            sleep(5);
        }
        if(system("/usr/bin/pmset displaysleepnow"))return 9;
        sleep(5);
        IOPMAssertionID a=kIOPMNullAssertionID;
        IOReturn status=IOPMAssertionDeclareUserActivity(CFSTR("Restore KBL monitor"),kIOPMUserActiveLocal,&a);
        printf("wake %x\n",status);
        sleep(10);
    }
    if(query())return 1;
    if(argc==1)return 0;
    CGDisplayConfigRef c=NULL;
    if(CGDisplayIsInMirrorSet(aux)){
        CGDirectDisplayID slave=CGDisplayMirrorsDisplay(aux)?aux:gpu;
        if(CGBeginDisplayConfiguration(&c))return 2;
        if(CGConfigureDisplayMirrorOfDisplay(c,slave,kCGNullDirectDisplay)){
            CGCancelDisplayConfiguration(c);return 3;
        }
        if(CGCompleteDisplayConfiguration(c,kCGConfigureForSession))return 4;
        sleep(5);
        if(query()||CGDisplayIsInMirrorSet(aux))return 5;
    }
    int small=!strcmp(argv[1],"small");
    if(CGBeginDisplayConfiguration(&c))return 6;
    if(CGConfigureDisplayOrigin(c,gpu,0,0)||CGConfigureDisplayOrigin(c,aux,1920,0)){
        CGCancelDisplayConfiguration(c);return 7;
    }
    CFArrayRef a=CGDisplayCopyAllDisplayModes(aux,NULL);
    if(small&&a)for(int i=0;i<CFArrayGetCount(a);i++){
        CGDisplayModeRef m=(CGDisplayModeRef)CFArrayGetValueAtIndex(a,i);
        if(CGDisplayModeGetWidth(m)==800&&CGDisplayModeGetHeight(m)==600&&CGDisplayModeIsUsableForDesktopGUI(m)){
            printf("VGA size request %d\n",CGConfigureDisplayWithDisplayMode(c,aux,m,NULL));break;
        }
    }
    CGError e=CGCompleteDisplayConfiguration(c,kCGConfigureForSession);
    if(a)CFRelease(a);
    if(e)return 8;
    sleep(3);
    if(query()||!CGDisplayIsMain(gpu))return 10;
    CFArrayRef modes=CGDisplayCopyAllDisplayModes(gpu,NULL);
    if(!modes)return 11;
    int target=argc==3?atoi(argv[2]):240;
    int found=0;
    for(int i=0;i<CFArrayGetCount(modes);i++){
        CGDisplayModeRef m=(CGDisplayModeRef)CFArrayGetValueAtIndex(modes,i);
        double hz=CGDisplayModeGetRefreshRate(m);
        if(CGDisplayModeGetWidth(m)==1920&&CGDisplayModeGetHeight(m)==1080&&hz>target-1&&hz<target+1&&CGDisplayModeIsUsableForDesktopGUI(m)){
            if(CGBeginDisplayConfiguration(&c))return 13;
            if(CGConfigureDisplayWithDisplayMode(c,gpu,m,NULL)){CGCancelDisplayConfiguration(c);return 14;}
            e=CGCompleteDisplayConfiguration(c,kCGConfigureForSession);
            printf("mode %.2f result %d\n",hz,e);
            found=1;
            break;
        }
    }
    CFRelease(modes);
    if(!found||e)return 12;
    sleep(6);
    return query()||!CGDisplayIsMain(gpu);
}
