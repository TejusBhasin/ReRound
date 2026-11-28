/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "reround_lock.h"
#include "reround_config.h"
#if defined(__has_include)
# if __has_include("reround_config.local.h")
#  include "reround_config.local.h"
# endif
#endif
#include "theme.h"
#include "config.h"
#include "screens.h"
#include <mbedtls/md.h>
#include <lvgl/lvgl.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define PIN_MAX 6
#define INFO_LINE_MAX 112
static lv_obj_t *g_layer, *g_pin_text, *g_keypad, *g_info;
static char g_input[PIN_MAX + 1];
static int g_len, g_locked, g_attempts;
static uint32_t g_retry_until;

int reround_lock_enabled(void){ return REROUND_LOCK_ENABLED && REROUND_PIN_LENGTH >= 1 && REROUND_PIN_LENGTH <= PIN_MAX; }
int reround_lock_is_locked(void){ return g_locked; }

static int hex_byte(const char *p){
    int a = (p[0] >= '0' && p[0] <= '9') ? p[0]-'0' :
            (p[0] >= 'a' && p[0] <= 'f') ? p[0]-'a'+10 :
            (p[0] >= 'A' && p[0] <= 'F') ? p[0]-'A'+10 : -1;
    int b = (p[1] >= '0' && p[1] <= '9') ? p[1]-'0' :
            (p[1] >= 'a' && p[1] <= 'f') ? p[1]-'a'+10 :
            (p[1] >= 'A' && p[1] <= 'F') ? p[1]-'A'+10 : -1;
    return (a < 0 || b < 0) ? -1 : (a << 4) | b;
}
static void wipe_input(void){
    volatile char *p = g_input;
    for(size_t i=0;i<sizeof g_input;i++) p[i]=0;
    g_len=0;
    if(g_pin_text) lv_label_set_text(g_pin_text, "○  ○  ○  ○  ○  ○");
}
static int pin_matches(void){
    const mbedtls_md_info_t *md = mbedtls_md_info_from_type(MBEDTLS_MD_SHA256);
    unsigned char salt[16], expected[32], u[32], t[32], msg[20];
    if(!md || strlen(REROUND_PIN_SALT_HEX)!=32 || strlen(REROUND_PIN_HASH_HEX)!=64) return 0;
    for(int i=0;i<16;i++){ int v=hex_byte(REROUND_PIN_SALT_HEX+i*2); if(v<0) return 0; salt[i]=(unsigned char)v; }
    for(int i=0;i<32;i++){ int v=hex_byte(REROUND_PIN_HASH_HEX+i*2); if(v<0) return 0; expected[i]=(unsigned char)v; }
    memcpy(msg,salt,sizeof salt); msg[16]=0; msg[17]=0; msg[18]=0; msg[19]=1;
    if(mbedtls_md_hmac(md,(const unsigned char*)g_input,(size_t)g_len,msg,sizeof msg,u)!=0) return 0;
    memcpy(t,u,sizeof t);
    unsigned char next[32];
    for(unsigned i=1;i<REROUND_PIN_ITERATIONS;i++){
        if(mbedtls_md_hmac(md,(const unsigned char*)g_input,(size_t)g_len,u,sizeof u,next)!=0){
            memset(salt,0,sizeof salt); memset(expected,0,sizeof expected); memset(u,0,sizeof u); memset(next,0,sizeof next); memset(t,0,sizeof t); return 0;
        }
        memcpy(u,next,sizeof u);
        for(size_t k=0;k<sizeof t;k++) t[k]^=u[k];
    }
    unsigned diff=0;
    for(size_t i=0;i<sizeof t;i++) diff |= (unsigned)(t[i]^expected[i]);
    memset(salt,0,sizeof salt); memset(expected,0,sizeof expected); memset(u,0,sizeof u); memset(t,0,sizeof t); memset(msg,0,sizeof msg);
    return diff==0;
}
static void lock_hide(void){
    if(g_layer) lv_obj_add_flag(g_layer,LV_OBJ_FLAG_HIDDEN);
    g_locked=0;
    g_attempts=0;
    wipe_input();
}
static void lock_redraw_dots(void){
    if(!g_pin_text) return;
    char dots[PIN_MAX*3+1];
    int n=0;
    for(int i=0;i<PIN_MAX;i++){
        const char *dot=i<g_len ? "●" : "○";
        int k=(int)strlen(dot); memcpy(dots+n,dot,(size_t)k); n+=k;
        if(i<PIN_MAX-1){ dots[n++]=' '; dots[n++]=' '; }
    }
    dots[n]=0; lv_label_set_text(g_pin_text,dots);
}
static void owner_info_close(lv_event_t *e){
    if(lv_event_get_code(e)!=LV_EVENT_CLICKED) return;
    if(g_info) lv_obj_add_flag(g_info,LV_OBJ_FLAG_HIDDEN);
    if(g_layer) lv_obj_clear_flag(g_layer,LV_OBJ_FLAG_HIDDEN);
}
static void owner_info_open(lv_event_t *e){
    if(lv_event_get_code(e)!=LV_EVENT_CLICKED) return;
    if(g_layer) lv_obj_add_flag(g_layer,LV_OBJ_FLAG_HIDDEN);
    if(g_info) lv_obj_clear_flag(g_info,LV_OBJ_FLAG_HIDDEN);
}
static void verify_pin(void){
    if(g_len != REROUND_PIN_LENGTH){ ui_toast("Enter the full PIN"); return; }
    if(pin_matches()){
        wipe_input();
        lock_hide();
        return;
    }
    wipe_input();
    g_attempts++;
    if(g_attempts>=5){
        unsigned delay=1000u*(unsigned)(g_attempts-3);
        if(delay>30000u) delay=30000u;
        g_retry_until=lv_tick_get()+delay;
        char msg[64]; snprintf(msg,sizeof msg,"Try again in %u seconds",delay/1000u);
        ui_toast(msg);
    }else ui_toast("Incorrect PIN");
}
static void key_event(lv_event_t *e){
    if(lv_event_get_code(e)!=LV_EVENT_CLICKED || !g_locked) return;
    if((int32_t)(lv_tick_get()-g_retry_until)<0) return;
    int key=(int)(intptr_t)lv_event_get_user_data(e);
    if(key==10){ /* erase */
        if(g_len>0) g_input[--g_len]=0;
        lock_redraw_dots();
        return;
    }
    if(key==11){ verify_pin(); return; }
    if(key<0 || key>9 || g_len>=REROUND_PIN_LENGTH || g_len>=PIN_MAX) return;
    g_input[g_len++]=(char)('0'+key);
    g_input[g_len]=0;
    lock_redraw_dots();
}
static lv_obj_t *label(lv_obj_t *p,const char *s,theme_font_role_t f,theme_color_role_t c,int w,int h){
    lv_obj_t *o=lv_label_create(p); lv_label_set_text(o,s);
    lv_obj_set_width(o,w); lv_obj_set_height(o,h);
    lv_label_set_long_mode(o,LV_LABEL_LONG_WRAP);
    lv_obj_set_style_text_font(o,theme_font(f),0);
    lv_obj_set_style_text_color(o,theme_color(c),0);
    lv_obj_set_style_text_align(o,LV_TEXT_ALIGN_CENTER,0);
    return o;
}
static void make_key(lv_obj_t *parent,int key,const char *text,int x,int y,int wide){
    lv_obj_t *b=lv_button_create(parent); lv_obj_remove_style_all(b);
    lv_obj_set_size(b,wide?58:48,wide?34:46);
    lv_obj_set_style_radius(b,wide?12:LV_RADIUS_CIRCLE,0);
    lv_obj_set_style_bg_color(b,theme_color(THEME_CLR_SURFACE_RAISED),0);
    lv_obj_set_style_bg_opa(b,LV_OPA_COVER,0);
    lv_obj_set_style_border_width(b,1,0);
    lv_obj_set_style_border_color(b,theme_color(THEME_CLR_BORDER),0);
    lv_obj_align(b,LV_ALIGN_CENTER,x,y);
    lv_obj_add_event_cb(b,key_event,LV_EVENT_CLICKED,(void*)(intptr_t)key);
    lv_obj_t *t=label(b,text,THEME_FONT_UI_18,THEME_CLR_TEXT_PRIMARY,wide?58:48,wide?34:46);
    lv_obj_center(t);
}
static void owner_line(lv_obj_t *parent,const char *title,const char *value){
    if(!value || !value[0]) return;
    char text[INFO_LINE_MAX]; snprintf(text,sizeof text,"%s: %s",title,value);
    lv_obj_t *l=label(parent,text,THEME_FONT_UI_14,THEME_CLR_TEXT_PRIMARY,190,LV_SIZE_CONTENT);
    lv_obj_set_style_text_align(l,LV_TEXT_ALIGN_LEFT,0);
}
static void build_lock(void){
    g_layer=lv_obj_create(lv_layer_top()); lv_obj_remove_style_all(g_layer);
    lv_obj_set_size(g_layer,360,360); lv_obj_center(g_layer);
    lv_obj_set_style_bg_color(g_layer,theme_color(THEME_CLR_CANVAS),0);
    lv_obj_set_style_bg_opa(g_layer,LV_OPA_COVER,0);
    lv_obj_clear_flag(g_layer,LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_flag(g_layer,LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_flag(g_layer,LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_obj_move_foreground(g_layer);
    lv_obj_t *brand=label(g_layer,"ReRound OS",THEME_FONT_UI_16,THEME_CLR_TEXT_SECONDARY,220,26);
    lv_obj_align(brand,LV_ALIGN_CENTER,0,-126);
    lv_obj_t *title=label(g_layer,"Enter passcode",THEME_FONT_UI_20,THEME_CLR_TEXT_PRIMARY,230,30);
    lv_obj_align(title,LV_ALIGN_CENTER,0,-98);
    g_pin_text=label(g_layer,"○  ○  ○  ○  ○  ○",THEME_FONT_UI_16,THEME_CLR_ACCENT_PRIMARY,236,28);
    lv_obj_align(g_pin_text,LV_ALIGN_CENTER,0,-68);
    g_keypad=lv_obj_create(g_layer); lv_obj_remove_style_all(g_keypad); lv_obj_set_size(g_keypad,238,184); lv_obj_center(g_keypad);
    lv_obj_clear_flag(g_keypad,LV_OBJ_FLAG_SCROLLABLE);
    static const char *digits[]={"1","2","3","4","5","6","7","8","9","⌫","0","↵"};
    for(int i=0;i<12;i++){
        int row=i/3,col=i%3,key=(i==9)?10:(i==11)?11:(i==10)?0:i+1;
        make_key(g_keypad,key,digits[i],(col-1)*72,(row-1)*47,0);
    }
    lv_obj_t *info=lv_button_create(g_layer); lv_obj_remove_style_all(info);
    lv_obj_set_size(info,116,30); lv_obj_set_style_radius(info,15,0);
    lv_obj_set_style_bg_color(info,theme_color(THEME_CLR_STATUS_DANGER),0);
    lv_obj_set_style_bg_opa(info,LV_OPA_COVER,0);
    lv_obj_align(info,LV_ALIGN_CENTER,0,154);
    lv_obj_add_event_cb(info,owner_info_open,LV_EVENT_CLICKED,NULL);
    lv_obj_t *it=label(info,"ⓘ OWNER INFO",THEME_FONT_UI_12,THEME_CLR_ON_ACCENT,112,28); lv_obj_center(it);

    g_info=lv_obj_create(lv_layer_top()); lv_obj_remove_style_all(g_info);
    lv_obj_set_size(g_info,360,360); lv_obj_center(g_info);
    lv_obj_set_style_bg_color(g_info,theme_color(THEME_CLR_CANVAS),0);
    lv_obj_set_style_bg_opa(g_info,LV_OPA_COVER,0);
    lv_obj_add_flag(g_info,LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_flag(g_info,LV_OBJ_FLAG_EVENT_BUBBLE);
    lv_obj_add_flag(g_info,LV_OBJ_FLAG_HIDDEN);
    lv_obj_t *card=lv_obj_create(g_info); lv_obj_remove_style_all(card);
    lv_obj_set_size(card,230,260); lv_obj_center(card);
    lv_obj_set_style_radius(card,20,0);
    lv_obj_set_style_bg_color(card,theme_color(THEME_CLR_SURFACE),0);
    lv_obj_set_style_bg_opa(card,LV_OPA_COVER,0);
    lv_obj_set_style_border_width(card,1,0);
    lv_obj_set_style_border_color(card,theme_color(THEME_CLR_BORDER),0);
    lv_obj_clear_flag(card,LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_t *head=label(card,"Owner information",THEME_FONT_UI_18,THEME_CLR_TEXT_PRIMARY,208,30);
    lv_obj_align(head,LV_ALIGN_TOP_MID,0,8);
    lv_obj_t *body=lv_obj_create(card); lv_obj_remove_style_all(body);
    lv_obj_set_size(body,198,168); lv_obj_align(body,LV_ALIGN_TOP_MID,0,44);
    lv_obj_set_style_pad_all(body,4,0); lv_obj_set_style_pad_row(body,6,0);
    lv_obj_set_style_bg_opa(body,LV_OPA_TRANSP,0);
    lv_obj_set_scrollbar_mode(body,LV_SCROLLBAR_MODE_AUTO);
    lv_obj_set_flex_flow(body,LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(body,LV_FLEX_ALIGN_START,LV_FLEX_ALIGN_CENTER,LV_FLEX_ALIGN_START);
    owner_line(body,"Name",REROUND_OWNER_NAME);
    owner_line(body,"Phone",REROUND_OWNER_PHONE);
    owner_line(body,"Email",REROUND_OWNER_EMAIL);
    owner_line(body,REROUND_OWNER_EXTRA_LABEL,REROUND_OWNER_EXTRA_VALUE);
    owner_line(body,"Info",REROUND_OWNER_MESSAGE);
    lv_obj_t *close=lv_button_create(card); lv_obj_remove_style_all(close);
    lv_obj_set_size(close,100,34); lv_obj_set_style_radius(close,17,0);
    lv_obj_set_style_bg_color(close,theme_color(THEME_CLR_STATUS_DANGER),0);
    lv_obj_set_style_bg_opa(close,LV_OPA_COVER,0); lv_obj_align(close,LV_ALIGN_BOTTOM_MID,0,-8);
    lv_obj_add_event_cb(close,owner_info_close,LV_EVENT_CLICKED,NULL);
    lv_obj_t *ct=label(close,"CLOSE",THEME_FONT_UI_14,THEME_CLR_ON_ACCENT,96,32); lv_obj_center(ct);
}
void reround_lock_init(void){
    if(!reround_lock_enabled()) return;
    build_lock();
    g_locked=1;
    lv_obj_clear_flag(g_layer,LV_OBJ_FLAG_HIDDEN);
}
void reround_lock_tick(uint32_t last_activity){
    if(!reround_lock_enabled() || g_locked) return;
    int idx=cfg_get_int("reround_lock_timeout",REROUND_LOCK_TIMEOUT_DEFAULT);
    static const unsigned sec[]={0,15,30,60,120,300,600,900,1800};
    if(idx<0 || idx>8) idx=REROUND_LOCK_TIMEOUT_DEFAULT;
    if(sec[idx] && lv_tick_elaps(last_activity)>=sec[idx]*1000u) reround_lock_now();
}
void reround_lock_now(void){
    if(!reround_lock_enabled()) return;
    if(!g_layer) reround_lock_init();
    if(!g_layer) return;
    g_locked=1;
    if(g_info) lv_obj_add_flag(g_info,LV_OBJ_FLAG_HIDDEN);
    wipe_input();
    lv_obj_clear_flag(g_layer,LV_OBJ_FLAG_HIDDEN);
    lv_obj_move_foreground(g_layer);
}
void reround_lock_set_timeout(int index){
    if(index<0 || index>8) return;
    cfg_set_int("reround_lock_timeout",index);
}
