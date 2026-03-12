#pragma once
#include "types.cpp"
extern "C" {
    #include <raylib.h>
}

namespace cam {
    struct camera {
        Vector2 pos {0, 0};
        Vector2 scale {1, 1};
    };
    camera cam;
    Vector2 worldToScreen(Vector2 pos){
        auto res = pos - cam.pos; // transform of origin
        return res;
    }
    Vector2 screenToWorld(Vector2 pos) {
        auto res = pos + cam.pos; // transform of origin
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
        sprintf(buf, " scaleX: %.2f", cam.scale.x);
        DrawText(buf, 0, size*(off++), size, BLUE);
        sprintf(buf, " scaleY: %.2f", cam.scale.y);
        DrawText(buf, 0, size*(off++), size, BLUE);
    }
    Vector2 _pmpos;
    float dragSensitivity = 1.0f;
    void update() {
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) _pmpos = GetMousePosition();
        else if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
            auto diff = (_pmpos - GetMousePosition());
            diff *= dragSensitivity;
            cam.pos += diff;
            _pmpos = GetMousePosition();
        }
    }
}
