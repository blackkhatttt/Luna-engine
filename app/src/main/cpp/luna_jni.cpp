#include <jni.h>
#include <android/asset_manager.h>
#include <android/asset_manager_jni.h>
#include <android/native_window.h>
#include <android/native_window_jni.h>
#include <android/log.h>
#include <lua.hpp>
#include <algorithm>
#include <cstdint>
#include <string>

#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, "LUNA2D", __VA_ARGS__)
static ANativeWindow* gWindow = nullptr;
static lua_State* gLua = nullptr;
static int gR=12, gG=12, gB=20, gA=255;

static int byteColor(lua_State* L, int i, int fallback) {
    double v=luaL_optnumber(L,i,fallback/255.0);
    return (int)(std::clamp(v,0.0,1.0)*255.0);
}
static int lClear(lua_State* L) {
    gR=byteColor(L,1,0); gG=byteColor(L,2,0);
    gB=byteColor(L,3,0); gA=byteColor(L,4,255);
    return 0;
}
static int lSetColor(lua_State* L) {
    gR=byteColor(L,1,255); gG=byteColor(L,2,255);
    gB=byteColor(L,3,255); gA=byteColor(L,4,255);
    return 0;
}
static int lRectangle(lua_State* L) {
    const char* mode=luaL_checkstring(L,1);
    int x=(int)luaL_checknumber(L,2), y=(int)luaL_checknumber(L,3);
    int w=(int)luaL_checknumber(L,4), h=(int)luaL_checknumber(L,5);
    if (!gWindow || std::string(mode)!="fill") return 0;
    ANativeWindow_Buffer b;
    if (ANativeWindow_lock(gWindow,&b,nullptr)!=0) return 0;
    const int left=std::clamp(x,0,b.width), top=std::clamp(y,0,b.height);
    const int right=std::clamp(x+w,0,b.width), bottom=std::clamp(y+h,0,b.height);
    uint32_t pixel=(uint32_t(gA)<<24)|(uint32_t(gB)<<16)|(uint32_t(gG)<<8)|uint32_t(gR);
    for(int py=top;py<bottom;++py) {
        auto* row=(uint32_t*)((uint8_t*)b.bits+py*b.stride*4);
        for(int px=left;px<right;++px) row[px]=pixel;
    }
    ANativeWindow_unlockAndPost(gWindow);
    return 0;
}
static void registerApi(lua_State* L) {
    lua_newtable(L);
    lua_newtable(L);
    lua_pushcfunction(L,lClear); lua_setfield(L,-2,"clear");
    lua_pushcfunction(L,lSetColor); lua_setfield(L,-2,"setColor");
    lua_pushcfunction(L,lRectangle); lua_setfield(L,-2,"rectangle");
    lua_setfield(L,-2,"graphics");
    lua_setglobal(L,"luna");
}
static bool loadAsset(AAssetManager* mgr, const char* name, std::string& out) {
    AAsset* a=AAssetManager_open(mgr,name,AASSET_MODE_BUFFER);
    if(!a) return false;
    size_t n=AAsset_getLength(a); out.resize(n);
    int read=AAsset_read(a,out.data(),n); AAsset_close(a);
    return read==(int)n;
}
extern "C" JNIEXPORT jboolean JNICALL
Java_com_lunaengine_app_LunaSurface_nativeStart(JNIEnv* env,jclass,jobject surface,jobject assets) {
    if(gLua) { lua_close(gLua); gLua=nullptr; }
    if(gWindow) { ANativeWindow_release(gWindow); gWindow=nullptr; }
    gWindow=ANativeWindow_fromSurface(env,surface);
    AAssetManager* mgr=AAssetManager_fromJava(env,assets);
    if(!gWindow || !mgr) return JNI_FALSE;
    std::string script;
    if(!loadAsset(mgr,"main.lua",script)) {
        LOGE("No se encontro main.lua en assets.");
        return JNI_FALSE;
    }
    gLua=luaL_newstate(); luaL_openlibs(gLua); registerApi(gLua);
    if(luaL_loadbuffer(gLua,script.data(),script.size(),"main.lua")!=LUA_OK ||
       lua_pcall(gLua,0,0,0)!=LUA_OK) {
        LOGE("Lua: %s",lua_tostring(gLua,-1)); lua_close(gLua); gLua=nullptr;
        return JNI_FALSE;
    }
    lua_getglobal(gLua,"luna"); lua_getfield(gLua,-1,"load");
    if(lua_isfunction(gLua,-1) && lua_pcall(gLua,0,0,0)!=LUA_OK)
        LOGE("luna.load: %s",lua_tostring(gLua,-1));
    lua_settop(gLua,0);
    return JNI_TRUE;
}
extern "C" JNIEXPORT void JNICALL
Java_com_lunaengine_app_LunaSurface_nativeFrame(JNIEnv*,jclass,jfloat dt) {
    if(!gLua || !gWindow) return;
    lua_getglobal(gLua,"luna"); lua_getfield(gLua,-1,"update");
    if(lua_isfunction(gLua,-1)) { lua_pushnumber(gLua,dt); if(lua_pcall(gLua,1,0,0)!=LUA_OK) { LOGE("update: %s",lua_tostring(gLua,-1)); lua_pop(gLua,1); } }
    else lua_pop(gLua,1);
    lua_pop(gLua,1);
    lua_getglobal(gLua,"luna"); lua_getfield(gLua,-1,"draw");
    if(lua_isfunction(gLua,-1) && lua_pcall(gLua,0,0,0)!=LUA_OK) { LOGE("draw: %s",lua_tostring(gLua,-1)); lua_pop(gLua,1); }
    else if(!lua_isfunction(gLua,-1)) lua_pop(gLua,1);
    lua_pop(gLua,1);
    ANativeWindow_Buffer b;
    if(ANativeWindow_lock(gWindow,&b,nullptr)==0) {
        uint32_t color=(uint32_t(gA)<<24)|(uint32_t(gB)<<16)|(uint32_t(gG)<<8)|uint32_t(gR);
        for(int y=0;y<b.height;++y) {
            auto* row=(uint32_t*)((uint8_t*)b.bits+y*b.stride*4);
            std::fill(row,row+b.width,color);
        }
        ANativeWindow_unlockAndPost(gWindow);
    }
}
extern "C" JNIEXPORT void JNICALL
Java_com_lunaengine_app_LunaSurface_nativeStop(JNIEnv*,jclass) {
    if(gLua) { lua_close(gLua); gLua=nullptr; }
    if(gWindow) { ANativeWindow_release(gWindow); gWindow=nullptr; }
}
