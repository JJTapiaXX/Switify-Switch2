/*
Copyright 2020 Adubbz
Copyright 2020-2021 Luis Scheurenbrand
Copyright 2021 natinusala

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

#pragma once

#include <switch.h>
#include <borealis/core/video.hpp>
#include <EGL/egl.h>
namespace brls {
class SwitchVideoContext final : public VideoContext {
  public:
    SwitchVideoContext();
    ~SwitchVideoContext() override;
    void clear(NVGcolor color) override;
    void beginFrame() override;
    void endFrame() override;
    void resetState() override;
    void setSwapInterval(int interval) override;
    double getScaleFactor() override { return 1.0; }
    NVGcontext* getNVGContext() override { return vg; }
    void appletCallback(AppletHookType) { resizePending = true; }
    void recordStaticCommands() {}
  private:
    EGLDisplay display = EGL_NO_DISPLAY;
    EGLSurface surface = EGL_NO_SURFACE;
    EGLContext context = EGL_NO_CONTEXT;
    NVGcontext* vg = nullptr;
    int width = 0, height = 0;
    bool resizePending = true;
    void updateSize();
    void releaseVideo() noexcept;
};
}
