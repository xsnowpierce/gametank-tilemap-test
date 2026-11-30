#include "unit_order_menu_item_menu.h"



#include "../unit_item.h"
#include "game_state.h"
#include "../gt/gfx/draw_direct.h"
#include "../gt/gfx/draw_queue.h"
#include "../gt/feature/bittext/bittext.h"
#include "../ui_defs.h"
#include "unit_selected_flicker.h"
#include "../map/map_sprite_animation.h"
#include "../gt/input.h"
#include "../unit_item.h"

#include "../gt/banking.h"
#include "../gen/bank_nums.h"

#include "../gt/audio/music.h"
#include "../gen/assets/sfx.h"

#pragma code-name (push, "PROG1")

typedef enum {
    ROOT_MENU, ITEM_OPTIONS 
} SELECTION_SPOT;

static signed char menu_cursor_selecting_index = 0;

#define SPRITE_ANIMATION_FRAMES 15
static unsigned char current_sprite_index = 0;

static SELECTION_SPOT current_selection_spot;

static void load_inventory_menu_into_vram(){
    unsigned char i = 0;

    for(i = 0; i < 7; ++i){
        const Item *units_item = &ITEM_DATABASE[currentSelectedUnit->inventory.slots[i]];
        direct_prepare_sprite_ram_array_mode(TEXT_BANK);
        bittext_set_x(64);
        bittext_set_y(0 + (i << 3));
        bittext_write_str("        ");
        bittext_set_x(64);
        bittext_write_str(units_item->itemName);
    }
}

static void private_initialize(){
    menu_cursor_selecting_index = 0;
    load_inventory_menu_into_vram();
    current_selection_spot = ROOT_MENU;
}

static void draw_unit(){
    vector_u8b draw_position;

    draw_position.x = temporary_unit_tile_position.x << 3;
    draw_position.y = temporary_unit_tile_position.y << 3;
    
    if(unit_flicker_do_draw_unit){
        direct_draw_unit_at_position(currentSelectedUnit, 
            get_current_map_frame_index(), draw_position);
        await_drawing();
    }
}

#define FIRST_POSITION_Y UI_OFFSET_Y + 3

#define MENU_CURSOR_X_POSITION 30
#define MENU_CURSOR_Y_STARTING_POSITION FIRST_POSITION_Y - 1

static void private_queue_draw_to_screen(){
    queue_draw_sprite(UI_OFFSET_X, UI_OFFSET_Y, 40, 62, 88, 66, uiSpriteSlot); // background
    queue_draw_sprite(UI_OFFSET_X + 3, UI_OFFSET_Y + 3, 32, 56, 64, 0, TEXT_BANK); // text items

    // player menu cursor
    if(current_sprite_index == 0){
        queue_draw_sprite(MENU_CURSOR_X_POSITION, MENU_CURSOR_Y_STARTING_POSITION + (menu_cursor_selecting_index << 3), 8, 8, 40, 0, uiSpriteSlot);
    }else{
        queue_draw_sprite(MENU_CURSOR_X_POSITION, MENU_CURSOR_Y_STARTING_POSITION + (menu_cursor_selecting_index << 3), 8, 8, 48, 0, uiSpriteSlot);
    }
}

static void update_menu_cursor_sprite(){
    static unsigned char current_frames = SPRITE_ANIMATION_FRAMES;

    current_frames--;
    if(current_frames <= 0){
        current_sprite_index ^= 1;
        current_frames = SPRITE_ANIMATION_FRAMES;
    }
}

#define MAX_CURSOR_POSITION 6

static void player_pressed_arrow_key(){
    play_sound_effect(ASSET__sfx__cursor_move_sound_sfx_ID, 0);

    if(player1_new_buttons & INPUT_MASK_UP){
        --menu_cursor_selecting_index;
        if(menu_cursor_selecting_index < 0){
            menu_cursor_selecting_index = MAX_CURSOR_POSITION;
        }
    }

    else if(player1_new_buttons & INPUT_MASK_DOWN){
        ++menu_cursor_selecting_index;
        if(menu_cursor_selecting_index > MAX_CURSOR_POSITION){
            menu_cursor_selecting_index = 0;
        }
    }
}

static void try_press_on_item(){
    const Item *target_item_data = &ITEM_DATABASE[currentSelectedUnit->inventory.slots[menu_cursor_selecting_index]];

    // todo add item activity here
    switch(target_item_data->type){
        case ITEM_EMPTY:
            return;
        
        case ITEM_WEAPON:
            break;
        
        case ITEM_POTION:
            break;
    }
}

static void player_pressed_accept_button(){
    switch(current_selection_spot){
        case ROOT_MENU:
            try_press_on_item();
            break;
        case ITEM_OPTIONS:
            break;
    }
}

static void player_pressed_cancel(){
    switch(current_selection_spot){
        case ROOT_MENU:
            change_game_state(UNIT_ORDER_MENU);
            return;
        case ITEM_OPTIONS:
            current_selection_spot = ROOT_MENU;
            break;
    }
}

static void private_update_state(){
    update_menu_cursor_sprite();

    if(player1_new_buttons & INPUT_MASK_UP || player1_new_buttons & INPUT_MASK_DOWN){
        player_pressed_arrow_key();
    }

    else if(player1_new_buttons & INPUT_MASK_A){
        player_pressed_accept_button();
    }

    else if(player1_new_buttons & INPUT_MASK_B){
        player_pressed_cancel();
    }
    
}

#pragma code-name (pop)

void initialize_state_item_menu(){
    push_rom_bank();
    change_rom_bank(BANK_PROG1);
    private_initialize();
    pop_rom_bank();
}

void update_state_item_menu(){
    update_unit_flickering();

    push_rom_bank();
    change_rom_bank(BANK_PROG1);

    private_update_state();
    
    pop_rom_bank();
}

void queue_draw_state_item_menu(){
    push_rom_bank();
    change_rom_bank(BANK_PROG1);
    private_queue_draw_to_screen();
    pop_rom_bank();
}

void draw_state_item_menu(){
    push_rom_bank();
    change_rom_bank(BANK_PROG1);
    draw_unit();
    pop_rom_bank();
}