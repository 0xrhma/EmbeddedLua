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
        int x = luaL_checknumber(L, 1);
        int y = luaL_checknumber(L, 2);
        int size = luaL_checknumber(L, 3);
        engine::drawCenteredSquare(cam::worldToScreen(Vector2{(float)x, (float)y}), size);
        return 1;
    });

    engine::luaExportFunction("drawRectangle", [](lua_State* L) -> int {
        int x = luaL_checknumber(L, 1);
        int y = luaL_checknumber(L, 2);
        int width = luaL_checknumber(L, 3);
        int height = luaL_checknumber(L, 4);

        DrawRectangle((float)x-cam::cam.pos.x, (float)y-cam::cam.pos.y, (float)width, (float)height, WHITE);
        return 1;
    });

    engine::luaExportFunction("drawRectangleLines", [](lua_State* L) -> int {
        int x = luaL_checknumber(L, 1);
        int y = luaL_checknumber(L, 2);
        int width = luaL_checknumber(L, 3);
        int height = luaL_checknumber(L, 4);
        DrawRectangleLines((float)x-cam::cam.pos.x, (float)y-cam::cam.pos.y, (float)width, (float)height, WHITE);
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
