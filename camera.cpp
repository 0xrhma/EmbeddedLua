#pragma once
#include "types.cpp"
extern "C" {
    #include <raylib.h>
}

namespace cam {
    struct camera {
        Vector2 pos {0, 0};
        Vector2 zoom {1, 1};
    };
    camera cam;
    Vector2 worldToScreen(Vector2 pos){
        auto res = pos - cam.pos; // transform of origin
        res.x *= cam.zoom.x;
        res.y *= cam.zoom.y;
        return res;
    }
    Vector2 screenToWorld(Vector2 pos) {
        auto res = pos;
        res.x /= cam.zoom.x;
        res.y /= cam.zoom.y;
        res += cam.pos;
        return res;
    }
    void drawCamDbg() {
        char buf[64];
        int off = 0;
        int size = 25;
        sprintf(buf, "CAMERA_DBG");
        DrawText(buf, 0, size*(off++), size, YELLOW);
        sprintf(buf, " pos_x : %.2f", cam.pos.x);
        DrawText(buf, 0, size*(off++), size, GREEN);
        sprintf(buf, " pos_y : %.2f", cam.pos.y);
        DrawText(buf, 0, size*(off++), size, GREEN);
        sprintf(buf, " zoomX : %.2f", cam.zoom.x);
        DrawText(buf, 0, size*(off++), size, BLUE);
        sprintf(buf, " zoomY : %.2f", cam.zoom.y);
        DrawText(buf, 0, size*(off++), size, BLUE);
    }
    Vector2 _pmpos;
    float dragSensitivity = 1.0f;
    float scrollSensitivity = 0.02f;
    void update() {
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) _pmpos = GetMousePosition();
        else if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
            auto diff = (_pmpos - GetMousePosition());
            diff *= dragSensitivity;
            cam.pos += diff;
            _pmpos = GetMousePosition();
        }

        {
            float scrollAmount = GetMouseWheelMove();
            // make it zoom towards the mouse pos
            if (scrollAmount != 0.0f) {
                auto mposScreen = GetMousePosition();
                auto mposWorldOld = screenToWorld(mposScreen);

                cam.zoom += Vector2{scrollSensitivity*scrollAmount, scrollSensitivity*scrollAmount};
                
                auto mposWorldNew = screenToWorld(mposScreen);
                cam.pos += (mposWorldOld - mposWorldNew);
            }
        }
    }
}
