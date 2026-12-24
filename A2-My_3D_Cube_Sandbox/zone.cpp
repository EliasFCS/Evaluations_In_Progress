#include "header.hpp"

const std::vector<Obstacle_Cube> &Zone_Obstacles() {
    static const std::vector<Obstacle_Cube> obstacles = {
        { {  4.0f, 1.0f,   0.0f }, 2.0f, SKYBLUE, DARKBLUE  },
        { { -3.0f, 1.5f,  -4.0f }, 3.0f, GOLD,    ORANGE    },
        { {  0.0f, 0.75f,  5.0f }, 1.5f, LIME,    DARKGREEN }
    };
    return obstacles;
}

void Zone(Draw_Cube_Edges_Fn draw_edges) {
    for (const Obstacle_Cube &obs : Zone_Obstacles()) {
        DrawCube(obs.position, obs.size, obs.size, obs.size, obs.fill_color);
        if (draw_edges != nullptr) {
            draw_edges(obs.position, obs.size, 0.04f, obs.edge_color);
        }
    }
}
