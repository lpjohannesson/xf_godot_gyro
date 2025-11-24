#include "gyro_manager.h"
#include <godot_cpp/core/class_db.hpp>

using namespace godot;

GyroManager::GyroManager() {
	SDL_Init(SDL_INIT_GAMECONTROLLER);
}

GyroManager::~GyroManager() {
    if (controller) {
        SDL_GameControllerClose(controller);
    }

    SDL_Quit();
}

void GyroManager::_bind_methods() {
    ClassDB::bind_method(D_METHOD("poll"), &GyroManager::poll);
    ClassDB::bind_method(D_METHOD("get_gyro"), &GyroManager::get_gyro);
    ClassDB::bind_method(D_METHOD("get_accel"), &GyroManager::get_accel);
}

void GyroManager::poll() {
    SDL_Event event;

    while (SDL_PollEvent(&event)) {
        switch (event.type) {
        case SDL_CONTROLLERDEVICEADDED:
            if (!controller) {
                controller = SDL_GameControllerOpen(event.cdevice.which);

                SDL_GameControllerSetSensorEnabled(controller, SDL_SENSOR_GYRO, SDL_TRUE);
                SDL_GameControllerSetSensorEnabled(controller, SDL_SENSOR_ACCEL, SDL_TRUE);
            }
            break;
        case SDL_CONTROLLERDEVICEREMOVED:
            SDL_GameControllerClose(controller);
            controller = nullptr;
        }
    }

    if (controller) {
        SDL_GameControllerGetSensorData(controller, SDL_SENSOR_GYRO, &gyro[0], 3);
        SDL_GameControllerGetSensorData(controller, SDL_SENSOR_ACCEL, &accel[0], 3);
    }
}

Vector3 GyroManager::get_gyro() {
    return gyro;
}


Vector3 GyroManager::get_accel() {
    return accel;
}