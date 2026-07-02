#include <raylib.h>
#include <stdint.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

/* Datastructure */

/* Dequeue */
typedef struct {
    int *items;
    size_t capacity;
    int front;
    size_t count;
} dequeue_t;
void dequeue_terminate(dequeue_t* dequeue) {
    if(dequeue->items)
        free(dequeue->items);
}
int dequeue_init(dequeue_t* dequeue, size_t n) {
    dequeue->items = malloc(sizeof(int) * n);
    if(!dequeue->items)
        return EXIT_FAILURE;
    dequeue->capacity = n;
    dequeue->front = 0;
    dequeue->count = 0;

    return EXIT_SUCCESS;
}
void dequeue_free(dequeue_t* dequeue) {
    if(dequeue) {
        dequeue_terminate(dequeue);
        free(dequeue);
    }
}
dequeue_t* dequeue_alloc(size_t n) {
    dequeue_t* dequeue;

    dequeue = malloc(sizeof(dequeue_t));
    if(!dequeue)
        return NULL;
    dequeue_init(dequeue, n);
    return dequeue;
}
int dequeue_push_back(dequeue_t* dequeue, size_t value) {
    if(dequeue->count >= dequeue->capacity)
        return EXIT_FAILURE;
    int back;

    back = (dequeue->front + dequeue->count) % dequeue->capacity;
    dequeue->items[back] = value;
    dequeue->count++;

    return EXIT_SUCCESS;
}
int dequeue_push_front(dequeue_t* dequeue, size_t value) {
    if(dequeue->count >= dequeue->capacity)
        return EXIT_FAILURE;

    dequeue->front = (dequeue->front + dequeue->capacity - 1) % dequeue->capacity;
    dequeue->items[dequeue->front] = value;
    dequeue->count++;

    return EXIT_SUCCESS;
}
ssize_t dequeue_pop_back(dequeue_t* dequeue) {
    if(dequeue->count == 0)
        return -1;
    int back;
    size_t value;

    back = (dequeue->front + dequeue->count - 1) % dequeue->capacity;
    value = dequeue->items[back];
    dequeue->count--;

    return value;
}
ssize_t dequeue_pop_front(dequeue_t* dequeue) {
    if(dequeue->count == 0)
        return -1;
    size_t value;

    value = dequeue->items[dequeue->front];
    dequeue->front = (dequeue->front + 1) % dequeue->capacity;
    dequeue->count--;

    return value;
}
int dequeue_empty(const dequeue_t* dequeue) {
    return dequeue->count == 0;
}

/* Graph */
typedef struct {
    int **adj;
    size_t len;
} graph_t;
void graph_terminate(graph_t* graph) {
    if(graph->adj) {
        for(size_t i = 0; i < graph->len; i++)
            if(graph->adj[i])
                free(graph->adj[i]);
        free(graph->adj);
    }
}
int graph_init(graph_t* graph, size_t len) {
    graph->adj = malloc(sizeof(int*) * len);
    if(!graph->adj)
        return EXIT_FAILURE;
    for(graph->len = 0; graph->len < len; graph->len++) {
        graph->adj[graph->len] = malloc(sizeof(int) * len);
        if(!graph->adj[graph->len]) {
            graph_terminate(graph);
            return EXIT_FAILURE;
        }
        memset(graph->adj[graph->len], 0, sizeof(int) * len);
    }
    return EXIT_SUCCESS;
}
void graph_free(graph_t* graph) {
    if(graph) {
        graph_terminate(graph);
        free(graph);
    }
}
graph_t* graph_alloc(size_t len) {
    graph_t* graph;

    graph = malloc(sizeof(graph_t));
    if(!graph) {
        graph_free(graph);
        return NULL;
    }
    graph_init(graph, len);

    return graph;
}
void graph_add_edge(graph_t *graph, int node1, int node2) {
    graph->adj[node1][node2] = 1;
    graph->adj[node2][node1] = 1;
}
int graph_get_edge(const graph_t *graph, int node1, int node2) {
    return graph->adj[node1][node2];
}
void graph_get_neighbors(const graph_t *graph, int node, int* neighbors, size_t* nneighbors) {
    *nneighbors = 0;
    for(int i = 0; i < graph->len; i++) {
        if(i != node && graph_get_edge(graph, node, i) != 0) {
            neighbors[*nneighbors] = i;
            (*nneighbors)++;
        }
    }
}
void graph_get_neighbors_not_in(const graph_t *graph, int node, int* neighbors, size_t* nneighbors, int* exclude) {
    *nneighbors = 0;
    for(int i = 0; i < graph->len; i++) {
        if(i != node && !exclude[i] && graph_get_edge(graph, node, i) != 0) {
            neighbors[*nneighbors] = i;
            (*nneighbors)++;
        }
    }
}
/* Vector 2d */
typedef struct {
    int x;
    int y;
} vi2d_t;
vi2d_t index2coord(int index, int width) {
    return (vi2d_t){index % width, index / width};
}
int coord2index(vi2d_t coord, int width) {
    return coord.y * width + coord.x;
}

/* Maze generation algorithms */
/* Depth first search (maze) */
int get_max_walls(int nnodes) {
    return nnodes / 2 * (2 * (nnodes + nnodes % 2) / 2 - 1);
}
enum WallType {
    WALL_RIGHT = 0,
    WALL_DOWN = 1,
    WALL_LEFT,
    WALL_UP
};
int get_wall_index(vi2d_t coord, vi2d_t dims, enum WallType wall_type) {
    switch(wall_type) {
        case WALL_UP:
            if(coord.y <= 0)
                return -1;
            return coord.y * (dims.x - 1) + (coord.y - 1) * dims.x + coord.x;
        case WALL_DOWN:
            if(coord.y >= dims.y - 1)
                return -1;
            coord.y++;
            return get_wall_index(coord, dims, WALL_UP);
        case WALL_LEFT:
            if(coord.x <= 0)
                return -1;
            return coord.y * (2 * dims.x - 1) + coord.x - 1;
        case WALL_RIGHT:
            if(coord.x >= dims.x - 1)
                return -1;
            coord.x++;
            return get_wall_index(coord, dims, WALL_LEFT);
        default:
            return -1;
    }
}
int nodes2wall(int node1, int node2, vi2d_t dims) {
    vi2d_t coord1;
    vi2d_t coord2;
    int same_x;
    int same_y; 

    coord1 = index2coord(node1, dims.x);
    coord2 = index2coord(node2, dims.x);
    same_x = coord1.x == coord2.x;
    same_y = coord1.y == coord2.y;
    if(same_y && abs(coord1.x - coord2.x) == 1) {
        if(coord1.x > coord2.x)
            return get_wall_index(coord1, dims, WALL_LEFT);
        else
            return get_wall_index(coord1, dims, WALL_RIGHT);
    }
    else if(same_x && abs(coord1.y - coord2.y) == 1) {
        if(coord1.y > coord2.y)
            return get_wall_index(coord1, dims, WALL_UP);
        else
            return get_wall_index(coord1, dims, WALL_DOWN);
    }
    return -1;
}
enum MazeAlgReturns {
    MAZE_ERROR = -1,
    MAZE_OK,
    MAZE_DONE
};
typedef struct {
    graph_t* graph;
    vi2d_t dims;

    uint8_t* walls;
    size_t nwalls;
    int* wall_indexes;

    dequeue_t* dequeue;
    int* visited;
    int neighbors[4];
    int current_node;
    int current_wall;
} maze_state_t;
void maze_state_terminate(maze_state_t* maze_state) {
    if(maze_state) {
        if(maze_state->graph)
            graph_free(maze_state->graph);
        if(maze_state->walls)
            free(maze_state->walls);
        if(maze_state->wall_indexes)
            free(maze_state->wall_indexes);
        if(maze_state->dequeue)
            dequeue_free(maze_state->dequeue);
        if(maze_state->visited)
            free(maze_state->visited);
    }
}
int maze_state_init(maze_state_t* maze_state, int width, int height) {
    int nnodes;

    nnodes = width * height;
    maze_state->graph = graph_alloc(nnodes);
    if(!maze_state->graph)
        goto error;
    for(int y = 0; y < height; y++) {
        for(int x = 0; x < width; x++) {
            vi2d_t coord = (vi2d_t){x, y};
            int node = coord2index(coord, width);
            int down = coord2index((vi2d_t){x, y + 1}, width);
            int right = coord2index((vi2d_t){x + 1, y}, width);
            if(y + 1 < height)
                graph_add_edge(maze_state->graph, node, down);
            if(x + 1 < width)
                graph_add_edge(maze_state->graph, node, right);
        }
    }

    maze_state->dims = (vi2d_t){width, height};

    maze_state->nwalls = get_max_walls(nnodes);
    maze_state->walls = malloc(sizeof(uint8_t) * maze_state->nwalls);
    if(!maze_state->walls)
        goto error;
    memset(maze_state->walls, 1, sizeof(uint8_t) * maze_state->nwalls);
    maze_state->wall_indexes = malloc(sizeof(int) * 2 * nnodes);
    for(int y = 0; y < height; y++) {
        for(int x = 0; x < width; x++) {
            vi2d_t coord = (vi2d_t){x, y};
            int node = coord2index(coord, width);
            maze_state->wall_indexes[2 * node + WALL_RIGHT] = get_wall_index(coord, maze_state->dims, WALL_RIGHT);
            maze_state->wall_indexes[2 * node + WALL_DOWN] = get_wall_index(coord, maze_state->dims, WALL_DOWN);
        }
    }

    maze_state->dequeue = dequeue_alloc(nnodes);
    if(!maze_state->dequeue)
        goto error;

    maze_state->visited = malloc(sizeof(int) * nnodes);
    if(!maze_state->visited)
        goto error;
    memset(maze_state->visited, 0, sizeof(int) * nnodes);

    return EXIT_SUCCESS;
error:
    maze_state_terminate(maze_state);
    return EXIT_FAILURE;
}

void maze_state_free(maze_state_t* maze_state) {
    if(maze_state) {
        maze_state_terminate(maze_state);
        free(maze_state);
    }
}
maze_state_t* maze_state_alloc(int width, int height) {
    maze_state_t* maze_state;
    
    maze_state = malloc(sizeof(maze_state_t));
    if(!maze_state)
        return NULL;
    maze_state_init(maze_state, width, height);

    return maze_state;
}
int maze_state_it_dfs(maze_state_t* maze_state) {
    if(dequeue_empty(maze_state->dequeue)) {
        return MAZE_DONE;
    }
    size_t nneighbors;
    size_t nneighbors_no_visited;
    int neighbor;

    maze_state->current_node = dequeue_pop_back(maze_state->dequeue);
    graph_get_neighbors_not_in(maze_state->graph, maze_state->current_node, maze_state->neighbors, &nneighbors, maze_state->visited);
    if(nneighbors == 0)
        return MAZE_OK;
    dequeue_push_back(maze_state->dequeue, maze_state->current_node);
    neighbor = maze_state->neighbors[rand() % nneighbors];
    maze_state->current_wall = nodes2wall(maze_state->current_node, neighbor, maze_state->dims);
    vi2d_t coord = index2coord(maze_state->current_node, maze_state->dims.x);
    vi2d_t coord2 = index2coord(neighbor, maze_state->dims.x);
    maze_state->walls[maze_state->current_wall] = 0;
    maze_state->visited[neighbor] = 1;
    dequeue_push_back(maze_state->dequeue, neighbor);
    return MAZE_OK;
}
int maze_state_it_bfs(maze_state_t* maze_state) {
    if(dequeue_empty(maze_state->dequeue)) {
        return MAZE_DONE;
    }
    size_t nneighbors;
    size_t nneighbors_no_visited;
    int neighbor;

    maze_state->current_node = dequeue_pop_front(maze_state->dequeue);
    graph_get_neighbors_not_in(maze_state->graph, maze_state->current_node, maze_state->neighbors, &nneighbors, maze_state->visited);
    if(nneighbors == 0)
        return MAZE_OK;
    dequeue_push_back(maze_state->dequeue, maze_state->current_node);
    neighbor = maze_state->neighbors[rand() % nneighbors];
    maze_state->current_wall = nodes2wall(maze_state->current_node, neighbor, maze_state->dims);
    vi2d_t coord = index2coord(maze_state->current_node, maze_state->dims.x);
    vi2d_t coord2 = index2coord(neighbor, maze_state->dims.x);
    maze_state->walls[maze_state->current_wall] = 0;
    maze_state->visited[neighbor] = 1;
    dequeue_push_back(maze_state->dequeue, neighbor);
    return MAZE_OK;
}

/* Maze drawing */
typedef struct {
    maze_state_t* maze_state;
    vi2d_t origin;
    vi2d_t cell_dims;
    int wall_thickness;
    vi2d_t total_cell_dims;

    Color bg;
    Color fg;

    Rectangle rect_outline;
    Rectangle* rects_middle_points;
    Rectangle* rects_walls;
    Rectangle* rects_cells;
    Color* colors_cells;
} maze_state_gui_t;

void maze_gui_alloc(maze_state_gui_t* maze_state_gui) {
    maze_state_gui_t* msgui;
    const maze_state_t* ms;
    size_t nnodes;

    msgui = maze_state_gui;
    ms = msgui->maze_state;
    nnodes = ms->dims.x * ms->dims.y;
    msgui->rects_middle_points = malloc(sizeof(Rectangle) * nnodes);
    msgui->rects_walls = malloc(sizeof(Rectangle) * ms->nwalls);
    msgui->rects_cells = malloc(sizeof(Rectangle) * nnodes);
    msgui->colors_cells = malloc(sizeof(Color) * nnodes);
}
void maze_gui_free(maze_state_gui_t* maze_state_gui) {
    if(maze_state_gui->rects_middle_points)
        free(maze_state_gui->rects_middle_points);
    if(maze_state_gui->rects_walls)
        free(maze_state_gui->rects_walls);
    if(maze_state_gui->rects_cells)
        free(maze_state_gui->rects_cells);
    if(maze_state_gui->colors_cells)
        free(maze_state_gui->colors_cells);
}
void maze_state_gui_compute_total_cell_dims(maze_state_gui_t* maze_state_gui) {
    maze_state_gui_t* msgui;

    msgui = maze_state_gui;
    msgui->total_cell_dims = (vi2d_t){msgui->cell_dims.x + msgui->wall_thickness, msgui->cell_dims.y + msgui->wall_thickness};
}

// Maze gui update 
void update_maze_gui_outline(maze_state_gui_t* maze_state_gui) {
    maze_state_gui_t* msgui;
    const maze_state_t* ms;

    msgui = maze_state_gui;
    ms = msgui->maze_state;
    msgui->rect_outline = (Rectangle){
        msgui->origin.x,
        msgui->origin.y,
        ms->dims.x * msgui->total_cell_dims.x + msgui->wall_thickness,
        ms->dims.y * msgui->total_cell_dims.y + msgui->wall_thickness,
    };
}
void update_maze_gui_middle_point(maze_state_gui_t* maze_state_gui, vi2d_t coord) {
    const maze_state_gui_t* msgui;
    const maze_state_t* ms;
    Rectangle middle_point;

    msgui = maze_state_gui;
    ms = msgui->maze_state;
    msgui->rects_middle_points[coord.y * ms->dims.x + coord.x] = (Rectangle){
        msgui->origin.x + msgui->wall_thickness + coord.x * msgui->total_cell_dims.x + msgui->cell_dims.x,
        msgui->origin.y + msgui->wall_thickness + coord.y * msgui->total_cell_dims.y + msgui->cell_dims.y,
        msgui->wall_thickness,
        msgui->wall_thickness
    };
}
void update_maze_gui_wall(maze_state_gui_t* maze_state_gui, vi2d_t coord, enum WallType wall_type) {
    maze_state_gui_t* msgui;
    maze_state_t* ms;
    int wall_index;

    msgui = maze_state_gui;
    ms = msgui->maze_state;

    wall_index = ms->wall_indexes[2 * (coord.y * ms->dims.x + coord.x) + wall_type];
    if(wall_index == -1)
        return;
    switch(wall_type) {
        case WALL_UP:
            msgui->rects_walls[wall_index] = (Rectangle){
                msgui->origin.x + msgui->wall_thickness + coord.x * msgui->total_cell_dims.x,
                msgui->origin.y + msgui->wall_thickness + coord.y * msgui->total_cell_dims.y,
                msgui->cell_dims.x,
                msgui->wall_thickness
            };
            break;
        case WALL_DOWN:
            msgui->rects_walls[wall_index] = (Rectangle){
                msgui->origin.x + msgui->wall_thickness + coord.x * msgui->total_cell_dims.x,
                msgui->origin.y + msgui->wall_thickness + coord.y * msgui->total_cell_dims.y + msgui->cell_dims.y,
                msgui->cell_dims.x,
                msgui->wall_thickness
            };
            break;
        case WALL_LEFT:
            msgui->rects_walls[wall_index] = (Rectangle){
                msgui->origin.x + msgui->wall_thickness + coord.x * msgui->total_cell_dims.x,
                msgui->origin.y + msgui->wall_thickness + coord.y * msgui->total_cell_dims.y,
                msgui->wall_thickness,
                msgui->cell_dims.y
            };
            break;
        case WALL_RIGHT:
            msgui->rects_walls[wall_index] = (Rectangle){
                msgui->origin.x + msgui->wall_thickness + coord.x * msgui->total_cell_dims.x + msgui->cell_dims.x,
                msgui->origin.y + msgui->wall_thickness + coord.y * msgui->total_cell_dims.y,
                msgui->wall_thickness,
                msgui->cell_dims.y
            };
            break;
    }
}
void update_maze_gui_cell(maze_state_gui_t* maze_state_gui, vi2d_t coord) {
    maze_state_gui_t* msgui;
    maze_state_t* ms;

    msgui = maze_state_gui;
    ms = msgui->maze_state;

    msgui->rects_cells[coord.y * ms->dims.x + coord.x] = (Rectangle){
        msgui->origin.x + msgui->wall_thickness + coord.x * msgui->total_cell_dims.x,
        msgui->origin.y + msgui->wall_thickness + coord.y * msgui->total_cell_dims.y,
        msgui->cell_dims.x,
        msgui->cell_dims.y
    };
    msgui->colors_cells[coord.y * ms->dims.x + coord.x] = msgui->bg;
}
void update_maze_gui(maze_state_gui_t* maze_state_gui) {
    maze_state_gui_t* msgui;
    const maze_state_t* ms;

    msgui = maze_state_gui;
    ms = msgui->maze_state;
    update_maze_gui_outline(maze_state_gui);
    for(int y = 0; y < ms->dims.y; y++) {
        for(int x = 0; x < ms->dims.x; x++) {
            vi2d_t coord = {x, y};
            update_maze_gui_middle_point(msgui, coord);
            update_maze_gui_wall(msgui, coord, WALL_DOWN);
            update_maze_gui_wall(msgui, coord, WALL_RIGHT);
            update_maze_gui_cell(msgui, coord);
        }
    }
}
void update_maze_gui_color(maze_state_gui_t* maze_state_gui) {
}
int maze_state_gui_it_bfs(maze_state_gui_t* maze_state_gui) {
    maze_state_gui_t* msgui;
    const maze_state_t* ms;
    int result; 

    msgui = maze_state_gui;
    ms = msgui->maze_state;
    result = maze_state_it_bfs(maze_state_gui->maze_state);
    if(result != MAZE_ERROR) {
        if(ColorIsEqual(msgui->colors_cells[ms->current_node], msgui->bg))
            msgui->colors_cells[ms->current_node] = msgui->fg;
    }

    return result;
}
int maze_state_gui_it_dfs(maze_state_gui_t* maze_state_gui) {
    maze_state_gui_t* msgui;
    const maze_state_t* ms;
    int result; 

    msgui = maze_state_gui;
    ms = msgui->maze_state;
    result = maze_state_it_dfs(maze_state_gui->maze_state);
    if(result != MAZE_ERROR) {
        if(ColorIsEqual(msgui->colors_cells[ms->current_node], msgui->bg))
            msgui->colors_cells[ms->current_node] = msgui->fg;
    }

    return result;
}

// Maze gui draw
void draw_maze_outline(const maze_state_gui_t* maze_state_gui) {
    const maze_state_gui_t* msgui;

    msgui = maze_state_gui;
    DrawRectangleLinesEx(msgui->rect_outline, msgui->wall_thickness, msgui->bg);
}
void draw_maze_middle_point(const maze_state_gui_t* maze_state_gui, vi2d_t coord) {
    const maze_state_gui_t* msgui;
    const maze_state_t* ms;
    Rectangle middle_point;

    msgui = maze_state_gui;
    ms = msgui->maze_state;
    DrawRectangleRec(msgui->rects_middle_points[coord.y * ms->dims.x + coord.x], msgui->bg);
}
void draw_wall(const maze_state_gui_t* maze_state_gui, vi2d_t coord, enum WallType wall_type) {
    const maze_state_gui_t* msgui;
    const maze_state_t* ms;
    int wall_index;
    Color wall_color;

    msgui = maze_state_gui;
    ms = msgui->maze_state;

    wall_index = ms->wall_indexes[2 * (coord.y * ms->dims.x + coord.x) + wall_type];
    if(wall_index == -1)
        return;
    if(ms->walls[wall_index]) {
        wall_color = msgui->bg;
    }
    else {
        int node1 = coord2index(coord, ms->dims.x);
        wall_color = msgui->colors_cells[node1];
    }
    DrawRectangleRec(msgui->rects_walls[wall_index], wall_color);
}
void draw_cell(const maze_state_gui_t* maze_state_gui, vi2d_t coord) {
    const maze_state_gui_t* msgui;
    const maze_state_t* ms;
    Color cell_color;
    size_t cell_index;

    msgui = maze_state_gui;
    ms = msgui->maze_state;
    cell_index = coord.y * ms->dims.x + coord.x; 
    DrawRectangleRec(msgui->rects_cells[cell_index], maze_state_gui->colors_cells[cell_index]);
}
void draw_maze(const maze_state_gui_t* maze_state_gui) {
    const maze_state_gui_t* msgui;
    const maze_state_t* ms;

    msgui = maze_state_gui;
    ms = msgui->maze_state;
    draw_maze_outline(maze_state_gui);
    for(int y = 0; y < ms->dims.y; y++) {
        for(int x = 0; x < ms->dims.x; x++) {
            vi2d_t coord = {x, y};
            draw_maze_middle_point(msgui, coord);
            draw_wall(msgui, coord, WALL_DOWN);
            draw_wall(msgui, coord, WALL_RIGHT);
            draw_cell(msgui, coord);
        }
    }
}


void draw_graph_grid(const graph_t* graph, vi2d_t origin, int width, int height) {
    int radius = 10;
    int diam = 2 * radius;
    int space = 20;
    for(int y = 0; y < height; y++) {
        for(int x = 0; x < width; x++) {
            int coord = coord2index((vi2d_t){x, y}, width);
            int down = coord2index((vi2d_t){x, y + 1}, width);
            int right = coord2index((vi2d_t){x + 1, y}, width);
            if(graph_get_edge(graph, coord, down) == 1) {
                DrawLine(
                    origin.x + x * (diam + space) + radius,
                    origin.y + y * (diam + space) + radius,
                    origin.x + x * (diam + space) + radius,
                    origin.y + (y + 1) * (diam + space) + radius,
                    BLACK);
            }
            if(graph_get_edge(graph, coord, right) == 1) {
                DrawLine(
                origin.x + x * (diam + space) + radius,
                origin.y + y * (diam + space) + radius,
                origin.x + (x + 1) * (diam + space) + radius,
                origin.y + y * (diam + space) + radius,
                BLACK);
            }

            DrawCircle(
                origin.x + x * (diam + space) + radius,
                origin.y + y * (diam + space) + radius,
                radius,
                RED);
        }
    }
}

void push_node(maze_state_t* maze_state, int x, int y) {
    int node = y * maze_state->dims.x + x;
    dequeue_push_front(maze_state->dequeue, node);
    maze_state->visited[node] = 1;
}

int main(void) {
    srand(time(NULL));

    vi2d_t cell_dims = {2, 2};
    int wall_thickness = 4;
    int screen_width = 1920;
    int screen_height = 1080;
    vi2d_t maze_dims = {
        screen_width / (cell_dims.x + wall_thickness) - 2 * wall_thickness,
        screen_height / (cell_dims.y + wall_thickness) - 2 * wall_thickness
    };
    Color color1 = GetColor(0x1A312CFF);
    Color color2 = GetColor(0xEFEABBFF);
    Color bg_color = BLACK;
    int alg_treshold = 30000;
    bool display_build = false;
    // Maze data
    maze_state_t maze_state;
    maze_state_init(&maze_state, maze_dims.x, maze_dims.y);
    vi2d_t start_coord = {maze_dims.x / 2, maze_dims.y / 2};
    push_node(&maze_state, start_coord.x, start_coord.y);
    push_node(&maze_state, 0, 0);
    push_node(&maze_state, maze_dims.x - 1, maze_dims.y - 1);
    push_node(&maze_state, maze_dims.x - 1, 0);
    push_node(&maze_state, 0, maze_dims.y - 1);


    // Maze gui data
    maze_state_gui_t maze_state_gui;
    maze_state_gui.maze_state = &maze_state;
    maze_state_gui.cell_dims = cell_dims;
    maze_state_gui.wall_thickness = wall_thickness;
    maze_state_gui_compute_total_cell_dims(&maze_state_gui);
    maze_state_gui.origin = (vi2d_t){
        screen_width / 2 - (maze_state_gui.total_cell_dims.x * maze_dims.x) / 2,
        screen_height / 2 - (maze_state_gui.total_cell_dims.y * maze_dims.y) / 2
    };
    maze_state_gui.bg = bg_color;
    maze_state_gui.fg = color1;
    maze_gui_alloc(&maze_state_gui);
    update_maze_gui(&maze_state_gui);

    InitWindow(screen_width, screen_height, "Maze beauty");
    SetTargetFPS(120);

    float elapsed_time = 0;
    int i = 0;
    if(!display_build) {
        while(true) {
            if(i < alg_treshold) {
                maze_state_gui.fg = ColorLerp(color2, color1, (i % alg_treshold) / (float)alg_treshold);
                if(maze_state_gui_it_bfs(&maze_state_gui) != MAZE_OK)
                    break;
            }
            else {
                maze_state_gui.fg = ColorLerp(color1, color2, 1);
                if(maze_state_gui_it_dfs(&maze_state_gui) != MAZE_OK)
                    break;
            }
            i++;
        }
    }
    bool start_maze = false;
    while(!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(GRAY);
        if(IsKeyPressed(KEY_ENTER))
            start_maze = !start_maze;
        if(display_build && start_maze) {
            if(i < alg_treshold)
                maze_state_gui_it_bfs(&maze_state_gui);
            else
                maze_state_gui_it_dfs(&maze_state_gui);
            maze_state_gui.fg = ColorLerp(color2, color1, (float)i / alg_treshold);
            i++;
        }
        draw_maze(&maze_state_gui);
        EndDrawing();
        if(IsKeyPressed(KEY_S)) {
            Image screen_shot = LoadImageFromScreen();
            ExportImage(screen_shot, "maze.png");
        }
    }
    maze_state_terminate(&maze_state);
    maze_gui_free(&maze_state_gui);
    CloseWindow();
    return 0;
}
