#pragma once
#include <functional>
#include <lauxlib.h>
#include <lua.h>
#include <luajit-2.1/lua.h>
#include <lualib.h>
#include <memory>
#include <raylib.h>
#include <lua.hpp>
#include "camera.cpp"
#include <functional>
#include <string>
#include <unordered_map>
#include <unordered_map>
#include <memory>
#include <string>

std::unordered_map<std::string, std::function<int(lua_State*)>> func_map;

int trampoline(lua_State* L)
{
    const char* name = lua_tostring(L, lua_upvalueindex(1));
    auto it = func_map.find(name);
    if (it != func_map.end()) {
        return it->second(L);
    }
    return 0;
}

void register_function(lua_State* L, const std::string& name, std::function<int(lua_State*)> f)
{
    func_map[name] = f;

    lua_pushstring(L, name.c_str());      // push function name as upvalue
    lua_pushcclosure(L, trampoline, 1);   // 1 upvalue
    lua_setglobal(L, name.c_str());       // global.name = trampoline
}



extern "C" {
    #include <assert.h>
}

namespace engine {
    lua_State *L = NULL;

    enum color {red, white, green, blue};
    std::unordered_map<enum color, Color> __colorMap;

    class Drawable {
    public:
        virtual ~Drawable() = default;
        virtual void Draw() {};
    };

    typedef std::vector<std::unique_ptr<Drawable>> queue;

    void drawCenteredSquare(Vector2 pos, int size) {
        DrawRectangle(pos.x-(size>>1), pos.y-(size>>1), size, size, WHITE);
    }

    class Rectangle : public Drawable {
    public:
        Rectangle(int pos_x, int pos_y, int width, int height)
            : pos(Vector2{(float)pos_x, (float)pos_y}), width(width), height(height) {}
        Rectangle(Vector2 pos, int width, int height)
            : pos(pos), width(width), height(height) {}
        virtual void Draw() override {
            auto fpos = cam::worldToScreen(pos);
            DrawRectangle(fpos.x, fpos.y, width, height, WHITE);
        }
    private:
        Vector2 pos;
        int width;
        int height;
    };

    void renderQueue(queue& myqueue) {
        for (auto& d : myqueue) {
            d->Draw();
        }
    }

    void luaLoadFile (std::string src) {
        L = luaL_newstate();
        luaL_openlibs(L);
        assert(luaL_dofile(L, src.c_str()) == LUA_OK);
    }

    void luaCallUpdate (float dt) {
        lua_getglobal(L, "Update");
        assert(lua_isfunction(L, -1));
        lua_pushnumber(L, dt);
        int status = lua_pcall(L, 1, 0, 0);
        if (status != LUA_OK) {
            const char *err = lua_tostring(L, -1);
            printf("lua update error:\n %s\n", err);

            lua_pop(L, 1);
        }
        assert(status == LUA_OK);
    }
    template <typename T>
    void luaSetGlobal(std::string var, T value) {
        lua_pushnumber(L, value);
        lua_setglobal(L, var.c_str());
    }

    void luaUpdateGlobals() {
        luaSetGlobal("windowWidth", GetScreenWidth());
        luaSetGlobal("windowHeight", GetScreenHeight());
        luaSetGlobal("mouseX", GetMouseX());
        luaSetGlobal("mouseY", GetMouseY());
        auto mpos = GetMousePosition();
        mpos = cam::screenToWorld(mpos);
        luaSetGlobal("mouseX_world", mpos.x);
        luaSetGlobal("mouseY_world", mpos.y);
    }

    void luaCallInit() {;
        luaSetGlobal("red", red);
        luaSetGlobal("white", white);
        luaSetGlobal("green", green);
        luaSetGlobal("blue", blue);
        lua_getglobal(L, "Init");
        assert(lua_pcall(L, 0, 0, 0) == LUA_OK);
        luaUpdateGlobals();

    }

    void luaInit(std::string str) {
        luaLoadFile(str.c_str());
    }


    void init() {
        __colorMap[red] = RED;
        __colorMap[white] = WHITE;
        __colorMap[green] = GREEN;
        __colorMap[blue] = BLUE;
        InitWindow(1200,800,"window");
        SetWindowState(FLAG_WINDOW_RESIZABLE);
        SetTargetFPS(165);

    }

    void close() {
        CloseWindow();
    }

    void run(std::function<void()> update) {
        while (!WindowShouldClose()) {
            BeginDrawing();
            // lua update call
            update();

            luaUpdateGlobals();
            luaCallUpdate(GetFrameTime());

            EndDrawing();
        }
    }

    Vector2 getScreenSize() {
        return Vector2{.x=(float)GetScreenWidth(), .y = (float)GetScreenHeight()};
    }

    int trampoline(lua_State* L)
    {
        const char* name = lua_tostring(L, lua_upvalueindex(1));
        auto it = func_map.find(name);
        if (it != func_map.end()) {
            return it->second(L);
        }
        return 0;
    }

    void luaExportFunction(const std::string& name, std::function<int(lua_State*)> f)
    {
        func_map[name] = f;
        lua_pushstring(L, name.c_str());
        lua_pushcclosure(L, trampoline, 1);
        lua_setglobal(L, name.c_str());
    }
}
