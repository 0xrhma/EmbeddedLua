#include "engine.cpp"
#include <lauxlib.h>
#include <lua.h>

extern "C" {
    #include <raylib.h>
}

 extern int main(int argc, char* const argv[]) {
    if (argc == 1) return -1;
    engine::init();

    engine::luaInit(argv[1]);

    engine::luaExportFunction("drawSquare", [&](lua_State* L) -> int {
        float x = luaL_checknumber(L, 1);
        float y = luaL_checknumber(L, 2);
        float size = luaL_checknumber(L, 3);
        enum engine::color col = (engine::color) luaL_checkinteger(L, 4);
        auto fvec2 = cam::worldToScreen(Vector2{(float)x, (float)y});
        size *= cam::cam.zoom.x;
        DrawRectangle(fvec2.x-(size/2), fvec2.y-(size/2), size, size, engine::__colorMap[col]);
        return 1;
    });

    engine::luaExportFunction("drawRectangle", [](lua_State* L) -> int {
        float x = luaL_checknumber(L, 1);
        float y = luaL_checknumber(L, 2);
        float width = luaL_checknumber(L, 3);
        float height = luaL_checknumber(L, 4);
        enum engine::color col = (engine::color) luaL_checkinteger(L, 5);

        width *= cam::cam.zoom.x;
        height *= cam::cam.zoom.y;

        auto pos = cam::worldToScreen(Vector2{x, y});
        DrawRectangle(pos.x, pos.y,width, height, engine::__colorMap[col]);
        return 1;
    });

    engine::luaExportFunction("drawRectangleLines", [](lua_State* L) -> int {
        float x = luaL_checknumber(L, 1);
        float y = luaL_checknumber(L, 2);
        float width = luaL_checknumber(L, 3);
        float height = luaL_checknumber(L, 4);
        enum engine::color col = (engine::color) luaL_checkinteger(L, 5);

        width *= cam::cam.zoom.x;
        height *= cam::cam.zoom.y;

        auto pos = cam::worldToScreen(Vector2{x, y});
        DrawRectangleLines(pos.x, pos.y,width, height, engine::__colorMap[col]);
        return 1;
    });

    engine::luaCallInit();

    engine::queue myqueue;
    engine::run([&]{
        ClearBackground(BLACK);
        cam::drawCamDbg();
        cam::update();
        engine::renderQueue(myqueue);
      });
    engine::close();
    return 0;
}
