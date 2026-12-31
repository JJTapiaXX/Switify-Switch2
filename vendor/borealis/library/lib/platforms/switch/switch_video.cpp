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

#include <borealis/core/application.hpp>
#include <borealis/platforms/switch/switch_video.hpp>
#include <GLES3/gl3.h>
#include <cstdio>
#define NANOVG_GLES3_IMPLEMENTATION
#include <nanovg_gl.h>

namespace brls {
static void requireVideo(bool ready, const char* stage) {
    if (ready) return;
    if (auto* out = std::fopen("sdmc:/config/Switify/graphics.log", "a")) {
        std::fprintf(out, "%s EGL=0x%x\n", stage, eglGetError());
        std::fclose(out);
    }
    throw std::runtime_error(stage);
}
SwitchVideoContext::SwitchVideoContext() {
    try {
    auto* win = nwindowGetDefault();
    requireVideo(win != nullptr, "default window");
    requireVideo(R_SUCCEEDED(nwindowSetDimensions(win,1280,720)), "window");
    display = eglGetDisplay(EGL_DEFAULT_DISPLAY);
    requireVideo(display != EGL_NO_DISPLAY && eglInitialize(display,nullptr,nullptr), "eglInitialize");
    requireVideo(eglBindAPI(EGL_OPENGL_ES_API), "eglBindAPI");
    const EGLint attrs[] = {
        EGL_SURFACE_TYPE,EGL_WINDOW_BIT,EGL_RENDERABLE_TYPE,EGL_OPENGL_ES3_BIT,
        EGL_RED_SIZE,8,EGL_GREEN_SIZE,8,EGL_BLUE_SIZE,8,EGL_ALPHA_SIZE,8,
        EGL_DEPTH_SIZE,24,EGL_STENCIL_SIZE,8,EGL_NONE
    };
    EGLConfig cfg{};
    EGLint count=0;
    requireVideo(eglChooseConfig(display,attrs,&cfg,1,&count) && count==1, "eglChooseConfig");
    surface=eglCreateWindowSurface(display,cfg,win,nullptr);
    requireVideo(surface!=EGL_NO_SURFACE,"eglCreateWindowSurface");
    const EGLint version[]={EGL_CONTEXT_CLIENT_VERSION,3,EGL_NONE};
    context=eglCreateContext(display,cfg,EGL_NO_CONTEXT,version);
    requireVideo(context!=EGL_NO_CONTEXT, "eglCreateContext");
    requireVideo(eglMakeCurrent(display,surface,surface,context),"eglMakeCurrent");
    vg=nvgCreateGLES3(NVG_ANTIALIAS | NVG_STENCIL_STROKES);
    requireVideo(vg!=nullptr,"NanoVG GLES3");
    updateSize();
    setSwapInterval(VideoContext::swapInterval);
    } catch (...) {
        releaseVideo();
        throw;
    }
}
SwitchVideoContext::~SwitchVideoContext() { releaseVideo(); }
void SwitchVideoContext::releaseVideo() noexcept {
    if (vg) nvgDeleteGLES3(vg);
    if (display != EGL_NO_DISPLAY) {
        if (context != EGL_NO_CONTEXT) {
            eglMakeCurrent(display,EGL_NO_SURFACE,EGL_NO_SURFACE,EGL_NO_CONTEXT);
            eglDestroyContext(display,context);
        }
        if (surface != EGL_NO_SURFACE) eglDestroySurface(display,surface);
        eglTerminate(display);
    }
    eglReleaseThread();
}
void SwitchVideoContext::updateSize() {
    EGLint w=0,h=0;
    if (eglQuerySurface(display,surface,EGL_WIDTH,&w) &&
        eglQuerySurface(display,surface,EGL_HEIGHT,&h) && w>0 && h>0) {
        if (width!=w || height!=h) {
            width=w; height=h;
            Application::setWindowSize(width,height);
        }
        resizePending=false;
    }
}
void SwitchVideoContext::beginFrame() {
    if (resizePending) updateSize();
    glViewport(0,0,width,height);
}
void SwitchVideoContext::clear(NVGcolor color) {
    glDisable(GL_SCISSOR_TEST);
    glStencilMask(0xff);
    glColorMask(GL_TRUE,GL_TRUE,GL_TRUE,GL_TRUE);
    glClearColor(color.r,color.g,color.b,color.a);
    glClear(GL_COLOR_BUFFER_BIT|GL_STENCIL_BUFFER_BIT);
}
void SwitchVideoContext::endFrame() { eglSwapBuffers(display,surface); }
void SwitchVideoContext::resetState() { glBindFramebuffer(GL_FRAMEBUFFER,0); }
void SwitchVideoContext::setSwapInterval(int interval) {
    VideoContext::swapInterval=interval;
    eglSwapInterval(display,interval);
}
}
