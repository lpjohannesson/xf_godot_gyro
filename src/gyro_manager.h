#pragma once

#include <godot_cpp/classes/object.hpp>
#include <SDL2/SDL.h>

namespace godot {
    class GyroManager : public Object {
        GDCLASS(GyroManager, Object)
    
    private:
        SDL_GameController *controller = nullptr;
        Vector3 gyro, accel;

    protected:
        static void _bind_methods();

    public:
        void poll();

        Vector3 get_gyro();
        Vector3 get_accel();

        GyroManager();
        ~GyroManager();
    };
}