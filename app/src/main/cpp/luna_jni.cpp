#include <jni.h>
#include <android/asset_manager.h>
#include <android/asset_manager_jni.h>
#include <android/native_window.h>
#include <android/native_window_jni.h>
#include <android/log.h>
extern "C" {
#include <lua.h>
#include <lauxlib.h>
#include <lualib.h>
}
#include <algorithm>
#include <cstdint>
#include <fstream>
#include <iterator>
#include <string>

#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, "LUNA2D", __VA_ARGS__)
static ANativeWindow* gWindow=nullptr;
static lua_State* gLua=nullptr;
static ANativeWindow_Buffer gBuffer{};
static bool gLocked=false;
static int gR=12,gG=12,gB=20,gA=255;

static int byteColor(lua_State* L,int i,int fallback) {
    double v=luaL_optnumber(L,i,fallback/255.0);
    return (int)(std::clamp(v,0.0,1.0)*255.0);
}
static uint32_t pixelColor() {
    return (uint32_t(gA)<<24)|(uint32_t(gB)<<16)|(uint32_t(gG)<<8)|uint32_t(gR);
}
static void fillRect(int x,int y,int w,int h,uint32_t color) {
    if(!gLocked) return;
    int left=std::clamp(x,0,gBuffer.width), top=std::clamp(y,0,gBuffer.height);
    int right=std::clamp(x+w,0,gBuffer.width), bottom=std::clamp(y+h,0,gBuffer.height);
    for(int py=top;py<bottom;++py) {
        auto* row=(uint32_t*)((uint8_t*)gBuffer.bits+py*gBuffer.stride*4);
        std::fill(row+left,row+right,color);
    }
}
static int lClear(lua_State* L) {
    gR=byteColor(L,1,0); gG=byteColor(L,2,0);
    gB=byteColor(L,3,0); gA=byteColor(L,4,255);
    fillRect(0,0,gBuffer.width,gBuffer.height,pixelColor());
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
    if(std::string(mode)=="fill") fillRect(x,y,w,h,pixelColor());
    return 0;
}
static void registerApi(lua_State* L) {
    lua_newtable(L); lua_newtable(L);
    lua_pushcfunction(L,lClear); lua_setfield(L,-2,"clear");
    lua_pushcfunction(L,lSetColor); lua_setfield(L,-2,"setColor");
    lua_pushcfunction(L,lRectangle); lua_setfield(L,-2,"rectangle");
    lua_setfield(L,-2,"graphics"); lua_setglobal(L,"luna");
}
static bool loadAsset(AAssetManager* mgr,const char* name,std::string& out) {
    AAsset* a=AAssetManager_open(mgr,name,AASSET_MODE_BUFFER);
    if(!a) return false;
    size_t n=AAsset_getLength(a); out.resize(n);
    int read=AAsset_read(a,out.data(),n); AAsset_close(a);
    return read==(int)n;
}
static bool loadGameScript(const std::string& dir,std::string& script) {
    std::ifstream file(dir+"/main.lua",std::ios::binary);
    if(!file) return false;
    script.assign(std::istreambuf_iterator<char>(file),std::istreambuf_iterator<char>());
    return !script.empty();
}
extern "C" JNIEXPORT jboolean JNICALL
Java_com_lunaengine_app_LunaSurface_nativeStart(JNIEnv* env,jclass,jobject surface,jobject assets,jstring gameDirectory) {
    if(gLua){lua_close(gLua);gLua=nullptr;}
    if(gWindow){ANativeWindow_release(gWindow);gWindow=nullptr;}
    gWindow=ANativeWindow_fromSurface(env,surface);
    AAssetManager* mgr=AAssetManager_fromJava(env,assets);
    if(!gWindow||!mgr) return JNI_FALSE;

    std::string dir;
    if(gameDirectory) {
        const char* chars=env->GetStringUTFChars(gameDirectory,nullptr);
        if(chars){dir=chars;env->ReleaseStringUTFChars(gameDirectory,chars);}
    }
    std::string script;
    bool externalGame=!dir.empty();
    if(externalGame ? !loadGameScript(dir,script) : !loadAsset(mgr,"main.lua",script)) {
        LOGE("No se pudo abrir main.lua del juego.");
        return JNI_FALSE;
    }

    gLua=luaL_newstate();
    if(!gLua) return JNI_FALSE;
    luaL_openlibs(gLua);
    registerApi(gLua);
    if(externalGame) {
        lua_getglobal(gLua,"package");
        lua_getfield(gLua,-1,"path");
        const char* oldPath=lua_tostring(gLua,-1);
        std::string path=dir+"/?.lua;"+dir+"/?/init.lua;";
        if(oldPath) path+=oldPath;
        lua_pop(gLua,1);
        lua_pushlstring(gLua,path.data(),path.size());
        lua_setfield(gLua,-2,"path");
        lua_pop(gLua,1);
    }
    if(luaL_loadbuffer(gLua,script.data(),script.size(),"main.lua")!=LUA_OK ||
       lua_pcall(gLua,0,0,0)!=LUA_OK) {
        LOGE("Lua: %s",lua_tostring(gLua,-1));
        lua_close(gLua);gLua=nullptr;return JNI_FALSE;
    }
    lua_getglobal(gLua,"luna");lua_getfield(gLua,-1,"load");
    if(lua_isfunction(gLua,-1)&&lua_pcall(gLua,0,0,0)!=LUA_OK) LOGE("luna.load: %s",lua_tostring(gLua,-1));
    lua_settop(gLua,0);
    return JNI_TRUE;
}
extern "C" JNIEXPORT void JNICALL
Java_com_lunaengine_app_LunaSurface_nativeFrame(JNIEnv*,jclass,jfloat dt) {
    if(!gLua||!gWindow||ANativeWindow_lock(gWindow,&gBuffer,nullptr)!=0)return;
    gLocked=true;
    fillRect(0,0,gBuffer.width,gBuffer.height,0xFF140C0C);
    lua_getglobal(gLua,"luna");lua_getfield(gLua,-1,"update");
    if(lua_isfunction(gLua,-1)){lua_pushnumber(gLua,dt);if(lua_pcall(gLua,1,0,0)!=LUA_OK){LOGE("update: %s",lua_tostring(gLua,-1));lua_pop(gLua,1);}}
    else lua_pop(gLua,1);
    lua_pop(gLua,1);
    lua_getglobal(gLua,"luna");lua_getfield(gLua,-1,"draw");
    if(lua_isfunction(gLua,-1)){if(lua_pcall(gLua,0,0,0)!=LUA_OK){LOGE("draw: %s",lua_tostring(gLua,-1));lua_pop(gLua,1);}}
    else lua_pop(gLua,1);
    lua_pop(gLua,1);
    gLocked=false;ANativeWindow_unlockAndPost(gWindow);
}
extern "C" JNIEXPORT void JNICALL
Java_com_lunaengine_app_LunaSurface_nativeStop(JNIEnv*,jclass) {
    if(gLua){lua_close(gLua);gLua=nullptr;}
    if(gWindow){ANativeWindow_release(gWindow);gWindow=nullptr;}
}
