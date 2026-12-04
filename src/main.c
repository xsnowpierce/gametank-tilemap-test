#include "gt/gfx/draw_queue.h"
#include "gt/input.h"

#include "gt/audio/music.h"
#include "gt/audio/audio_coprocessor.h"

#include "state_logic/game_state.h"


void start_game(){
    init_audio_coprocessor();
    init_music();
    init_graphics();
    
    do_ram_loading();

    game_load_map(0);

    change_game_state(CURSOR_MOVEMENT);
}

void start(){
    start_game();
}

void update(){
    update_inputs();
    update_game_state(currentGameState);
}


void draw(){
    // all things here should call await_drawing() themselves.
    draw_game_state(currentGameState);
}

void queued_draw(){
    queue_draw_game_state(currentGameState);
    queue_clear_border(0);
}


int main () {
    start();
    
    while (1) {
        update();
        
        queue_clear_screen(3);
        await_draw_queue();

        draw();

        queued_draw();
        await_draw_queue();

        await_vsync(1);
        flip_pages();
        tick_music();
    }
    
    return 0;
}