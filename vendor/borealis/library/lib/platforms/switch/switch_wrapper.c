/*
    Copyright 2019 natinusala
    Copyright 2019 WerWolv
    Copyright 2019 p-sam

    Licensed under the Apache License, Version 2.0 (the "License");
    you may not use this file except in compliance with the License.
    You may obtain a copy of the License at

        http://www.apache.org/licenses/LICENSE-2.0

    Unless required by applicable law or agreed to in writing, software
    distributed under the License is distributed on an "AS IS" BASIS,
    WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
    See the License for the specific language governing permissions and
    limitations under the License.
*/

#include <stdio.h>
#include <switch.h>
#include <unistd.h>
#include <sys/stat.h>
static bool locked;
static void trace(const char* stage, Result rc, const char* mode) {
    FILE* f = fopen("sdmc:/config/Switify/startup.log",mode);
    if (f) {
        fprintf(f,"%s 0x%x\n", stage, rc);
        fclose(f);
    }
}

static int nxlink_sock = -1;

void userAppInit()
{
    mkdir("sdmc:/config", 0755);
    mkdir("sdmc:/config/Switify", 0755);
    trace("Alpha 5 startup", appletGetAppletType(), "w");
    locked = R_SUCCEEDED(appletLockExit());
    trace("socket", socketInitializeDefault(), "a");

#ifdef DEBUG
    nxlink_sock = nxlinkStdio();
#endif

    trace("romfsInit", romfsInit(), "a");
    trace("plInitialize", plInitialize(PlServiceType_User), "a");
    trace("setsysInitialize", setsysInitialize(), "a");
    trace("setInitialize", setInitialize(), "a");
    trace("psmInitialize", psmInitialize(), "a");
    trace("nifmInitialize", nifmInitialize(NifmServiceType_User), "a");
    trace("lblInitialize", lblInitialize(), "a");
}

void userAppExit()
{
    printf("userAppExit\n");

    // backlight
    lblExit();
    // network state
    nifmExit();
    // power state
    psmExit();
    // system language...
    setExit();
    // system theme, system version...
    setsysExit();
    // system font
    plExit();

    romfsExit();

    if (nxlink_sock != -1)
        close(nxlink_sock);

    socketExit();

    if (locked) appletUnlockExit();
    trace("userAppExit complete", 0, "a");
}
