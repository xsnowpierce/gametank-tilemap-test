#include "unit_order_menu_item_menu.h"

#include "../unit/unit_item.h"
#include "game_state.h"
#include "../gt/gfx/draw_direct.h"
#include "../gt/gfx/draw_queue.h"
#include "../unit/unit_drawing.h"
#include "../gt/feature/bittext/bittext.h"
#include "../ui_defs.h"
#include "unit_selected_flicker.h"
#include "../map/map_sprite_animation.h"
#include "../gt/input.h"
#include "unit_order_choosing_target.h"

#include "../gt/banking.h"
#include "../gen/bank_nums.h"

#include "../gt/audio/music.h"
#include "../gen/assets/sfx.h"

#include "../sprite_atlas/ui_spritesheet_atlas.h"

#pragma code-name (push, "PROG0")

typedef enum {
    ROOT_MENU, ITEM_OPTIONS_EQUIP, ITEM_OPTIONS_USABLE
} SELECTION_SPOT;

static signed char menu_cursor_selecting_index = 0;
static signed char banked_cursor_selecting_index;

#define SPRITE_ANIMATION_FRAMES 15
static unsigned char current_sprite_index = 0;


static SELECTION_SPOT current_selection_spot;

static void load_inventory_menu_into_vram(){
    unsigned char i = 0;

    for(i = 0; i < UNIT_INVENTORY_SIZE; ++i){
        const Item *units_item = &ITEM_DATABASE[currentSelectedUnit->inventory.slots[i]];
        direct_prepare_sprite_ram_array_mode(TEXT_BANK);
        bittext_set_x(64);
        bittext_set_y(0 + (i << 3));
        bittext_write_str("        "); // clear the space to remove latent text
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

#define MENU_CURSOR_X_POSITION 31
#define ROOT_MENU_CURSOR_Y_STARTING_POSITION    FIRST_POSITION_Y - 1

#define UI_ITEM_USE_MENU_Y_POSITION     UI_OFFSET_Y + 63
#define UI_ITEM_USE_MENU_FIRST_ITEM_Y   UI_ITEM_USE_MENU_Y_POSITION + 3

#define ITEM_USE_MENU_FIRST_Y_POSITION      UI_OFFSET_Y + 3 + 63

static void private_queue_draw_to_screen(){
    queue_draw_sprite(UI_OFFSET_X, UI_OFFSET_Y, 43, 44, INVENTORY_MENU_BACKGROUND_X, INVENTORY_MENU_BACKGROUND_Y, uiSpriteSlot); // background
    queue_draw_sprite(UI_OFFSET_X + 3, UI_OFFSET_Y + 3, 32, 56, 64, 0, TEXT_BANK); // text items

    if(current_selection_spot == ROOT_MENU){
        // player menu cursor for root menu
        if(current_sprite_index == 0){
            queue_draw_sprite(MENU_CURSOR_X_POSITION + 4, ROOT_MENU_CURSOR_Y_STARTING_POSITION + (menu_cursor_selecting_index << 3), 8, 8, MENU_SELECTOR_SPRITE_0_X, MENU_SELECTOR_SPRITE_0_Y, uiSpriteSlot);
        }else{
            queue_draw_sprite(MENU_CURSOR_X_POSITION + 4, ROOT_MENU_CURSOR_Y_STARTING_POSITION + (menu_cursor_selecting_index << 3), 8, 8, MENU_SELECTOR_SPRITE_1_X, MENU_SELECTOR_SPRITE_1_Y, uiSpriteSlot);
        }
    }
    
    else{
        queue_draw_sprite(UI_OFFSET_X, UI_ITEM_USE_MENU_Y_POSITION, 40, 28, ITEM_USE_MENU_BACKGROUND_X, ITEM_USE_MENU_BACKGROUND_Y, uiSpriteSlot); // background
    
        if(current_selection_spot == ITEM_OPTIONS_EQUIP){
            // check if the item is actually the equpped item right now
            if(currentSelectedUnit->equipped_inventory_slot == banked_cursor_selecting_index){
                // currently equipped, show unequip
                queue_draw_sprite(UI_OFFSET_X + 3, UI_ITEM_USE_MENU_FIRST_ITEM_Y, 23, 6, TEXT_REMOVE_X, TEXT_REMOVE_Y, uiSpriteSlot); // REMOVE text
            }else{
                // not equipped, show equip
                queue_draw_sprite(UI_OFFSET_X + 3, UI_ITEM_USE_MENU_FIRST_ITEM_Y, 19, 6, TEXT_EQUIP_X, TEXT_EQUIP_Y, uiSpriteSlot); // EQUIP text
            }
        }

        else if(current_selection_spot == ITEM_OPTIONS_USABLE){
            queue_draw_sprite(UI_OFFSET_X + 3, UI_ITEM_USE_MENU_FIRST_ITEM_Y, 11, 6, TEXT_USE_X, TEXT_USE_Y, uiSpriteSlot); // USE text
        }

        // player menu cursor for item using
        if(current_sprite_index == 0){
            queue_draw_sprite(MENU_CURSOR_X_POSITION, UI_ITEM_USE_MENU_FIRST_ITEM_Y - 1 + (menu_cursor_selecting_index << 3), 8, 8, MENU_SELECTOR_SPRITE_0_X, MENU_SELECTOR_SPRITE_0_Y, uiSpriteSlot);
        }else{
            queue_draw_sprite(MENU_CURSOR_X_POSITION, UI_ITEM_USE_MENU_FIRST_ITEM_Y - 1 + (menu_cursor_selecting_index << 3), 8, 8, MENU_SELECTOR_SPRITE_1_X, MENU_SELECTOR_SPRITE_1_Y, uiSpriteSlot);
        }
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

#define MAX_CURSOR_POSITION_ROOT_MENU   UNIT_INVENTORY_SIZE - 1
#define MAX_CURSOR_POSITION_ITEM_USE_MENU   2

static void player_pressed_arrow_key(){
    play_sound_effect(ASSET__sfx__cursor_move_sound_sfx_ID, 0);

    if(current_selection_spot == ROOT_MENU){
        if(player1_new_buttons & INPUT_MASK_UP){
            --menu_cursor_selecting_index;
            if(menu_cursor_selecting_index < 0){
                menu_cursor_selecting_index = MAX_CURSOR_POSITION_ROOT_MENU;
            }
        }

        else if(player1_new_buttons & INPUT_MASK_DOWN){
            ++menu_cursor_selecting_index;
            if(menu_cursor_selecting_index > MAX_CURSOR_POSITION_ROOT_MENU){
                menu_cursor_selecting_index = 0;
            }
        }
    }
    else if(current_selection_spot == ITEM_OPTIONS_EQUIP || current_selection_spot == ITEM_OPTIONS_USABLE){
        if(player1_new_buttons & INPUT_MASK_UP){
            --menu_cursor_selecting_index;
            if(menu_cursor_selecting_index < 0){
                menu_cursor_selecting_index = MAX_CURSOR_POSITION_ITEM_USE_MENU;
            }
        }

        else if(player1_new_buttons & INPUT_MASK_DOWN){
            ++menu_cursor_selecting_index;
            if(menu_cursor_selecting_index > MAX_CURSOR_POSITION_ITEM_USE_MENU){
                menu_cursor_selecting_index = 0;
            }
        }
    }
    
}

static void player_dropped_selected_item(){

    // TODO add some text box of some kind here rather than just doing it immediately

    currentSelectedUnit->inventory.slots[banked_cursor_selecting_index] = ITEM_ID_EMPTY;
    menu_cursor_selecting_index = banked_cursor_selecting_index;
    banked_cursor_selecting_index = 0;
    current_selection_spot = ROOT_MENU;
    load_inventory_menu_into_vram(); // do a reload since item list has changed
}

static void try_press_on_item(){
    const Item *target_item_data = &ITEM_DATABASE[currentSelectedUnit->inventory.slots[menu_cursor_selecting_index]];

    // todo add item activity here
    switch(target_item_data->type){
        case ITEM_EMPTY:
            return;
        
        case ITEM_WEAPON:
            banked_cursor_selecting_index = menu_cursor_selecting_index;
            menu_cursor_selecting_index = 0;
            current_selection_spot = ITEM_OPTIONS_EQUIP;
            break;
        
        case ITEM_POTION:
            banked_cursor_selecting_index = menu_cursor_selecting_index;
            menu_cursor_selecting_index = 0;
            current_selection_spot = ITEM_OPTIONS_USABLE;
            break;
    }
}

static void player_use_item(){
    const Item *target_item_data = &ITEM_DATABASE[currentSelectedUnit->inventory.slots[banked_cursor_selecting_index]];
    
    // todo add item activity here
    switch(target_item_data->type){
        case ITEM_EMPTY:
            menu_cursor_selecting_index = banked_cursor_selecting_index;
            banked_cursor_selecting_index = 0;
            current_selection_spot = ROOT_MENU;
            break;
        
        case ITEM_WEAPON:
            if(currentSelectedUnit->equipped_inventory_slot == banked_cursor_selecting_index){
                // unequip item here
                currentSelectedUnit->equipped_inventory_slot = EQUIP_NULL;
            }else{
                // equip the item here
                currentSelectedUnit->equipped_inventory_slot = banked_cursor_selecting_index;
            }
            menu_cursor_selecting_index = banked_cursor_selecting_index;
            banked_cursor_selecting_index = 0;
            current_selection_spot = ROOT_MENU;
            break;
        
        case ITEM_POTION:
            // we will then enter into a healing mode, able to choose anyone in a 1 tile radius of the user
            // and the user theirself
            create_targetting_parameters(TARGET_FRIENDLY_AND_SELF, temporary_unit_tile_position, target_item_data->target_range, UNIT_ORDER_MENU_ITEM_MENU);
            change_game_state(UNIT_ORDER_CHOOSING_TARGET);
            break;
    }
}

static void item_use_menu_accept_pressed(){
    switch(menu_cursor_selecting_index){
        case 0:
            // either item equipped or used
            player_use_item();
            break;
        case 1:
            // item giving to another 
            break;
        case 2:
            // item dropped
            player_dropped_selected_item();
            break;
    }
}

static void player_pressed_accept_button(){
    switch(current_selection_spot){
        case ROOT_MENU:
            try_press_on_item();
            break;
        case ITEM_OPTIONS_EQUIP:
        case ITEM_OPTIONS_USABLE:
            item_use_menu_accept_pressed();
            break;
    }
}

static void player_pressed_cancel(){
    switch(current_selection_spot){
        case ROOT_MENU:
            change_game_state(UNIT_ORDER_MENU);
            return;
        case ITEM_OPTIONS_EQUIP:
        case ITEM_OPTIONS_USABLE:
            menu_cursor_selecting_index = banked_cursor_selecting_index;
            banked_cursor_selecting_index = 0;
            current_selection_spot = ROOT_MENU;
            break;
        // case ITEM_OPTIONS_USABLE:
        //     break;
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
    change_rom_bank(BANK_PROG0);
    private_initialize();
    pop_rom_bank();
}

void update_state_item_menu(){
    update_unit_flickering();

    push_rom_bank();
    change_rom_bank(BANK_PROG0);

    private_update_state();
    
    pop_rom_bank();
}

void queue_draw_state_item_menu(){
    push_rom_bank();
    change_rom_bank(BANK_PROG0);
    private_queue_draw_to_screen();
    pop_rom_bank();
}

void draw_state_item_menu(){
    push_rom_bank();
    change_rom_bank(BANK_PROG0);
    draw_unit();
    pop_rom_bank();
}