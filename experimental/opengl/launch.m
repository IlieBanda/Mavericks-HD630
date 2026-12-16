#import <Cocoa/Cocoa.h>

static int fail(NSString *reason) {
    NSAlert *a = [[NSAlert alloc] init];
    a.messageText = @"HD 630";
    a.informativeText = reason;
    [a runModal];
    return 1;
}

int main(void) {
    @autoreleasepool {
        [NSApplication sharedApplication];
        [NSApp setActivationPolicy:NSApplicationActivationPolicyRegular];
        [NSApp activateIgnoringOtherApps:YES];
        NSString *root = @"/Library/KBLWindowTest/gl";
        NSMutableArray *paths = [NSMutableArray array];
        for (NSString *part in @[@"full", @"engine", @"image", @"helpers",
             @"native/AppleIntelKBLGraphicsGLDriver.bundle/Contents/MacOS", @""])
            [paths addObject:[root stringByAppendingPathComponent:part]];
        NSString *libs = [paths componentsJoinedByString:@":"];
        NSString *inject = [NSString stringWithFormat:@"%@/lock.dylib:%@/engine/GLEngine", root, root];
        for (NSString *file in [inject componentsSeparatedByString:@":"])
            if (![[NSFileManager defaultManager] isReadableFileAtPath:file])
                return fail([@"Missing component " stringByAppendingString:file]);
        NSOpenPanel *p = [NSOpenPanel openPanel];
        p.allowedFileTypes = @[@"app"];
        p.directoryURL = [NSURL fileURLWithPath:@"/Applications"];
        p.message = @"Choose a closed 64-bit application for experimental HD 630 graphics.";
        if ([p runModal] != NSModalResponseOK) return 0;
        NSString *bid = [NSBundle bundleWithURL:p.URL].bundleIdentifier;
        if (!bid || [NSRunningApplication runningApplicationsWithBundleIdentifier:bid].count)
            return fail(@"Choose a valid application that is not already running.");
        NSDictionary *env = @{@"GLLLVM_NO_JIT":@"1", @"DYLD_FRAMEWORK_PATH":root,
            @"DYLD_LIBRARY_PATH":libs, @"DYLD_FORCE_FLAT_NAMESPACE":@"1",
            @"DYLD_INSERT_LIBRARIES":inject};
        NSError *err = nil;
        if (![[NSWorkspace sharedWorkspace] launchApplicationAtURL:p.URL
            options:NSWorkspaceLaunchDefault configuration:@{NSWorkspaceLaunchConfigurationEnvironment:env}
            error:&err]) return fail(err.localizedDescription ?: @"Launch failed.");
        return 0;
    }
}
