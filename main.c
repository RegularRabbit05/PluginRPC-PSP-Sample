#include <pspuser.h>
#include <pspdebug.h>
#include <pspdisplay.h>

// Use the comments in the code as tutorial, check all the way down in this file!

/*
This is a modified sample from PSPSDK.
PluginRPC and its header are under the MIT license.
Original license of PSPSDK follows below:

Copyright (c) 2005  adresd
Copyright (c) 2005  Marcus R. Brown
Copyright (c) 2005  James Forshaw
Copyright (c) 2005  John Kelley
Copyright (c) 2005  Jesper Svennevid
All rights reserved.

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions
are met:
1. Redistributions of source code must retain the above copyright
   notice, this list of conditions and the following disclaimer.
2. Redistributions in binary form must reproduce the above copyright
   notice, this list of conditions and the following disclaimer in the
   documentation and/or other materials provided with the distribution.
3. The names of the authors may not be used to endorse or promote products
   derived from this software without specific prior written permission.

THIS SOFTWARE IS PROVIDED BY THE AUTHORS ``AS IS'' AND ANY EXPRESS OR
IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES
OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED.
IN NO EVENT SHALL THE AUTHORS BE LIABLE FOR ANY DIRECT, INDIRECT,
INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT
NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
(INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF
THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

*/

PSP_MODULE_INFO("PluginRPC-Sample", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(PSP_THREAD_ATTR_USER);

int exit_callback(int, int, void *) {
    sceKernelExitGame();
    return 0;
}

int callback_thread(SceSize, void *) {
    const int cbid = sceKernelCreateCallback("Exit Callback", exit_callback, NULL);
    sceKernelRegisterExitCallback(cbid);
    sceKernelSleepThreadCB();
    return 0;
}

int setup_callbacks(void) {
    const int thid = sceKernelCreateThread("update_thread", callback_thread, 0x11, 0xFA0, 0, 0);
    if (thid >= 0) sceKernelStartThread(thid, 0, 0);
    return thid;
}

// Just add this import in your project and copy pluginrpc.h to your include/ folder.
// Remember to add " -lpspsystemctrl_user " to your linker flags!
#include "pluginrpc.h"

int main(void)  {
    setup_callbacks();
    pspDebugScreenInit();
    pspDebugScreenSetXY(0, 0);
    pspDebugScreenPrintf("Hello World!\n");
    sceKernelDelayThreadCB(1000000 * 5); // You don't have to wait, but the status will still be delayed by about 5 seconds (Wi-Fi connecting)

    // This is how you can set the rich presence. If the plugin is not detected it just returns an error and nothing else happens...
    // Each field can be NULL!
    const int result = pluginrpc_send(
        "Name"    /* Name: this is what appears in the Discord status */,
        "Details" /* Details: what is the user doing? Playing a level? Listening to music? */,
        "State"   /* State: more information that doesn't fit in the Details, for example progression % or the user's name */,
        "https://activity-icons.pluginrpc.projects.regdev.me/images/pspe.png" /* Image: you can freely use an url to any image, but make sure it doesn't expire */
    );

    // If result is 0 or any positive number, congratulations, it worked!
    pspDebugScreenPrintf(result >= 0 ? "sent! %d" : "error :( %d", result);

    sceKernelDelayThreadCB(1000000 * 10);
    // You can also update it later, perhaps on level change?
    pluginrpc_send("Hey", "Update!", NULL, NULL);
    // But remember, ONLY 3 STATUS CHANGES every 10 seconds or you will get RATE-LIMITED!

    while (1) sceDisplayWaitVblankStartCB();

    return 0;
}
