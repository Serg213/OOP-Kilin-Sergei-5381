#include "Movement.h"
#include "Tilemap.h"
#include "Robot.h"
#include <cstdlib>

bool Movement::move_player(Tilemap& map, Robot* player, int dx, int dy, int& remaining_speed) {
    return try_step(map, player, dx, dy, remaining_speed);
}

bool Movement::move_robot_towards(Tilemap& map, Robot* robot, int target_x, int target_y, int& remaining_speed) {
    int dx = target_x - robot->get_x();
    int dy = target_y - robot->get_y();

    int step_x = 0, step_y = 0;
    if (std::abs(dx) >= std::abs(dy)) {
        if (dx > 0) {
            step_x = 1;
        } else if (dx < 0) {
            step_x = -1;
        }
    } else {
        if (dy > 0) {
            step_y = 1;
        } else if (dy < 0) {
            step_y = -1;
        }
    }
    int directions_x[4] = {step_x, step_y, -step_y, -step_x};
    int directions_y[4] = {step_y, step_x, -step_x, -step_y};

    for (int k = 0; k < 4; k++) {
        if (directions_x[k] == 0 && directions_y[k] == 0) {
            continue;
        }
        if (try_step(map, robot, directions_x[k], directions_y[k], remaining_speed)) {
            return true;
        }
    }
    return false;
}

bool Movement::try_step(Tilemap& map, Robot* robot, int dx, int dy, int& remaining_speed) {
    int new_x = robot->get_x() + dx;
    int new_y = robot->get_y() + dy;

    if (map.is_in_bounds(new_x, new_y) == false) {
        return false;
    }
    int cost = 1 + map.get_tile(new_x, new_y).get_passability();
    if (cost > remaining_speed) {
        return false;
    }
    if (map.move_robot(robot, new_x, new_y) == false) {
        return false;
    }
    remaining_speed -= cost;
    return true;
}