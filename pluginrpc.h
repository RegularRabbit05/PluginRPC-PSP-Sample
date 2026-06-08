#pragma once

/*

MIT License

Copyright (c) 2026 RegularRabbit05

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.

*/

#include <systemctrl.h>
#include <string.h>

#pragma pack(push, 1)
struct PluginRPC_ActivityApi_v1 {
   u32 apiVersion;
   char name[64];
   char description[128];
   char state[128];
   char image[512];
};
#pragma pack(pop)

// ------------------------
#define PLUGINRPC_MINAPIVERSION   1
#define PLUGINRPC_APIVERSION      1
// ------------------------
#define PLUGINRPC_SUC_UNK         0
#define PLUGINRPC_SUC_OK          1
#define PLUGINRPC_SUC_UPDATED     2
// ------------------------
#define PLUGINRPC_NULL            -1
#define PLUGINRPC_MISMATCH        -2
#define PLUGINRPC_TRANSLATIONERR  -3
#define PLUGINRPC_NOTREADY        -4
#define PLUGINRPC_APINOTFOUND     -1000
// ------------------------

// Send a PluginRPC custom presence update, EVERY field can be NULL
int pluginrpc_send(char* name, char* description, char* state, char* image) {
    void * func = (void *) sctrlHENFindFunction("PluginRPC", "PluginRPC", 0xB198DFFD);
    if (func == NULL) return PLUGINRPC_APINOTFOUND;
    struct PluginRPC_ActivityApi_v1 status;
    memset(&status, 0, sizeof(status));
    status.apiVersion = PLUGINRPC_APIVERSION;
    if (name != NULL)        strncpy(status.name, name, sizeof(status.name) - 1);
    if (description != NULL) strncpy(status.description, description, sizeof(status.description) - 1);
    if (state != NULL)       strncpy(status.state, state, sizeof(status.state) - 1);
    if (image != NULL)       strncpy(status.image, image, sizeof(status.image) - 1);
    return ((int(*)(void*))func)(&status);
}
