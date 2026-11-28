#include "visualice.h"
#include "render.h"
#include "rooms.h"
#include "triangulation.h"
#include "graph.h"
#include "kruskal.h"

#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdlib.h>

#define SCALE 10
#define BG_R 20
#define BG_G 20
#define BG_B 30

//koodi tässä tiedostossa on Copilotin tuottamaa

static void draw_point(SDL_Renderer *r, double x, double y) {
    SDL_Rect cell = {
        (int)(x * SCALE) - SCALE/4,
        (int)(y * SCALE) - SCALE/4,
        SCALE/2, SCALE/2
    };
    SDL_RenderFillRect(r, &cell);
}

static void draw_line_between_rooms(SDL_Renderer *r,
                                    const Point *points,
                                    int idx_a, int idx_b) {
    SDL_RenderDrawLine(r,
        (int)(points[idx_a].x * SCALE), (int)(points[idx_a].y * SCALE),
        (int)(points[idx_b].x * SCALE), (int)(points[idx_b].y * SCALE));
}

static void wait_for_space(SDL_Renderer *r) {
    SDL_RenderPresent(r);
    SDL_Event ev;
    int waiting = 1;
    while (waiting) {
        while (SDL_PollEvent(&ev)) {
            if (ev.type == SDL_QUIT) { SDL_Quit(); exit(0); }
            if (ev.type == SDL_KEYDOWN &&
                ev.key.keysym.sym == SDLK_SPACE) {
                waiting = 0;
            }
        }
        SDL_Delay(16);
    }
}

int run_visualization(const GeneratorOptions *options) {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        fprintf(stderr, "SDL_Init: %s\n", SDL_GetError());
        return -1;
    }

    SDL_Window *win = SDL_CreateWindow(
        "Labyrintti - vaiheet",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        options->width * SCALE, options->height * SCALE,
        SDL_WINDOW_SHOWN);
    if (!win) { SDL_Quit(); return -1; }

    SDL_Renderer *r = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED);
    if (!r) { SDL_DestroyWindow(win); SDL_Quit(); return -1; }

    /* Vaihe 1: pisteet */
    Point *rooms = NULL;
    if (place_rooms(options->num_rooms, options->width, options->height,
                    options->min_room_distance, options->seed, &rooms) != 1) {
        goto fail;
    }

    SDL_SetRenderDrawColor(r, BG_R, BG_G, BG_B, 255);
    SDL_RenderClear(r);
    SDL_SetRenderDrawColor(r, 255, 255, 255, 255);
    for (int i = 0; i < options->num_rooms; i++) {
        draw_point(r, rooms[i].x, rooms[i].y);
    }
    wait_for_space(r);

    /* Vaihe 2: Delaunay-triangulaatio */
    Triangulation tri;
    triangulation_init(&tri);
    for (int i = 0; i < options->num_rooms; i++) {
        if (triangulation_add_point(&tri, rooms[i]) < 0) goto fail_tri;
    }
    if (bowyer_watson(&tri) != 1) goto fail_tri;

    SDL_SetRenderDrawColor(r, BG_R, BG_G, BG_B, 255);
    SDL_RenderClear(r);
    SDL_SetRenderDrawColor(r, 100, 200, 255, 255);
    for (int i = 0; i < tri.num_triangles; i++) {
        Triangle t = tri.triangles[i];
        draw_line_between_rooms(r, tri.points, t.p1, t.p2);
        draw_line_between_rooms(r, tri.points, t.p2, t.p3);
        draw_line_between_rooms(r, tri.points, t.p3, t.p1);
    }
    wait_for_space(r);

    /* Vaihe 3: Graafi + MST */
    Graph full, mst;
    graph_init(&full);
    graph_init(&mst);  /* KORJAUS: alusta mst ennen Kruskalia */

    if (graph_from_triangulation(&full, &tri) != 1) goto fail_mst;
    if (kruskal_minimum_spanning_tree(&full, options->num_rooms, &mst) != 1)
        goto fail_mst;

    SDL_SetRenderDrawColor(r, BG_R, BG_G, BG_B, 255);
    SDL_RenderClear(r);

    /* 3a: kaikki Delaunay-kaaret harmaana */
    SDL_SetRenderDrawColor(r, 80, 80, 80, 255);
    for (int i = 0; i < full.num_edges; i++) {
        draw_line_between_rooms(r, tri.points,
            full.edges[i].edge.p1, full.edges[i].edge.p2);
    }
    /* 3b: MST korostettuna keltaisena */
    SDL_SetRenderDrawColor(r, 255, 220, 80, 255);
    for (int i = 0; i < mst.num_edges; i++) {
        draw_line_between_rooms(r, tri.points,
            mst.edges[i].edge.p1, mst.edges[i].edge.p2);
    }
    /* 3c: pisteet päälle */
    SDL_SetRenderDrawColor(r, 255, 255, 255, 255);
    for (int i = 0; i < options->num_rooms; i++) {
        draw_point(r, rooms[i].x, rooms[i].y);
    }
    wait_for_space(r);

    /* Vaihe 4: valmis labyrintti */
    char **grid = NULL;
    if (render_maze_ascii(tri.points, options->num_rooms, &mst,
                          options->width, options->height, &grid) != 1)
        goto fail_mst;

    SDL_SetRenderDrawColor(r, BG_R, BG_G, BG_B, 255);
    SDL_RenderClear(r);
    for (int y = 0; y < options->height; y++) {
        for (int x = 0; x < options->width; x++) {
            SDL_Rect cell = { x*SCALE, y*SCALE, SCALE, SCALE };
            switch (grid[y][x]) {
                case MAZE_WALL:  SDL_SetRenderDrawColor(r, 40, 40, 50, 255); break;
                case MAZE_FLOOR: SDL_SetRenderDrawColor(r, 220, 220, 220, 255); break;
                case MAZE_ROOM:  SDL_SetRenderDrawColor(r, 255, 100, 100, 255); break;
            }
            SDL_RenderFillRect(r, &cell);
        }
    }
    wait_for_space(r);

    free_render_grid(grid, options->height);
    graph_free(&mst);
    graph_free(&full);
    triangulation_free(&tri);
    free(rooms);
    SDL_DestroyRenderer(r);
    SDL_DestroyWindow(win);
    SDL_Quit();
    return 1;

fail_mst:
    graph_free(&mst);
    graph_free(&full);
    triangulation_free(&tri);
    free(rooms);
    SDL_DestroyRenderer(r);
    SDL_DestroyWindow(win);
    SDL_Quit();
    return -1;

fail_tri:
    triangulation_free(&tri);
    free(rooms);
    SDL_DestroyRenderer(r);
    SDL_DestroyWindow(win);
    SDL_Quit();
    return -1;

fail:
    free(rooms);
    SDL_DestroyRenderer(r);
    SDL_DestroyWindow(win);
    SDL_Quit();
    return -1;
}